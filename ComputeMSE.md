|[[DirectXTex]]|
|---|

Computes the mean-squared error for each component based on two input images.

```cpp
HRESULT ComputeMSE(
    const Image& image1, const Image& image2,
    float& mse, float* mseV,
    CMSE_FLAGS flags = CMSE_DEFAULT );
```

# Parameters

_flags_: a combination of the following flags
* ``CMSE_DEFAULT`` Default flags

* ``CMSE_IMAGE1_SRGB`` Indicates image1 should have sRGB -> scRGB conversion applied before comparison.
* ``CMSE_IMAGE2_SRGB`` Indicates image2 should have sRGB -> scRGB conversion applied before comparison.

* ``CMSE_IMAGE1_X2_BIAS`` Indicates image1 should have the UNORM -> SNORM conversion applied before comparison.
* ``CMSE_IMAGE2_X2_BIAS`` Indicates image2 should have the UNORM -> SNORM conversion applied before comparison.

* ``CMSE_IGNORE_RED`` Indicates comparison should ignore differences in the RED (X) channel.
* ``CMSE_IGNORE_GREEN`` Indicates comparison should ignore differences in the GREEN (Y) channel.
* ``CMSE_IGNORE_BLUE`` Indicates comparison should ignore differences in the BLUE (Z) channel.
* ``CMSE_IGNORE_ALPHA`` Indicates comparison should ignore differences in the ALPHA (W) channel.

_mse_: The sum of the channel mean-squared error.

_mseV_: Points to an array of 4 floats which holds the individual channel mean-squared error. Can be nullptr.

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, or ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks
Image data is converted to ``DXGI_FORMAT_R32G32B32A32_FLOAT`` for this operation. BC data is automatically decompressed.

This function cannot operate directly on a planar format image. See [[ConvertToSinglePlane]] for a method for converting planar data to a format that is supported by this routine.
