|[[DirectXTex]]|
|---|

These functions perform a Boolean test on the given DXGI format.

```cpp
bool IsValid(DXGI_FORMAT fmt);
```

```cpp
bool IsCompressed(DXGI_FORMAT fmt);
```

```cpp
bool IsPacked(DXGI_FORMAT fmt);
```

```cpp
bool IsVideo(DXGI_FORMAT fmt);
```

```cpp
bool IsPlanar(DXGI_FORMAT fmt, bool isd3d12 = false);
```

```cpp
bool IsPalettized(DXGI_FORMAT fmt);
```

```cpp
bool IsDepthStencil(DXGI_FORMAT fmt);
```

```cpp
bool IsSRGB(DXGI_FORMAT fmt);
```

```cpp
bool IsBGR(DXGI_FORMAT fmt);
```

```cpp
bool IsTypeless(DXGI_FORMAT fmt, bool partialTypeless = true);
```

# Parameters

The majority of these tests take just the ``DXGI_FORMAT`` value at *fmt*.

The ``IsTypeless`` test also takes *partialTypeless* to determine how to categorize mixed typeless types like ``DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS``.

The ``IsPlanar`` test also takes *isd3d12* since Direct3D 11 did not consider depth/stencil formats to be planar while Direct3D 12 does.

# Returns

These functions return `true` if the test succeeds, `false` otherwise.

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.
