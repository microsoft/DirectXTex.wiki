|[[DirectXTex]]|
|---|

Flip and/or rotate an image.

```cpp
HRESULT FlipRotate( const Image& srcImage, TEX_FR_FLAGS flags, ScratchImage& image );

HRESULT FlipRotate( const Image* srcImages, size_t nimages,
    const TexMetadata& metadata,
    TEX_FR_FLAGS flags, ScratchImage& result );
```

# Parameters

_flags_: Combination of options to apply

Optionally a rotation
* ``TEX_FR_ROTATE0`` Rotate by 0 degrees (no-op)
* ``TEX_FR_ROTATE90`` Rotate by 90 degrees
* ``TEX_FR_ROTATE180`` Rotate by 180 degrees
* ``TEX_FR_ROTATE270`` Rotate by 270 degrees

Optionally a flip
* ``TEX_FR_FLIP_HORIZONTAL`` Horizonal flip
* ``TEX_FR_FLIP_VERTICAL`` Vertical flip

* WIC vs. non-WIC
* ``TEX_FR_FORCE_NON_WIC`` By default on Windows and Xbox, this function uses WIC. This flag forces the use of non-WIC code paths which are always used on Linux

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_POINTER``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, or an error code from *Windows Imaging Component*).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

This function does not operate directly on block compressed images. See [[Decompress]] and [[Compress]].

This function cannot operate directly on a planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.

The non-WIC path, used on non-Windows platforms or with ``TEX_FR_FORCE_NON_WIC``, also excludes packed, palettized, and sub-byte formats such as ``DXGI_FORMAT_R1_UNORM``. It requires a fixed, whole number of bytes per pixel and moves pixels without format conversion.

# Example

```cpp
ScratchImage srcImage;

...

ScratchImage destImage;
hr = FlipRotate( srcImage.GetImages(), srcImage.GetImageCount(),
        srcImage.GetMetadata(),
        TEX_FR_FLIP_HORIZONTAL, destImage );
if ( FAILED(hr) )
    ...
```
