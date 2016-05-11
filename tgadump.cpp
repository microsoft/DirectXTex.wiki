//--------------------------------------------------------------------------------------
// File: tgadump.cpp
//
// TGA file content examination utility
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

#include <windows.h>
#include <stdio.h>

enum TGAImageType
{
    TGA_NO_IMAGE            = 0,
    TGA_COLOR_MAPPED        = 1,
    TGA_TRUECOLOR           = 2,
    TGA_BLACK_AND_WHITE     = 3,
    TGA_COLOR_MAPPED_RLE    = 9,
    TGA_TRUECOLOR_RLE       = 10,
    TGA_BLACKAND_WHITE_RLE  = 11,
};

enum TGADescriptorFlags
{
    TGA_FLAGS_INVERTX           = 0x10,
    TGA_FLAGS_INVERTY           = 0x20,
    TGA_FLAGS_INTERLEAVED_2WAY  = 0x40, // Deprecated
    TGA_FLAGS_INTERLEAVED_4WAY  = 0x80, // Deprecated
};

const char* g_TGA20_Signature = "TRUEVISION-XFILE.";

#pragma pack(push,1)
struct TGA_HEADER
{
    BYTE    bIDLength;
    BYTE    bColorMapType;
    BYTE    bImageType;
    WORD    wColorMapFirst;
    WORD    wColorMapLength;
    BYTE    bColorMapSize;
    WORD    wXOrigin;
    WORD    wYOrigin;
    WORD    wWidth;
    WORD    wHeight;
    BYTE    bBitsPerPixel;
    BYTE    bDescriptor;
};

struct TGA_FOOTER
{
    DWORD   dwExtensionOffset;
    DWORD   dwDeveloperOffset;
    CHAR    Signature[18];
};

struct TGA_EXTENSION
{
    WORD    wSize;
    CHAR    szAuthorName[41];
    CHAR    szAuthorComment[324];
    WORD    wStampMonth;
    WORD    wStampDay;
    WORD    wStampYear;
    WORD    wStampHour;
    WORD    wStampMinute;
    WORD    wStampSecond;
    CHAR    szJobName[41];
    WORD    wJobHour;
    WORD    wJobMinute;
    WORD    wJobSecond;
    CHAR    szSoftwareId[41];
    WORD    wVersionNumber;
    BYTE    bVersionLetter;
    DWORD   dwKeyColor;
    WORD    wPixelNumerator;
    WORD    wPixelDenominator;
    WORD    wGammaNumerator;
    WORD    wGammaDenominator;
    DWORD   dwColorOffset;
    DWORD   dwStampOffset;
    DWORD   dwScanOffset;
    BYTE    bAttributesType;
};
#pragma pack(pop)

#define SAFE_DELETE_ARRAY(x) delete [] x

//--------------------------------------------------------------------------------------
static HRESULT LoadTextureDataFromFile( __in_z const wchar_t* szFileName, BYTE** ppHeapData,
                                        TGA_HEADER** ppHeader, CHAR** ppId, TGA_FOOTER** ppFooter, TGA_EXTENSION** ppExt )

