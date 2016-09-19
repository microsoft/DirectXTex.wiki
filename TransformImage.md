Creates a new image by executing a user-supplied function across an input image.

    HRESULT TransformImage(
        const Image& image,
        std::function<
            void(XMVECTOR* outPixels, const XMVECTOR* inPixels, size_t width, size_t y)
        > pixelFunc,
        ScratchImage& result );

    HRESULT TransformImage(
        const Image* srcImages, size_t nimages, const TexMetadata& metadata,
        std::function<
            void(XMVECTOR* outPixels, const XMVECTOR* inPixels, size_t width, size_t y)
        > pixelFunc,
        ScratchImage& result );

**Breaking change notice:** The first release of this function was ``Transform`` but this generic name can cause conflicts in some client code so it was renamed ``TransformImage``.

# Parameters

_pixelFunc_: A callback function to invoke for each scanline of the image which outputs the new scanline.

# Example
This function performs a colorkey or [chromakey](https://en.wikipedia.org/wiki/Chroma_key) transformation setting alpha to 0 (transparent) wherever the color is found and 1 (opaque) otherwise.

    hr = TransformImage(image->GetImages(), image->GetImageCount(), image->GetMetadata(),
        [](XMVECTOR* outPixels, const XMVECTOR* inPixels, size_t width, size_t y)
    {
        static const XMVECTORF32 s_chromaKey = { 0.f, 1.f, 0.f, 0.f };
        static const XMVECTORF32 s_tolerance = { 0.2f, 0.2f, 0.2f, 0.f };

        UNREFERENCED_PARAMETER(y);

        for (size_t j = 0; j < width; ++j)
        {
            XMVECTOR value = inPixels[j];

            if (XMVector3NearEqual(value, s_chromaKey, s_tolerance))
            {
                value = g_XMZero;
            }
            else
            {
                value = XMVectorSelect(g_XMOne, value, g_XMSelect1110);
            }
            outPixels[j] = value;
         }
    }, *timage);
    if (FAILED(hr))
        ...

# Remarks
The user-supplied function always reads & writes ``DXGI_FORMAT_R32G32B32A32_FLOAT`` data in the scanlines.

Block compressed formats are not supported. See [[Decompress]].

This function cannot operate directly on planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.
