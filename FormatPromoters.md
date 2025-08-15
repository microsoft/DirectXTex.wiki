|[[DirectXTex]]|
|---|

These functions are intended to 'promote' a DXGI format with some special property, if there is such a defined type.

```cpp
DXGI_FORMAT MakeSRGB(DXGI_FORMAT fmt);
```

```cpp
DXGI_FORMAT MakeLinear(DXGI_FORMAT fmt);
```

```cpp
DXGI_FORMAT MakeTypeless(DXGI_FORMAT fmt);
```

```cpp
DXGI_FORMAT MakeTypelessUNORM(DXGI_FORMAT fmt);
```

```cpp
DXGI_FORMAT MakeTypelessFLOAT(DXGI_FORMAT fmt);
```

# Parameters

These functions all take a ``DXGI_FORMAT`` as input.

# Returns

The return value is the promoted type if it exists. Otherwise, the original input type is returned.

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Remarks

``MakeTypelessUNORM`` will promote a ``_TYPELESS`` format to a matching ``_UNORM`` data type if it exists. Otherwise it returns the original type.

``MakeTypelessFLOAT`` will promote a ``_TYPELESS`` format to a matching ``_FLOAT`` data type if it exists. Otherwise it returns the original type.
