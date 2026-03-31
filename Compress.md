|[[DirectXTex]]|
|---|

Compresses an image or set of images to a block-compressed (BC) format.

## CPU Codec
```cpp
HRESULT Compress(
    const Image& srcImage,
    DXGI_FORMAT format,
    TEX_COMPRESS_FLAGS compress, float threshold,
    ScratchImage& cImage );

HRESULT Compress(
    const Image* srcImages, size_t nimages,
    const TexMetadata& metadata,
    DXGI_FORMAT format,
    TEX_COMPRESS_FLAGS compress, float threshold,
    ScratchImage& cImages );
```

```cpp
struct CompressOptions
{
    TEX_COMPRESS_FLAGS flags;
    float              threshold;
    float              alphaWeight;
};

HRESULT CompressEx(
    const Image& srcImage,
    DXGI_FORMAT format,
    const CompressOptions& options,
    ScratchImage& cImage,
    std::function<bool (size_t, size_t)> statusCallBack = nullptr);

HRESULT CompressEx(
    const Image* srcImages, size_t nimages,
    const TexMetadata& metadata,
    DXGI_FORMAT format,
    const CompressOptions& options,
    ScratchImage& cImages,
    std::function<bool (size_t, size_t)> statusCallBack = nullptr);
```

## GPU Codec (BC6H/BC7)
```cpp
HRESULT Compress(
    ID3D11Device* pDevice,
    const Image& srcImage,
    DXGI_FORMAT format,
    TEX_COMPRESS_FLAGS compress, float alphaWeight,
    ScratchImage& image );

HRESULT Compress(
    ID3D11Device* pDevice,
    const Image* srcImages, size_t nimages,
    const TexMetadata& metadata,
    DXGI_FORMAT format,
    TEX_COMPRESS_FLAGS compress, float alphaWeight,
    ScratchImage& cImages );
```

```cpp
HRESULT CompressEx(
    ID3D11Device* pDevice,
    const Image& srcImage,
    DXGI_FORMAT format,
    const CompressOptions& options,
    ScratchImage& image, 
    std::function<bool (size_t, size_t)> statusCallBack = nullptr);

HRESULT CompressEx(
    ID3D11Device* pDevice,
    const Image* srcImages, size_t nimages,
    const TexMetadata& metadata,
    DXGI_FORMAT format,
    const CompressOptions& options,
    ScratchImage& cImages,
    std::function<bool (size_t, size_t)> statusCallBack = nullptr);
```

> GPU compression is not yet supported for DirectX 12 devices, Linux, or Windows Subsystem for Linux.

# Parameters

_device_: The DirectCompute based versions of Compress require a Direct3D 11 device with Feature Level 10.0 or greater that supports DirectCompute.

_format_: Format to compress to. Must be a BC compressed format (i.e. ``DXGI_FORMAT_BC1_UNORM``, ``DXGI_FORMAT_BC1_UNORM_SRGB`` - ``DXGI_FORMAT_BC7_UNORM``, ``DXGI_FORMAT_BC7_UNORM_SRGB``)

> Note that the DirectCompute based versions of Compress only support ``DXGI_FORMAT_BC6H_UF16``, ``DXGI_FORMAT_BC6H_SF16``, ``DXGI_FORMAT_BC7_UNORM``, and ``DXGI_FORMAT_BC7_UNORM_SRGB``

_compress_: Compress control flags

_threshold_: Threshold reference value when compressing an alpha channel for BC1 formats which support 1-bit transparency. (0 to 1 range). Typically use is to pass ``TEX_THRESHOLD_DEFAULT`` (0.5).

_alphaWeight_: Used to weight the error metric's alpha computation for the BC7 GPU compressor. Use ``TEX_ALPHA_WEIGHT_DEFAULT`` (1.0) for default, or a larger number to improve alpha accuracy potentially at the expense of the color channels.

_options_: The Ex versions take the parameters _compress_, _threshold_, _alphaWeight_, etc. using the ``CompressOptions`` structure.

_statusCallBack_: This is an optional status callback invoked during processing. If the status callback returns **false**, then the function is exited with an ``E_ABORT``.

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

If trying to use `TEX_COMPRESS_PARALLEL` and the library was built without OpenMP support, it will return `E_NOTIMPL`.

# Exceptions

The majority of these functions are marked `noexcept`, and do not throw C++ exceptions.

The functions which take a *statusCallBack* are not marked `noexcept` since it is possible for the callback itself to generate an exception.

# Related flags
``TEX_COMPRESS_DEFAULT`` Default flags.

## Dithering
* ``TEX_COMPRESS_RGB_DITHER``  Enables dithering RGB colors for BC1-3 compression
* ``TEX_COMPRESS_A_DITHER`` Enables dithering alpha channel for BC1-3 compression
* ``TEX_COMPRESS_DITHER`` Same as ``TEX_COMPRESS_RGB_DITHER`` and ``TEX_COMPRESS_A_DITHER``

