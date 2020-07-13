These functions are intended to 'promote' a DXGI format with some special property, if there is such a defined type.

```cpp
DXGI_FORMAT MakeSRGB(DXGI_FORMAT fmt);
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

# Return value

The return value is the promoted type if it exists. Otherwise, the original input type is returned.
