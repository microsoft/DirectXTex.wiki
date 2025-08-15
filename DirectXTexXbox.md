|[[DirectXTex]]|
|---|

For _Microsoft GDK with Xbox Extensions_ and the legacy _Xbox One XDK_, there are a number of Xbox extension functions for rearranging textures for the target hardware offline. This functionality is available with the official samples and hosted in the *Auxiliary* folder on GitHub.

> The **xtexconv** sample for the [GDKX](https://github.com/microsoft/Xbox-GDK-Samples/tree/main/Samples/Tools/xtexconv) or [XDK](https://aka.ms/atgsplxtexconv) is a variant of the [[texconv]] command-line tool that uses these extensions.

These extensions are only usable by [Xbox registered developers](https://www.xbox.com/en-US/developers) via the NDA SDKs since it uses a private library.

> Legacy Xbox One XDK support has been retired.

# Header

```cpp
#include "DirectXTexXbox.h"
```
# Namespace
All the functions in the library are in the **Xbox** C++ namespace.

# Functions
* **GetMetadataFromDDSMemory**, **LoadFromDDSMemory**, **LoadFromDDSFile**, **SaveToDDSMemory**, **SaveToDDSFile**, **EncodeDDSHeader** - Variants of the [[DDS I/O Functions]] that write the tiled/detiled versions of data in a custom DDS variant.

* **Tile** - Converts 'standard' to 'tiled' textures
* **Detile** - Converts 'tiled' to 'standard' textures

* **CreateTexture**, **CreateShaderResourceView** - Variants that use placement creation of textures with tiled/detiled data.
* **FreeTextureMemory** - Releases memory allocated by these variants.
Helper for creating your own DDS files
# Structures
**XboxImage** is a variant of [[Image]] with additional metadata.

# Returns

These functions will succeed with an `S_OK` or will return an HRESULT error code (``E_INVALIDARG``, ``E_OUTOFMEMORY``, ``E_FAIL``, ``E_POINTER``, ``E_UNEXPECTED``, ``HRESULT_FROM_WIN32(ERROR_ARITHMETIC_OVERFLOW)``, ``HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)``, or an error code from *Windows Imaging Component*).

# Exceptions

These functions are marked `noexcept`, and do not throw C++ exceptions.

# Adding to a VS solution
## Using project-to-project references
In your application's solution, right-click on the Solution and use "Add \ Existing Project..." to add the appropriate ``.vcxproj`` file to your solution.

<table>
 <tr>
  <td>DirectXTex_GDK_2022</td>
  <td>For the Gaming.Xbox.*.x64 platforms, this project includes the extension functions.</td>
 </tr>
 <tr>
  <td>DirectXTex_GXDK_PC_2022</td>
  <td>This project is a variant of <i>DirectXTex_Desktop_2022</i> that includes the extensions for PC-hosted content tools for Microsoft GDKX development.</td>
 </tr>
</table>

<table>
 <tr>
  <td>DirectXTex_GDK_2019</td>
  <td>For the Gaming.Xbox.*.x64 platforms, this project includes the extension functions.</td>
 </tr>
 <tr>
  <td>DirectXTex_GXDK_PC_2019</td>
  <td>This project is a variant of <i>DirectXTex_Desktop_2019</i> that includes the extensions for PC-hosted content tools for Microsoft GDKX development.</td>
 </tr>
</table>

## Using the vcpkg C++ library manager
When using [vcpkg](https://github.com/microsoft/vcpkg) C++ Library Manager, the `xbox` feature will add this functionality if the *Microsoft GDK with Xbox Extensions* is available.

## Dependencies

These functions make use of the **XG** Library.

