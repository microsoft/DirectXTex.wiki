|[[DirectXTex]]|
|---|

Converts a planar image (such as 4:2:0 or 4:1:1 video format) to a non-planar format (typically 4:2:2 for video formats). Planar formats are not supported by other texture functions, so this routine can be used to convert planar data to a form that other functions will operate on.

```cpp
HRESULT ConvertToSinglePlane(
    const Image& srcImage,
    ScratchImage& image );

HRESULT ConvertToSinglePlane(
    const Image* srcImages, size_t nimages,
    const TexMetadata& metadata,
    ScratchImage& image );
```

# Remarks
The pixel format of the resulting image is determined by the format of the input. For example NV11 and NV12 are always converted to YUY2.

[Recommended 8-Bit YUV Formats for Video Rendering](https://docs.microsoft.com/en-us/windows/desktop/medfound/recommended-8-bit-yuv-formats-for-video-rendering)  
[10-bit and 16-bit YUV Video Formats](https://docs.microsoft.com/en-us/windows/desktop/medfound/10-bit-and-16-bit-yuv-video-formats)
