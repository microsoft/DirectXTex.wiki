|[[DirectXTex]]|
|---|

The *DirectXTex* library makes use of the Windows Imaging Component (WIC) which includes a number of built-in codecs for BMP, JPEG, PNG, etc. On *Windows Subsystem for Linux*, however, WIC is not present so only the DDS, HDR, and TGA file formats are supported by the library.

Using CMake there is an option to opt-in to using the Open Source **libjpeg** (`ENABLE_LIBJPEG_SUPPORT`) and/or **libpng** (`ENABLE_LIBPNG_SUPPORT`) libraries to provide support for these file formats on *Windows Subsystem for Linux*.

> The CMake option to use these libraries is also supported on Windows, but this is not recommended for both security servicing and code size reasons. They are supported on Windows for testing purposes.

> **Breaking change (October 2025)**: All JPEG and PNG wrapper functions require a flags parameter. Pass ``JPEG_FLAGS_NONE`` or ``PNG_FLAGS_NONE`` for default behavior.

# libjpeg

The files `Auxiliary/DirectXTexJPEG.h` and `DirectXTexJPEG.cpp` implement the following wrapper functions for **libjpeg** ([ijg-libjpeg](https://www.ijg.org/) or [libjpeg-turbo](https://github.com/libjpeg-turbo/libjpeg-turbo)).

## Using vcpkg

With the vcpkg C++ Package Manager, you can opt in to the ``jpeg`` feature to include this functionality for Linux:

```
vcpkg install directxtex[jpeg]
```

## License

The **libjpeg-turbo** library is licensed under *BSD-3-Clause*, while **ijg-libjpeg** has a custom license.

## Functions

```
HRESULT GetMetadataFromJPEGFile(const wchar_t* szFile, JPEG_FLAGS flags, TexMetadata& metadata);
```

```
HRESULT LoadFromJPEGFile(const wchar_t* szFile, JPEG_FLAGS flags, TexMetadata* metadata, ScratchImage& image);
```

```
HRESULT SaveToJPEGFile(const Image& image, JPEG_FLAGS flags, const wchar_t* szFile);
```

## Flags

* ``JPEG_FLAGS_NONE`` uses the default behavior.
* ``JPEG_FLAGS_DEFAULT_LINEAR`` returns a non-sRGB format instead of an sRGB format when reading color images. Grayscale images are returned as ``DXGI_FORMAT_R8_UNORM``.

Without ``JPEG_FLAGS_DEFAULT_LINEAR``, color JPEG images are returned as ``DXGI_FORMAT_R8G8B8A8_UNORM_SRGB``.

## Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or *system_error* code using `HRESULT_FROM_WIN32`).

## Exceptions

These functions generally try to return `HRESULT` values to behavior like other functions in the library, but the implementation makes use of some cases where C++ exceptions could be thrown.

# libpng

The files `Auxiliary/DirectXTexPNG.h` and `DirectXTexPNG.cpp` implement the following wrapper functions for [libpng](https://github.com/glennrp/libpng).

## Using vcpkg

With the vcpkg C++ Package Manager, you can opt in to the ``png`` feature to include this functionality for Linux:

```
vcpkg install directxtex[png]
```

## License

The **libpng** library is licensed under a custom license known as the *PNG Reference Library License*.

## Functions

```
HRESULT GetMetadataFromPNGFile(const wchar_t* szFile, PNG_FLAGS flags, TexMetadata& metadata);
```

```
HRESULT LoadFromPNGFile(const wchar_t* szFile, PNG_FLAGS flags, TexMetadata* metadata, ScratchImage& image);
```

```
HRESULT SaveToPNGFile(const Image& image, PNG_FLAGS flags, const wchar_t* szFile);
```

## Flags

* ``PNG_FLAGS_NONE`` uses the default behavior.
* ``PNG_FLAGS_BGR`` returns 8-bit-per-channel color images as BGRX or BGRA instead of RGBA.
* ``PNG_FLAGS_IGNORE_SRGB`` returns a non-sRGB format regardless of sRGB rendering intent.
* ``PNG_FLAGS_DEFAULT_LINEAR`` assumes linear color space when no sRGB intent or gamma is specified, rather than the default sRGB assumption.
* ``PNG_FLAGS_FORCE_SRGB`` writes sRGB metadata even when the input format is not an sRGB format.
* ``PNG_FLAGS_FORCE_LINEAR`` writes linear gamma metadata even when the input format is an sRGB format. This takes precedence over ``PNG_FLAGS_FORCE_SRGB``.

The sRGB format selection applies to 8-bit-per-channel color images. Grayscale and 16-bit-per-channel images use non-sRGB DXGI formats. The writer's ``PNG_FLAGS_FORCE_SRGB`` and ``PNG_FLAGS_FORCE_LINEAR`` flags apply only to color images, not grayscale images.

## Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or *system_error* code using `HRESULT_FROM_WIN32`).

## Exceptions

These functions generally try to return `HRESULT` values to behavior like other functions in the library, but the implementation makes use of some cases where C++ exceptions could be thrown.

# Further reading

* JPEG: https://www.ijg.org
* PNG: https://www.libpng.org/pub/png/

# Credit

Thanks to Park DongHa for their contribution of these functions to the library.

