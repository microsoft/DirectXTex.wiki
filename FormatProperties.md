|[[DirectXTex]]|
|---|

These functions return properties about known DXGI formats.

```cpp
bool HasAlpha(DXGI_FORMAT fmt);
```

```cpp
size_t BitsPerPixel(DXGI_FORMAT fmt);
```

```cpp
size_t BitsPerColor(DXGI_FORMAT fmt);
```

```cpp
size_t BytesPerBlock(DXGI_FORMAT fmt);
```

```cpp
FORMAT_TYPE FormatDataType(DXGI_FORMAT fmt);
```

# Parameters

These functions all take a ``DXGI_FORMAT`` as their input value.

# Returns

Unsupported formats for the given function results in a `0` return value.

The ``FormatDataType`` function returns ``FORMAT_TYPE_FLOAT``, ``FORMAT_TYPE_UNORM``, ``FORMAT_TYPE_SNORM``, ``FORMAT_TYPE_UINT``, ``FORMAT_TYPE_SINT`` or otherwise ``FORMAT_TYPE_TYPELESS``.

# Remarks

The `BytesPerBlock` will return a 0 size for any input that is not a block-compressed (BC) format.

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.
