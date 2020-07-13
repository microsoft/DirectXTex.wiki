These functions perform a Boolean test on the given DXGI format

```cpp
constexpr bool __cdecl IsValid(_In_ DXGI_FORMAT fmt);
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
bool IsTypeless(DXGI_FORMAT fmt, bool partialTypeless = true);
```
