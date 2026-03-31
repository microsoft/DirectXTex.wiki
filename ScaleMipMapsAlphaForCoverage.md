|[[DirectXTex]]|
|---|

Scales mipmap alpha values to preserve alpha coverage based on an alpha test reference value.

> This is intended for use after generating mipimaps with [[GenerateMipMaps]]. It does not support volume mipmaps.

```cpp
HRESULT ScaleMipMapsAlphaForCoverage(
    const Image* srcImages, size_t nimages, const TexMetadata& metadata, size_t item,
    float alphaReference, ScratchImage& mipChain);
```

# Parameters

_srcImages_: The image array of miplevels to use as the image source which has _nimages_ images. The first level of the resulting _mipChain_ is set to a copy of the first image. Each level after that contains the same RGB data as the matching miplevel source image, but the alpha value is scaled.

_metadata_: Metadata describing the texture. The ``info.mipLevels`` value should match the ``nimages`` value passed to this function.

_item_: Is used when processing texture arrays to look up the right entry in ``mipChain``.

_alphaReference_: Is the alpha test reference value which ranges from 0 to 1.

_mipChain_: Is where the results are written. Generally it should be created to match the ``mipChain`` returned by [[GenerateMipMaps]] and then this function is called once for each array item to set all the values.

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, or an error code from *Windows Imaging Component*).

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, or an error code from *Windows Imaging Component*).

# Remarks
This function does not operate directly on block compressed images. See [[Decompress]] and [[Compress]].

This function cannot operate directly on a planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.

# Example

```cpp
ScratchImage baseImage;

...

ScratchImage mipChain;
hr = GenerateMipMaps( baseImage.GetImages(), baseImage.GetImageCount(),
    baseImage.GetMetadata(), TEX_FILTER_DEFAULT, 0, mipChain );
if ( FAILED(hr) )
    …

auto& info = mipChain.GetMetadata();
ScratchImage coverageMipChain;
hr = coverageMipChain.Initialize(info);
if (FAILED(hr))
   …

for (size_t item = 0; item < info.arraySize; ++item)
{
    auto img = mipChain.GetImage(0, item, 0);
    assert(img);

    hr = ScaleMipMapsAlphaForCoverage(img, info.mipLevels, info, item, 0.5f,
        coverageMipChain);
    if (FAILED(hr))
        …
}
```

# Further reading

[Computing Alpha Mipmaps](https://the-witness.net/news/2010/09/computing-alpha-mipmaps/)
