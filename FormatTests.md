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
bool IsPlanar(DXGI_FORMAT fmt);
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

The majority of these tests take just the ``DXGI_FORMAT`` value.

The ``IsTypeless`` test also takes *partialTypeless* to determine how to categorize mixed typeless types like ``DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS``.
