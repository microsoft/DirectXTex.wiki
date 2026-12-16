|[[DirectXTex]]|
|---|

The **TexMetadata** structure describes a (potentially complex) image surface.

```cpp
struct TexMetadata
{
    size_t          width;
    size_t          height;
    size_t          depth;
    size_t          arraySize;
    size_t          mipLevels;
    uint32_t        miscFlags;
    uint32_t        miscFlags2;
    DXGI_FORMAT     format;
    TEX_DIMENSION   dimension;

    size_t ComputeIndex(size_t mip, size_t item, size_t slice) const;
    bool IsCubemap() const;
    bool IsPMAlpha() const;
    void SetAlphaMode(TEX_ALPHA_MODE mode);
    TEX_ALPHA_MODE GetAlphaMode() const;
    bool IsVolumemap() const;
    uint32_t CalculateSubresource(size_t mip, size_t item) const;
    uint32_t CalculateSubresource(size_t mip, size_t item, size_t plane) const;
}
```

# Fields

* **height** should be 1 for 1D textures.

* **depth** should be 1 for 1D and 2D textures.

* **arraySize** should be 1 for non-array resources. For cubemaps it should be 6. For cubemap arrays it should be a multiple of 6 (i.e. numCubes = arraySize / 6).

* **mipLevels** should be 1 for non-mipmapped images.

* **dimension** can be 1D, 2D, or 3D.  ``D3D1x_RESOURCE_DIMENSION_BUFFER`` is not a valid value.

# Methods

* **ComputeIndex**: Returns the image index given the parameters for _miplevel_ (0-based), array _item_ (0-based), and volume _slice_ (0-based). Returns size_t(-1) to indicate an out-of-range error.

* **CalculateSubresource**: Returns the proper Direct3D subresource from array index, mip level, and/or plane index.

* **IsCubemap**: Returns true if the image is defined as cubemap or cubemap array as indicated by _miscFlags_.

* **IsPMAlpha**: Returns true if the image data is premultipled alpha content (rather than straight alpha) as indicated by _miscFlags2_.

* **SetAlphaMode**: Encodes the alpha mode into the _miscFlags2_ field.

* **GetAlphaMode**: Returns the alpha mode encoded into the _miscFlags2_ field.

* **IsVolumemap**: Returns true if the image data is a volume map (i.e. 3D texture) as indicated by _dimension_.

# Exceptions

These methods are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

The alpha modes are ``TEX_ALPHA_MODE_UNKNOWN``, ``TEX_ALPHA_MODE_STRAIGHT``, ``TEX_ALPHA_MODE_PREMULTIPLIED``, ``TEX_ALPHA_MODE_OPAQUE``, and ``TEX_ALPHA_MODE_CUSTOM``. They match ``DDS_ALPHA_MODE``.

* ``TEX_DIMENSION_TEXTURE1D``, ``TEX_DIMENSION_TEXTURE2D``, and ``TEX_DIMENSION_TEXTURE3D`` are aliases for ``D3D10_RESOURCE_DIMEMSION``,  ``D3D11_RESOURCE_DIMENSION``, and ``D3D12_RESOURCE_DIMENSION`` values.

* ``TEX_MISC_TEXTURECUBE`` is an alias for the same ``D3D10_RESOURCE_MISC_FLAG`` and ``D3D11_RESOURCE_MISC_FLAG``.

* ``TEX_MISC2_ALPHA_MODE_MASK`` is a mask for _miscFlags2_ to obtain the ``TEX_ALPHA_MODE``.

* The plane index version of `CalculateSubresource` only applies for Direct3D 12. In Direct3D 11, planar surfaces are not representive as distinct subresources.

