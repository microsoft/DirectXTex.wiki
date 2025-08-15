|[[DirectXTex]]|
|---|

The majority of DirectXTex functions make use of a WIC factory object. This object is normally created on-demand the first time that ``GetWICFactory`` is called.

```cpp
IWICImagingFactory* GetWICFactory(bool& iswic2);
```

```cpp
void SetWICFactory(IWICImagingFactory* pWIC);
```

> This function is not supported on Linux or Windows Subsystem for Linux.

# Returns

`GetWICFactory` returns a pointer to the factory interface, or a nullptr on failure.

# Exceptions

This function is marked `noexcept`, and does not throw C++ exceptions.

# Remarks

The on-demand WIC factory object is normally not released on exit. To ensure it is released for a 'clean exit' you can use ``SetWICFactory(nullptr);``.

# Threading

The ``GetWICFactory`` function is thread-safe.