{
    // open the file
    HANDLE hFile = CreateFileW( szFileName, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                               FILE_FLAG_SEQUENTIAL_SCAN, nullptr );
    if( INVALID_HANDLE_VALUE == hFile )
        return HRESULT_FROM_WIN32( GetLastError() );

    // Get the file size
    LARGE_INTEGER FileSize = {0};
    GetFileSizeEx( hFile, &FileSize );

    // File is too big for 32-bit allocation, so reject read
    if( FileSize.HighPart > 0 )
    {
        CloseHandle( hFile );
        return E_FAIL;
    }

    // Need at least enough data to fill the header and magic number to be a valid DDS
    if( FileSize.LowPart < (sizeof(TGA_HEADER)) )
    {
        CloseHandle( hFile );
        return E_FAIL;
    }

    // create enough space for the file data
    *ppHeapData = new BYTE[ FileSize.LowPart ];
    if( !( *ppHeapData ) )
    {
        CloseHandle( hFile );
        return E_OUTOFMEMORY;
    }

    // read the data in
    DWORD BytesRead = 0;
    if( !ReadFile( hFile, *ppHeapData, FileSize.LowPart, &BytesRead, nullptr ) )
    {
        CloseHandle( hFile );
        SAFE_DELETE_ARRAY( *ppHeapData );
        return HRESULT_FROM_WIN32( GetLastError() );
    }

    if( BytesRead < FileSize.LowPart )
    {
        CloseHandle( hFile );
        SAFE_DELETE_ARRAY( *ppHeapData );
        return E_FAIL;
    }

    TGA_HEADER* pHeader = reinterpret_cast<TGA_HEADER*>( *ppHeapData );

    if ( pHeader->bIDLength != 0 )
    {
        if ( FileSize.LowPart < (sizeof(TGA_HEADER)+pHeader->bIDLength) )
        {
            CloseHandle( hFile );
            SAFE_DELETE_ARRAY( *ppHeapData );
            return E_FAIL;
        }
    }

    TGA_FOOTER* pFooter = nullptr;
    TGA_EXTENSION* pExtension = nullptr;

    if ( FileSize.LowPart >= (sizeof(TGA_HEADER)+pHeader->bIDLength+sizeof(TGA_FOOTER)) )
    {
        pFooter = reinterpret_cast<TGA_FOOTER*>( *ppHeapData + FileSize.LowPart - sizeof(TGA_FOOTER) );

        if ( strncmp( pFooter->Signature, g_TGA20_Signature, 18 ) != 0 )
        {
            pFooter = nullptr;
        }
        else if ( pFooter->dwExtensionOffset != 0 )
        {
            if ( pFooter->dwExtensionOffset+sizeof(TGA_EXTENSION) < FileSize.LowPart )
            {
                pExtension = reinterpret_cast<TGA_EXTENSION*>( *ppHeapData + pFooter->dwExtensionOffset );

                if ( pExtension->wSize != sizeof(TGA_EXTENSION) )
                {
                    pExtension = nullptr;
                }
            }
        }
    }

    // setup the pointers in the process request
    *ppHeader = pHeader;
    *ppFooter = pFooter;
    *ppExt = pExtension;

    if ( pHeader->bIDLength != 0 )
    {
        *ppId = (CHAR*)(*ppHeapData + sizeof(TGA_HEADER));
    }

    CloseHandle( hFile );

    return S_OK;
}

#define ENUM_CASE(x) case x: wprintf( L#x ); break;
#define DESCRIPTOR(x) if ( header->bDescriptor & (x)) { wprintf( L"\t" L#x ); }

