|[[DirectXTex]]|
|---|

The **Blob** class is a simple container for binary data, typically used as the result for "save to memory" functions.

# Methods

* **Initialize**: Creates a blob that contains ``size`` bytes of data.

* **Release**: Releases the memory owned by the blob.

* **GetBufferPointer**: Returns a ``uint8_t*`` pointer to the blob's data memory.

* **GetConstBufferPointer**: Returns a ``const uint8_t*`` pointer to the blob's data memory.

* **GetBufferSize**: Returns the size of the blob's data memory in bytes.

* **Trim**: Used to reduce the reported size via ``GetBufferSize``. Only succeeds if the new size is less-than-or-equal-to the blob's data memory size.

* **Resize**: Used to resize the buffer. Any existing data is copied to the new buffer (or at least as much as will fit).

# Returns

The `Initialize`, `Resize`, and `Trim` functions return a `HRESULT` error code (``E_INVALIDARG`` or ``E_OUTOFMEMORY``).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.
