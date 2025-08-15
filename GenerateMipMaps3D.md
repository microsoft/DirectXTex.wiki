|[[DirectXTex]]|
|---|

Generates mipmaps for a 3D volume texture from a set of images representing the slices.

> This generates mipmaps for 3D dimension textures (a.k.a. volume textures). For 1D and 2D dimension textures, see [[GenerateMipMaps]].

```cpp
HRESULT GenerateMipMaps3D( const Image* baseImages, size_t depth,
    TEX_FILTER_FLAGS filter, size_t levels,
    ScratchImage& mipChain );

HRESULT GenerateMipMaps3D( const Image* srcImages, size_t nimages,
    const TexMetadata& metadata,
    TEX_FILTER_FLAGS filter, size_t levels,
    ScratchImage& mipChain );
```

# Parameters

_baseImages_/_srcImages_: The mipmap chain is created by repeatedly down-sizing the slices of base images. The first level of the resulting _mipChain_ is set to a copy of the input baseImages.

_depth_: The Z dimension of the volume texture which is also the number of slices in the baseImages array.

_filter_: See [[Filter Flags]]. Note that for non-power-of-2 depth volume maps, only ``TEX_FILTER_TRIANGLE`` will give the expected results. It therefore defaults to Triangle for non-pow-of-2 volume maps, otherwise it defaults to Fant/Box.

_levels_: Number of mip map levels including base. A value of 0 indicates creating a full mipmap chain down to 1x1x1.

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, or an error code from *Windows Imaging Component*).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

This function does not operate directly on block compressed images. See [[Decompress]] and [[Compress]].

This function cannot operate directly on a planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.

Each miplevel of a 3D volume texture is half the size in width & height and half the number of slices of the one above to a minimum of 1.

This function does not make use of WIC for resizing since volume textures require 3D filtering methods.

**Note:** All slices in a miplevel must be in contiguous memory for working with Direct3D, which is how _ScratchImage_ is implemented.

# Example

```cpp
ScratchImage baseImages;

...

ScratchImage mipChain;
hr = GenerateMipMaps3D( baseImages.GetImages(), baseImages.GetImageCount(),
    baseImages.GetMetadata(), TEX_FILTER_DEAFULT, 0, mipChain );
if ( FAILED(hr) )
    ...
```
