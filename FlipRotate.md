|[[DirectXTex]]|
|---|

Flip and/or rotate an image.

```cpp
HRESULT FlipRotate( const Image& srcImage, TEX_FR_FLAGS flags, ScratchImage& image );

HRESULT FlipRotate( const Image* srcImages, size_t nimages,
    const TexMetadata& metadata
    TEX_FR_FLAGS flags, ScratchImage& result );
```

> WIC is not supported on Linux or Windows Subsystem for Linux, so these functions are not supported for non-Win32 platforms. WIC2 is supported on Xbox One and Xbox Series X\|S.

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

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_POINTER``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, or an error code from *Windows Imaging Component*).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

This function does not operate directly on block compressed images. See [[Decompress]] and [[Compress]].

This function cannot operate directly on a planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.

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
