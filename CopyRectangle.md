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

_srcRect_: A rectangle described with _x_, _y_ of the upper left corner, and _w_ and _h_ with the width and height, which indicates pixel location from _srcImage_ to copy. The _w_ and _h_ also define the size of the destination rectangle in _dstImage_, except for block compressed copies as described below. Both rectangles must be valid for the size of the images (i.e. the API does not support clipping).

```cpp
struct Rect
{
    size_t x;
    size_t y;
    size_t w;
    size_t h;
}
```

_filter_: One or more [[Filter Flags]]. Typically pass ``TEX_FILTER_DEFAULT``. Uncompressed source and destination images do not need to be the same format, in which case conversions will use these flags. The flags are ignored for block compressed copies.

_xOffset_, _yOffset_: Pixel location of destination rectangle in _dstImage_. For uncompressed images, the width and height of the destination rectangle are the same as _srcRect.w_ and _srcRect.h_. Block compressed copies use the block-aligned region described below.

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

Behavior of this function is not defined if the source and destination image are the same and the source and destination rectangles overlap.

Block compressed images can be copied if the formats match exactly. All 4x4 blocks intersecting the source rectangle are copied, including pixels outside the rectangle. The destination origin is rounded down to a 4x4 block boundary, and the expanded block region must fit in the destination's block grid. No decompression, recompression, or format conversion is performed.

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
hr = CopyRectangle( *srcImage.GetImage(0,0,0), r, *destImage.GetImage(0,0,0),
   TEX_FILTER_DEFAULT, 100, 50 );
if ( FAILED(hr) )
    ...
```
