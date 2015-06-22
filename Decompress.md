Decompresses a block-compressed (BC) image or set of BC images. 

    HRESULT Decompress( const Image& cImage, DXGI_FORMAT format,
        ScratchImage& image );

    HRESULT Decompress( const Image* cImages, size_t nimages,
        const TexMetadata& metadata,
        DXGI_FORMAT format, ScratchImage& images );

# Parameters

_cimage_: Must be a BC compressed image or this function will fail.

_format_: Format to decompress to. If set to ``DXGI_FORMAT_UNKNOWN`` the routine picks a reasonable default based on the input BC format.

# Example

    ScratchImage bcImage;

    ...

    ScratchImage destImage;
    hr = Decompress( bcImage.GetImages(), bcImage.GetImageCount(),
        bcImage.GetMetadata(),
        DXGI_FORMAT_UNKNOWN, destImage );
    if ( FAILED(hr) )
        ...

# Remark

The DirectXTex library functions allow arbitrary sized images to handle non-power-of-2 mipmapped BC textures. Note that Direct3D will not allow a resource to be created using BC format with the top-level size set to something other than a multiple of 4 in width and height, even though it does allow the mipchain below it to _not_ meet that requirement. In other words, the library allows some textures to be decompressed that are not actually valid on Direct3D 11.

See [[Compress]]
