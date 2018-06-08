//--------------------------------------------------------------------------------------
// File: hdrdump.cpp
//
// HDR (RGBE) file content examination utility
//
// Copyright (c) Microsoft Corporation. All rights reserved.
// Licensed under the MIT License.
//--------------------------------------------------------------------------------------

#include <windows.h>

#include <stdio.h>
#include <memory>
#include <algorithm>

//---------------------------------------------------------------------------------
struct handle_closer { void operator()(HANDLE h) { if (h) CloseHandle(h); } };

typedef public std::unique_ptr<void, handle_closer> ScopedHandle;

inline HANDLE safe_handle( HANDLE h ) { return (h == INVALID_HANDLE_VALUE) ? nullptr : h; }

inline size_t FindEOL(const char* str)
{
    size_t pos = 0;

    for(;;)
    {
        if (str[pos] == '\n')
            return pos;
        else if (str[pos] == '\0')
            return size_t(-1);
        ++pos;
    }

    return 0;
}

//--------------------------------------------------------------------------------------
static HRESULT LoadTextureDataFromFile( _In_z_ const wchar_t* fileName,
                                        std::unique_ptr<uint8_t[]>& hdrData
                                      )
{
    // open the file
#if (_WIN32_WINNT >= 0x0602 /*_WIN32_WINNT_WIN8*/)
    ScopedHandle hFile( safe_handle( CreateFile2( fileName,
                                                  GENERIC_READ,
                                                  FILE_SHARE_READ,
                                                  OPEN_EXISTING,
                                                  nullptr ) ) );
#else
    ScopedHandle hFile( safe_handle( CreateFileW( fileName,
                                                  GENERIC_READ,
                                                  FILE_SHARE_READ,
                                                  nullptr,
                                                  OPEN_EXISTING,
                                                  FILE_ATTRIBUTE_NORMAL,
                                                  nullptr ) ) );
#endif
    if ( !hFile )
        return HRESULT_FROM_WIN32( GetLastError() );

    // Get the file size
    LARGE_INTEGER FileSize = {};

#if (_WIN32_WINNT >= _WIN32_WINNT_VISTA)
    FILE_STANDARD_INFO fileInfo;
    if ( !GetFileInformationByHandleEx( hFile.get(), FileStandardInfo, &fileInfo, sizeof(fileInfo) ) )
    {
        return HRESULT_FROM_WIN32( GetLastError() );
    }
    FileSize = fileInfo.EndOfFile;
#else
    GetFileSizeEx( hFile.get(), &FileSize );
#endif

    // File is too big for 32-bit allocation, so reject read
    if( FileSize.HighPart > 0 )
    {
        return E_FAIL;
    }

    // Need at least enough data to fill the basic header
    if ( FileSize.LowPart <= 10 )
    {
        return E_FAIL;
    }

    // create enough space for the file data
    size_t dataLen = std::min<size_t>(FileSize.LowPart, 16384);

    hdrData.reset( new uint8_t[ dataLen + 1 ] );
    if ( !hdrData )
    {
        return E_OUTOFMEMORY;
    }

    // read the data in
    DWORD BytesRead = 0;
    if( !ReadFile( hFile.get(), hdrData.get(), dataLen, &BytesRead, NULL ) )
    {
        return HRESULT_FROM_WIN32( GetLastError() );
    }

    if( BytesRead < dataLen )
    {
        return E_FAIL;
    }

    // Ensure buffer has an eof marker
    hdrData[dataLen] = 0;

    // Valid HDR requires "#?RADIANCE"
    if (memcmp(hdrData.get(), "#?RADIANCE", 10) != 0)
    {
        return E_FAIL;
    }

    return S_OK;
}


void OutputHeader( const uint8_t* hdrData, const wchar_t *fname )
{
    wprintf(L"HDR %ls\n\n", fname);

    auto info = reinterpret_cast<const char*>(hdrData);

    char buff[256] = {};

    for (;;)
    {
        if (*info == '\n')
        {
            ++info;
            break;
        }

        size_t len = FindEOL(info);
        if (len == size_t(-1))
        {
            wprintf(L"ERROR: Failed parsing header\n");
            return;
        }

        strncpy_s(buff, info, std::min<size_t>(255, len));
        printf("%s\n", buff);

        info += len + 1;
    }

    size_t len = FindEOL(info);
    if (len == size_t(-1))
    {
        wprintf(L"ERROR: Failed parsing header\n");
        return;
    }

    strncpy_s(buff, info, std::min<size_t>(255, len));
    printf("%s\n", buff);
}


int wmain( int argc, wchar_t *argv[ ], wchar_t *envp[ ]  )
{
    UNREFERENCED_PARAMETER( envp );
    if ( argc < 2 || argc > 2 )
    {
        printf("Usage: hdrdump <filename.hdr>\n");
        return 0;
    }

    std::unique_ptr<uint8_t[]> hdrData;
    HRESULT hr = LoadTextureDataFromFile( argv[1], hdrData );
    if(FAILED(hr))
    {
        wprintf( L"ERROR: failed to load %ls\n", argv[1] );
        return -1;
    }

    OutputHeader( hdrData.get(), argv[1] );

    return 0;
}