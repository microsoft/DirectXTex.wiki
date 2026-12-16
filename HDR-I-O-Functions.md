|[[DirectXTex]]|
|---|

The [Radiance RGBE](https://wikipedia.org/wiki/RGBE_image_format) (``.HDR``) format is commonly used as a texture source file format in game development for high-dynamic range images, but this format is not supported by any built-in WIC codec. These functions implement a simple reader and writer for this format.

# GetMetadataFromHDRMemory, GetMetadataFromHDRFile
Returns the _TexMetadata_ metadata from a ``.HDR`` file.

```cpp
HRESULT GetMetadataFromHDRMemory( const uint8_t* pSource, size_t size,
    TexMetadata& metadata );

HRESULT GetMetadataFromHDRFile( const wchar_t* szFile,
    TexMetadata& metadata );
```

For C++17 or later:

```cpp
HRESULT GetMetadataFromHDRMemory( const std::byte* pSource, size_t size,
    TexMetadata& metadata );
```

# LoadFromHDRMemory, LoadFromHDRFile
Loads a ``.HDR`` file.

```cpp
HRESULT LoadFromHDRMemory( const uint8_t* pSource, size_t size,
    TexMetadata* metadata, ScratchImage& image );

HRESULT LoadFromHDRFile( const wchar_t* szFile,
    TexMetadata* metadata, ScratchImage& image );
```

* The data is always loaded as ``R32G32B32A32_FLOAT`` with the alpha channel always set to 1.
* If the file contains a ``32-bit_rle_xyze`` header, no color space conversions are performed and the data is read "as is".

For C++17 or later:

```cpp
HRESULT LoadFromHDRMemory( const std::byte* pSource, size_t size,
    TexMetadata* metadata, ScratchImage& image );
```

The memory functions accept ``const uint8_t*`` or, when ``__cpp_lib_byte`` is defined (C++17 or later), ``const std::byte*``; there is no ``const void*`` overload.

# SaveToHDRMemory, SaveToHDRFile
Saves an image to a ``.HDR`` file.

```cpp
HRESULT SaveToHDRMemory( const Image& image, Blob& blob );

HRESULT SaveToHDRFile( const Image& image, const wchar_t* szFile );
```

* ``R32G32B32A32_FLOAT``, ``R32G32B32_FLOAT``, and ``R16G16B16A16_FLOAT`` data are supported for writing. Alpha channel information is ignore when writing the ``.HDR`` file.
* Always writes using the ``32-bit_rle_rgbe`` format

# Parameters
For the load functions, the _metadata_ parameter can be nullptr as this information is also available in the returned **ScratchImage**.

# Returns

These functions will succeed with an `S_OK` or will return a HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``HRESULT_FROM_WIN32(ERROR_INVALID_DATA)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, ``HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE)``
or in some cases an ``HRESULT_FROM_WIN32`` result from a Win32 function failure).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

* The reader only supports -Y +X format headers

# Examples
This is a simple loading example. The ``HDR`` format cannot contain complicated multi-image formats, so the _TexMetadata_ info is redundant information.

```cpp
auto image = std::make_unique<ScratchImage>();
HRESULT hr = LoadFromHDRFile( L"uffizi_cross.hdr", nullptr, *image );
if ( FAILED(hr) )
    // error
```

A ``HDR`` file can only store one 2D image.

```cpp
const Image* img = image->GetImage(0,0,0);
assert( img );
HRESULT hr = SaveToHDRFile( *img, L"NEW_IMAGE.HDR" );
if ( FAILED(hr) )
    // error
```

You can also save data directly from memory without using the intermediate **ScratchImage** at all. This example assumes a single 2D image is being written out.

```cpp
Image img;
img.width = /*<width of pixel data>*/;
img.height = /*<height of pixel data>*/;
img.format = /* DXGI_FORMAT_R32G32B32A32_FLOAT or DXGI_FORMAT_R32G32B32_FLOAT */;
img.rowPitch = /*<number of bytes in a scanline of the source data>*/;
img.slicePitch = /*<number of bytes in the entire 2D image>*/;
img.pixels = /*<pointer to pixel data>*/;
HRESULT hr = SaveToHDRFile( img, L"NEW_IMAGE.HDR" );
if ( FAILED(hr) )
    // error
```

# Windows Store apps

[File access and permissions (Windows Runtime apps)](https://docs.microsoft.com/windows/uwp/files/file-access-permissions)

## Load
If you wish to load an image from a file that is specified by the user from a WinRT picker, you will need to copy the file locally to a temporary location before you can use LoadFromHDRFile on it. This is because you either won't have file access rights to the user's file location, or the StorageFile is actually not a local file system path (i.e. it's a URL).

```cpp
// Using C++/CX (/ZW) and the Parallel Patterns Library (PPL)
create_task(openPicker->PickSingleFileAsync()).then([this](StorageFile^ file)
{
    if (file)
    {
        auto tempFolder = Windows::Storage::ApplicationData::Current->TemporaryFolder;
        create_task(file->CopyAsync( tempFolder, file->Name, NameCollisionOption::GenerateUniqueName )).then([this](StorageFile^ tempFile)
        {
            if ( tempFile )
            {
                HRESULT hr = LoadFromHDRFile( ..., tempFile->Path->Data(), ... );
                DX::ThrowIfFailed(hr);
            }
        });
    });
}
```

## Save
For SaveToHDRFile to succeed, the application must have write access to the destination path. For Windows Store apps, the file access permissions are rather restricted so you'll need to make sure you use a fully qualified path to a valid write folder. A good location to use is the app data folder:

```cpp
auto folder = Windows::Storage::ApplicationData::Current->LocalFolder;
// use folder->Path->Data() as the path base
```

If you are going to immediately copy it to another location via StorageFolder, then use the app's temporary folder:

```cpp
auto folder = Windows::Storage::ApplicationData::Current->TemporaryFolder;
// use folder->Path->Data() as the path base
```

# Further reading

Greg Ward, "Real Pixels", *Graphics Gems II*, James Arvo (editor), Academic Press, 1991, ISBN: 0120644819, p. 80-83 ([code](https://www.realtimerendering.com/resources/GraphicsGems/gemsii/RealPixels/))

[High Dynamic Range Image Encodings](https://www.anyhere.com/gward/hdrenc/hdr_encodings.html)
