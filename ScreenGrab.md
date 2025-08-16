|[[DirectXTex]]|
|---|

A Direct3D 2D texture save routine for generating a "screenshot" from a render target texture. There is a function that will dump the 2D texture to a ``.DDS`` file, and another that will write using WIC (``BMP``, ``JPEG``, ``PNG``, ``TIFF``, ``GIF``, JPEG-XR / HD Photo, or other WIC supported file container).

These writers do not support array textures, 1D textures, 3D volume textures, cubemaps, or cubemap arrays. The ScreenGrab module is really designed to make a quick and light-weight solution for capturing screenshots at runtime. For more complex textures, see *DirectXTex* [[CaptureTexture]].

MSAA textures are resolved before being written.

> This is the standalone version of these functions. They are also integrated into the *DirectX Tool Kit*.

# Direct3D 9

```cpp
HRESULT SaveDDSTextureToFile(
    LPDIRECT3DSURFACE9 pSource,
    const wchar_t* fileName);

HRESULT SaveWICTextureToFile(
    LPDIRECT3DSURFACE9 pSource,
    REFGUID guidContainerFormat,
    const wchar_t* fileName,
    const GUID* targetFormat = nullptr,
    std::function<void (IPropertyBag2*)> setCustomProps = nullptr);
```

# Direct3D 11

See [DirectX Tool Kit for DX11](https://github.com/Microsoft/DirectXTK/wiki/ScreenGrab).

# Direct3D 12

See [DirectX Tool Kit for DX12](https://github.com/Microsoft/DirectXTK12/wiki/ScreenGrab).

# Returns 

These functions will succeed with an `S_OK` or will return a HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_INVALID_DATA)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or in some cases an ``HRESULT_FROM_WIN32`` result from a Win32 function failure).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

These modules are not included in the DirectXTex.lib. To use them directly add the appropriate .cpp and .h file from the `ScreenGrab` folder to your project -or- use the *DirectX Tool Kit*.
