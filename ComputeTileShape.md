|[[DirectXTex]]|
|---|

Computes the width and height of a Direct3D 11.2 or DirectX 12 Tiled Resource using the standard layouts for 64KiB tiles based on DXGI format.

```cpp
HRESULT ComputeTileShape(DXGI_FORMAT fmt, TEX_DIMENSION dimension,
    TileShape& tiling);
```

```cpp
struct TileShape
{
    size_t width;
    size_t height;
    size_t depth;
};
```

# Remarks

When using Direct3D 11 headers, the ``TileShape::GetTileShape11`` method will return a `D3D11_TILE_SHAPE` with the same data. There is also a constructor to convert from that structure.

When using Direct3D 12 headers, the ``TileShape::GetTileShape12`` method will return a `D3D12_TILE_SHAPE` with the same data. There is also a constructor to convert from that structure.
