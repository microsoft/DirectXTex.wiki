Captures a Direct3D 11 render target and returns an image.

_This function is intended for use with tools or editor programs. For runtime/engine use, we strongly recommend using [ScreenGrab](https://github.com/Microsoft/DirectXTK/wiki/ScreenGrab) instead of DirectXTex._

     HRESULT CaptureTexture( ID3D11Device* pDevice, ID3D11DeviceContext* pContext,
        ID3D11Resource* pSource,
        ScratchImage& result );

# Example

    ScratchImage image;
    HRESULT hr = CaptureTexture( device, context, pResource, image );
    if ( SUCCEEDED(hr) )
    {
        hr = SaveToDDSFile( image.GetImages(), image.GetImageCount(), image.GetMetadata(), 
            DDS_FLAGS_NONE, filename );
        if ( FAILED(hr) )
        {
            ...

# Remarks

This function can support capturing 1D, 1D array, 2D, 2D array, cubemap, cubemap array, and 3D textures in the full range of DXGI formats.

MSAA textures are resolved before being captured.