## Weighting
* ``TEX_COMPRESS_UNIFORM`` By default, BC1-3 uses a perceptual weighting. By using this flag, the perceptual weighting is disabled which can be useful when using the RGB channels for other data.

## Threading
* ``TEX_COMPRESS_PARALLEL`` This opts-in to multi-threaded compression if enabled.

## Color space
* ``TEX_COMPRESS_SRGB_IN`` Indicates the input format is the sRGB format. This is implied if using a ``DXGI_FORMAT_*_SRGB`` format
* ``TEX_COMPRESS_SRGB_OUT`` Indicates the output format is the sRGB format. This is implied if using a ``DXGI_FORMAT_*_SRGB`` format
* ``TEX_COMPRESS_SRGB`` This is the same as setting both ``TEX_COMPRESS_SRGB_IN``  and ``TEX_COMPRESS_SRGB_OUT``

_The [sRGB color space](https://wikipedia.org/wiki/SRGB) overall is approximately equivalent to gamma 2.2. It's actually linear below a threshold, and gamma 2.4 beyond that._

## BC7
* ``TEX_COMPRESS_BC7_USE_3SUBSETS`` Indicates that BC7 compression should use the 3 subset modes (mode 0 and 2). Otherwise it skips these to improve compression performance. This does not usually have significant quality impacts as modes 0 & 2 are rarely selected. Also note that BC6H does not have 3-subset partition modes.

* ``TEX_COMPRESS_BC7_QUICK`` Indicates that the BC7 compression should check the minimal number of modes (typically just mode 6). This is significantly faster compression, but is not as high-quality as standard BC7. It is better quality than using BC1/BC2/BC3 compression.

# Remarks

By default, the BC1 - BC3 color encoding algorithms will use a perceptual weighting of the Red and Blue channels which usually gives better visual results for standard color textures. For textures that do not contain color data, you will likely want to use ``TEX_COMPRESS_UNIFORM`` to disable the perceptual weighting.

When compressing for BC4, only the RED channel in the original image is used. When compressing for BC5, only the RED and GREEN channels are used.

The DirectXTex library functions allow arbitrary sized images to handle non-power-of-2 mipmapped BC textures. Note that Direct3D will not allow a resource to be created using BC format with the top-level size set to something other than a multiple of 4 in width and height, even though it does allow the mipchain below it to _not_ meet that requirement. In other words, the library allows some textures to be compressed that are not actually valid on Direct3D 11.

> Note that on DirectX 12, there is an optional feature of the DirectX Agility SDK 1.4 / Windows 11 or later that does support the top-level of a BC texture not being a multiple of 4. See ``D3D12_FEATURE_DATA_D3D12_OPTIONS8.UnalignedBlockTexturesSupported``.

This function cannot operate directly on a planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.

# Example

```cpp
ScratchImage srcImage;

...

ScratchImage bcImage;
hr = Compress( srcImage.GetImages(), srcImage.GetImageCount(),
    srcImage.GetMetadata(), DXGI_FORMAT_BC3_UNORM,
    TEX_COMPRESS_DEFAULT, TEX_THRESHOLD_DEFAULT,
    bcImage );
if ( FAILED(hr) )
    ...

CompressOptions opts = {};
opts.flags = TEX_COMPRESS_DEFAULT;
opts.threshold = TEX_THRESHOLD_DEFAULT;
opts.alphaWeight = TEX_ALPHA_WEIGHT_DEFAULT;

hr = CompressEx( srcImage.GetImages(), srcImage.GetImageCount(),
    srcImage.GetMetadata(), DXGI_FORMAT_BC3_UNORM, opts,
    bcImage,
    [&](size_t current, size_t count) -> bool
    {
        // Display status as current of count
        return true;
    });
if ( FAILED(hr) )
    ...
```

# Release Notes

The software based encoder for BC6H and BC7 is computationally expensive and can be quite slow. The DirectCompute based encoder which is much faster has been integrated into the DirectXTex library, but the standalone version is also available on [GitHub](https://github.com/walbourn/directx-sdk-samples/tree/main/BC6HBC7EncoderCS).

# Threading

The CPU-based compressor will use all cores on a system if given ``TEX_COMPRESS_PARALLEL`` for the BC6H / BC7 CPU codec.

The DirectCompute GPU-based compressor makes use of the device's immediate context.

# Further reading

[Compressed Texture Resources (Direct3D 9)](https://docs.microsoft.com/windows/win32/direct3d9/compressed-texture-resources)  
[Block Compression (Direct3D 10)](https://docs.microsoft.com/windows/win32/direct3d10/d3d10-graphics-programming-guide-resources-block-compression)  
[Texture Block Compression in Direct3D 11](https://docs.microsoft.com/windows/win32/direct3d11/texture-block-compression-in-direct3d-11)  
[S3 Texture Compress](https://wikipedia.org/wiki/S3_Texture_Compression)  
[3Dc](https://wikipedia.org/wiki/3Dc)  
[OpenGL ARB BPTC](https://developer.download.nvidia.com/opengl/specs/GL_ARB_texture_compression_bptc.txt)
