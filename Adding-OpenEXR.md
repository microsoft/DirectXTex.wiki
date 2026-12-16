|[[DirectXTex]]|
|---|

The [OpenEXR](https://wikipedia.org/wiki/OpenEXR) format is a high dynamic-range (HDR) image file format developed by Industrial Light & Magic for use in computer imaging applications. It is commonly used as a source format for HDR textures.

# Building the OpenEXR auxiliary library

The OpenEXR library can be obtained from [GitHub](https://github.com/openexr/openexr). Building the library requires [CMake](https://cmake.org/download/) and [ZLib](https://www.zlib.net).

> To build the library with Visual C++ 2015 for x64, the [zlib.cmd](https://raw.githubusercontent.com/vfxpro99/usd-build-club/master/prerequisites-vc140-x64/zlib.cmd) script followed by the [openexr.cmd](
https://raw.githubusercontent.com/vfxpro99/usd-build-club/master/prerequisites-vc140-x64/openexr.cmd) script can be used. Be sure to have installed the _Git for Windows_ tools (optional feature of Visual Studio) before running as well.

The DirectXTex auxiliary module for loading ``EXR`` files is in the [DirectXTexEXR.h](https://github.com/microsoft/DirectXTex/blob/main/Auxiliary/DirectXTexEXR.h) and [DirectXTexEXR.cpp](https://github.com/microsoft/DirectXTex/blob/main/Auxiliary/DirectXTexEXR.cpp) source files. They are included in the `Auxiliary` folder of the library distribution.

For the executables that build with this support, you need to update the project property _Additional Library Directories_ to include the OpenEXR libraries.

> If using the recommended scripts above, add ``.\local\lib``

## Using NuGet

Rather than building the libraries yourself, you can obtain a version compatible with VS 2019 via the NuGet package manager:

The OpenEXR package [x86](https://www.nuget.org/packages/openexr-msvc-x86/) or [x64](https://www.nuget.org/packages/openexr-msvc-x64/) can be used to build [DirectXTexEXR.h](https://raw.githubusercontent.com/wiki/Microsoft/DirectXTex/DirectXTexEXR.h) / [DirectXTexEXR.cpp](https://raw.githubusercontent.com/wiki/Microsoft/DirectXTex/DirectXTexEXR.cpp), and then is needed to link the project EXE along with Zlib [x86](https://www.nuget.org/packages/zlib-msvc-x86/) or [x64](https://www.nuget.org/packages/zlib-msvc-x64/).

> Slightly older VS 2015 packages are also available: OpenEXR [x86](https://www.nuget.org/packages/openexr-msvc14-x86/) /  [x64](https://www.nuget.org/packages/openexr-msvc14-x64/); Zlib [x86](https://www.nuget.org/packages/zlib-msvc14-x86/) / [x64](https://www.nuget.org/packages/zlib-msvc14-x64/).

## Using vcpkg

OpenEXR support is supported as an opt-in feature for the [vcpkg](https://github.com/microsoft/vcpkg) C++ package manager **directxtex** port.

```
vcpkg install directxtex[openexr,tools]
```

## License

Note that OpenEXR is subject to its own [license](https://github.com/openexr/openexr/blob/develop/OpenEXR/LICENSE) as is [zlib](https://zlib.net/zlib_license.html).

# Functions

## GetMetadataFromEXRFile
Returns the _TexMetadata_ from a ``.EXR`` file.

```cpp
HRESULT GetMetadataFromEXRFile( const wchar_t* szFile, TexMetadata& metadata );
```

## LoadFromEXRMemory

```cpp
HRESULT LoadFromEXRMemory(
    const uint8_t* pSource, size_t size,
    TexMetadata* metadata, ScratchImage& image);
```

* The data is always loaded as ``R16G16B16A16_FLOAT``.

## LoadFromEXRFile
Loads a ``.EXR`` file.

```cpp
HRESULT LoadFromEXRFile( const wchar_t* szFile, TexMetadata* metadata, ScratchImage& image );
```

* The data is always loaded as ``R16G16B16A16_FLOAT``.

## SaveToEXRFile
Saves a single image to a ``.EXR`` file.

```cpp
HRESULT SaveToEXRFile( const Image& image, const wchar_t* szFile );
```

* ``R16G16B16A16_FLOAT``, ``R32G32B32A32_FLOAT``, and ``R32G32B32_FLOAT`` data are supported for writing, and are always written as ``half`` channel format data.

## Parameters
For the load functions, the _metadata_ parameter can be nullptr as this information is also available in the returned **ScratchImage**.

## Exceptions

These functions generally try to return `HRESULT` values to behavior like other functions in the library, but the implementation makes use of some cases where C++ exceptions could be thrown.

## Remarks

* Cubemaps are returned as an array of 6 images.

* Stereo images and files containing mipmaps only returns the first image.

## Examples

This is a simple loading example.

```cpp
auto image = std::make_unique<ScratchImage>();
HRESULT hr = LoadFromEXRFile( L"flowers.exr", nullptr, *image );
if ( FAILED(hr) )
    // error
```

Storing an image.

```cpp
const Image* img = image->GetImage(0,0,0);
assert( img );
HRESULT hr = SaveToEXRFile( *img, L"NEW_IMAGE.EXR" );
if ( FAILED(hr) )
  // error
```

You can also save data directly from memory without using the intermediate **ScratchImage** at all. This example assumes a single 2D image is being written out.

```cpp
Image img;
img.width = /*<width of pixel data>*/;
img.height = /*<height of pixel data>*/;
img.format = /* DXGI_FORMAT_R16G16B16A16_FLOAT,
                DXGI_FORMAT_R32G32B32A32_FLOAT
                or DXGI_FORMAT_R32G32B32_FLOAT */;
img.rowPitch = /*<number of bytes in a scanline of the source data>*/;
img.slicePitch = /*<number of bytes in the entire 2D image>*/;
img.pixels = /*<pointer to pixel data>*/;
HRESULT hr = SaveToEXRFile( img, L"NEW_IMAGE.EXR" );
if ( FAILED(hr) )
    // error
```

# Samples

Sample images can be obtained from [GitHub](https://github.com/openexr/openexr-images).

# Tools

The tools that use DirectXTex can be updated to opt-in to OpenEXR support as well, typically by enabling ``#define USE_OPENEXR`` and rebuilding. See [[texconv]], [[texdiag]], [[texassemble]], and [uvatlastool](https://github.com/Microsoft/UVAtlas/wiki/UVAtlasTool).

# Further reading
[OpenEXR](https://www.openexr.com/)

Kainz, Bogart, and Hess. "Chapter 26. The OpenEXR Image File Format", _GPU Gems_, Addison-Wesley, 2004 [link](https://developer.nvidia.com/sites/all/modules/custom/gpugems/books/GPUGems/gpugems_ch26.html)

[High Dynamic Range Image Encodings](https://www.anyhere.com/gward/hdrenc/hdr_encodings.html)
