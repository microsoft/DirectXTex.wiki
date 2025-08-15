|[[DirectXTex]]|
|---|

Copies a rectangle of pixels from one image to another.

```cpp
HRESULT CopyRectangle(
   const Image& srcImage, const Rect& srcRect,
   const Image& dstImage,
   TEX_FILTER_FLAGS filter, size_t xOffset, size_t yOffset );
```

# Parameters

_srcRect_: A rectangle described with _x_, _y_ of the upper right corner, and _w_ and _h_ with the width and height, which indicates pixel location from _srcImage_ to copy. The _w_ and _h_ also define the size of the destination rectangle in _dstImage_. Both rectangles must be valid for the size of the images (i.e. the API does not support clipping).

```cpp
struct Rect
{
    size_t x;
    size_t y;
    size_t w;
    size_t h;
}
```

_filter_: One or more [[Filter Flags]]. The default value is ``TEX_FILTER_DEFAULT``. Source and destination images do not need to be the same format, in which case conversions will use these flags.

_xOffset_, _yOffset_: Pixel location of destination rectangle in _dstImage_. The width and height of the destination rectangle is the same as _srcRect.w_ and _srcRect.h_.

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

Behavior of this function is not defined if the source and destination image are the same and the source and destination rectangles overlap.

Block compressed images are not supported as either the source or destination. Use [[Decompress]] to uncompress BC images before using this function.

This function cannot operate directly on a planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.

# Example

Here's an example that copies a source image to the location (100,50) location in a new, larger image.

```cpp
ScratchImage srcImage;

...

ScratchImage destImage;
destImage.Initialize2D( ... );

auto mdata = srcImage.GetMetadata();
Rect r( 0, 0, mdata.width, mdata.height );
hr = CopyRectangle( *srcImage.GetImage(0,0,0), r, *dstImage.GetImage(0,0,0),
   TEX_FILTER_DEFAULT, 100, 50 );
if ( FAILED(hr) )
    ...
```