void OutputHeader( const TGA_HEADER *header, const wchar_t *fname, const CHAR* pId, const TGA_FOOTER *footer, const TGA_EXTENSION *ext )
{
    wprintf( L"TGA %ls\n", fname );

    if ( header->bIDLength != 0 )
    {
        char buff[256];
        strncpy_s( buff, pId, header->bIDLength );
        buff[ header->bIDLength ] = 0;
        wprintf( L"id = \"%hs\"\n", buff );

    }

    wprintf( L"ColorMap Type = %d\n", header->bColorMapType );

    wprintf( L"ImageType = %d\t", header->bImageType );

    switch( header->bImageType )
    {
        ENUM_CASE(TGA_NO_IMAGE);
        ENUM_CASE(TGA_COLOR_MAPPED);
        ENUM_CASE(TGA_TRUECOLOR);
        ENUM_CASE(TGA_BLACK_AND_WHITE);
        ENUM_CASE(TGA_COLOR_MAPPED_RLE);
        ENUM_CASE(TGA_TRUECOLOR_RLE);
        ENUM_CASE(TGA_BLACKAND_WHITE_RLE);
    }

    wprintf( L"\n" ); 
        
    wprintf( L"ColorMap First = %d\n", header->wColorMapFirst );
    wprintf( L"ColorMap Length = %d\n", header->wColorMapLength );
    wprintf( L"ColorMap Entry Size = %d\n", header->bColorMapSize );

    wprintf( L"Origin %d, %d\n", header->wXOrigin, header->wYOrigin );
    wprintf( L"Size: %d by %d\n", header->wWidth, header->wHeight );

    wprintf( L"Bits Per Pixel %d\n", header->bBitsPerPixel );

    wprintf( L"Image descriptor %02X\n", header->bDescriptor );

    if ( header->bDescriptor & 0xF )
    {
        wprintf( L"\tAttributes %d\n", ( header->bDescriptor & 0xF ));
    }

    DESCRIPTOR(TGA_FLAGS_INVERTX);
    DESCRIPTOR(TGA_FLAGS_INVERTY);
    DESCRIPTOR(TGA_FLAGS_INTERLEAVED_2WAY);
    DESCRIPTOR(TGA_FLAGS_INTERLEAVED_4WAY);

    if ( footer )
    {
        wprintf( L"ExtensionOffset = %d\n", footer->dwExtensionOffset );
        wprintf( L"DeveloperOffset = %d\n", footer->dwDeveloperOffset );
        wprintf( L"Signature= %hs\n", footer->Signature );
    }

    if ( ext )
    {
        wprintf( L"Author Name = %hs\n", ext->szAuthorName );
        wprintf( L"Author Comment = %hs\n", ext->szAuthorComment );
        wprintf( L"Timestamp = %d/%d/%d %02d:%02d:%02d\n", ext->wStampMonth, ext->wStampDay, ext->wStampYear,
                 ext->wStampHour, ext->wStampMinute, ext->wStampSecond );
        wprintf( L"Job Name = %hs\n", ext->szJobName );
        wprintf( L"Job %02d:%02d:%02d\n", ext->wJobHour, ext->wJobMinute, ext->wJobSecond );
        wprintf( L"Software Id = %hs (Version %d, '%c')\n", ext->szSoftwareId, ext->wVersionNumber, ext->bVersionLetter );
        wprintf( L"Key Color = %08X\n", ext->dwKeyColor );
        wprintf( L"Pixel Aspect Ratio = %d/%d\n", ext->wPixelNumerator, ext->wPixelDenominator );
        wprintf( L"Gamma = %d/%d\n", ext->wGammaNumerator, ext->wGammaDenominator );
        wprintf( L"Color Offset = %d\n", ext->dwColorOffset );
        wprintf( L"Stamp Offset = %d\n", ext->dwStampOffset );
        wprintf( L"Scan-line Offset = %d\n", ext->dwScanOffset );
        wprintf( L"Attributes Type = %02X\n", ext->bAttributesType );
    }

    wprintf( L"\n" ); 
}

int __cdecl wmain( int argc, wchar_t *argv[ ], wchar_t *envp[ ]  )
{
    UNREFERENCED_PARAMETER( envp );
    if ( argc != 2 )
    {
       wprintf( L"Usage: %ls [filename]\n", argv[0] );
       return -1;
    }
 
    BYTE* pHeapData = nullptr;
    TGA_HEADER* pHeader = nullptr;
    TGA_FOOTER* pFooter = nullptr;
    TGA_EXTENSION* pExtension = nullptr;
    CHAR* pId = nullptr;

    HRESULT hr = LoadTextureDataFromFile( argv[1], &pHeapData, &pHeader, &pId, &pFooter, &pExtension );
    if(FAILED(hr))
    {
        wprintf( L"ERROR: failed to load %ls\n", argv[1] );
        SAFE_DELETE_ARRAY( pHeapData );
        return -1;
    }

    OutputHeader( pHeader, argv[1], pId, pFooter, pExtension );

    SAFE_DELETE_ARRAY( pHeapData );
    return 0;
}
