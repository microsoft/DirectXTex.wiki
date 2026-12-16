# Coding style

The project includes an `.editorconfig` file which enforces basic editor and formatting conventions. There is a GitHub Action running GitHub's *super-linter* to run editorconfig-checker, yamllint, markdownlint, and other tools.

Source formatting is also checked with clang-format as part the GitHub Super-linter pipeline. See the [README formatting instructions](https://github.com/microsoft/DirectXTex/blob/main/README.md) for details.

# Compiler conformance

The public headers support C++11/C++14, and the library uses C++11/C++14 features and Standard Library. Command-line tools use C++17 for access to <filesystem> to properly implement long path names. Avoid all use of ``auto_ptr``, ``random_shuffle``, and other deprecated features. The library does not make use of newer C++17 language & library features such as ``string_view``, ``static_assert`` without a message, etc. although that may change in the future. The projects make use of ``/Wall``, ``/permissive-``, ``/Zc:__cplusplus``, and ``/analyze`` to ensure a high-level of C++ conformance.

> The CMake build system always uses C++17, but the MSBuild projects use a mix of C++11/C++14 and C++17.

For the few cases (such as ``if constexpr`` or ``[[fallthrough]]``) where it's important to have a C++17 feature used for better code-generation, use a ``#if (__cplusplus >= 201703L)`` guard for now.

For clang/LLVM for Windows, there is a ``CMakeList.txt`` provided to validate the code and ensure a high-level of conformance. This primarily means addressing warnings generated using ``/Wall -Wpedantic -Wextra``.

> A few of the implementation modules and headers support *Windows Subsystem for Linux* via GNUC, so in those cases we leverage C++17 mode to get it to build. For example, the ``std::size`` helper is in Visual C++ 2015 Update 3 or later even in the default C++11/C++14 mode, but for GNUC it's only there with C++17 mode enabled.

# Naming conventions

* PascalCase for class names, methods, functions, and enums.
* camelCase for class member variables, struct members
* UPPERCASE for preprocessor defines (and nameless enums)

The library does not generally make use of [Hungarian notation](https://wikipedia.org/wiki/Hungarian_notation) which as been deprecated for Win32 C++ APIs for many years, with the exception of a few uses of ``p`` for pointers and ``sz`` for strings. Member variables often start with `m` or `m_`, and standalone constants often use `c_`.

# Type usage

The use of Standard C++ types is preferred including the fundamental types supplied by the language (i.e. ``int``, ``unsigned int``, ``size_t``, ``ptrdiff_t``, ``bool``, ``true``/``false``, ``char``, ``wchar_t``) with the addition of the C99 fixed width types (i.e. ``uint32_t``, ``uint64_t``, ``intptr_t``, ``uintptr_t``, etc.)

Avoid using Windows "portability" types except when dealing directly with Win32 APIs: ``VOID``, ``UINT``, ``INT``, ``DWORD``, ``FLOAT``, ``BOOL``, ``TRUE``/``FALSE``, ``WCHAR``, ``CONST``, etc.

# Strongly-typed enum bitmask flags

To provide type-safe bitmask flags, we make use of the ``DEFINE_ENUM_FLAG_OPERATORS`` macro (in winnt.h) to make an enum work as you'd expect for bitmask flags based on recommendations in the [C+ standard](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2012/n3485.pdf) under *17.5.2.1.3 Bitmask types*.

The impact to client code is minimal, but mostly means you can't pass a ``0`` literal and must use the defined default value like ``WIC_LOADER_DEFAULT``.

We generally use ``enum`` rather than ``enum class`` because it simplifies testing the bitflags. For example, the following works with ``enum``:

```
if ((myFlags & MYFLAGS_BIT2) != 0)
```

To do the same thing with a ``enum class`` requires:

```
if ((myFlags & MYFLAGS_BIT2) == MYFLAGS_BIT2)
```

Direct3D 11 headers do *not* make use of the strongly type enum bitmask flags. For this reason, if you need a parameter such as ``D3D11_BIND_FLAG`` the  proper type is ``unsigned int``.

> Direct3D 12 headers have adopted strongly typed enum bitmask flags. If you need a parameter such as ``D3D12_RESOURCE_FLAGS`` the proper type is ``D3D12_RESOURCE_FLAGS``.

See [this blog post](https://walbourn.github.io/modern-c++-bitmask-types/).

# Unicode

The Modern C++ recommendation is to use [UTF-8 Everywhere](https://utf8everywhere.org/) except where specifically interacting with Win32 or Windows Runtime APIs which require converting to ``wchar_t`` (UTF-16LE).

* Always explicitly call the "W" or "A" versions of Win32 APIs. Prefer to convert from UTF-8 at the point of call.
* Do not rely on the macros to select "W" vs. "A", but always build with ``UNICODE`` and ``_UNICODE`` defined for safety.

Most functions in *DirectXTex* take ``wchar_t*`` since they are passed directly along to Win32 types.

# Error reporting

This library primarily uses Win32-style ``HRESULT`` error codes, although some use of the STL could result in C++ exceptions being thrown. Functions that do not make use of any potentially throwing library code are marked `noexcept`.

# SAL annotation
The library makes extensive use of SAL2 annotations (``_In_``, ``_Outptr_opt_``, etc.) which greatly improves the accuracy of the Visual C++ static code analysis (also known as PREFAST). The standard Windows headers ``#define`` them all to empty strings if not building with ``/analyze``, so they have no effect on code-generation.

# Calling-conventions
Public methods in the library are explicitly marked ``__cdecl`` to ensure consistent behavior no matter what the client code is using. Internally it is not specified as it's assumed from the default setting except where ``XM_CALLCONV`` is utilized (see the _DirectXMath_ section below). Public ``inline`` functions do not need to be explicitly marked ``__cdecl``.

> This generally only matters for 32-bit (x86) platforms which have a potential mix of many calling conventions (``__stdcall``, ``__cdecl``, ``__fastcall``, or ``__vectorcall``). For X64, ARM, and ARM64 they all generally just use one calling convention (``__fastcall``). For 64-bit (x64 native), the ``__cdecl`` is interpreted by the compiler as an alias for ``__fastcall`` so it's the same as annotating them with the default calling convention. It's still important to annotate exported public functions for x64 because it's possible to build the client using ``/Gv`` which assumes ``__vectorcall`` if nothing is specified.

> Note that annotation for the calling-convention only has to be on the function declaration/prototype as the definition will pick it up implicitly.

The ``std::function`` is used for callbacks as a general pattern so that client code can provide function pointers, lambdas, functors, etc. To support building with a mix of calling conventions, we need to annotate the ``std::function`` correctly.

```cpp
    HRESULT __cdecl SaveWICTextureToFile( /*...*/,
        std::function<void __cdecl(IPropertyBag2*)> setCustomProps
            = nullptr );
```

# DirectXMath Parameter Conventions
The library uses the [DirectXMath](https://docs.microsoft.com/windows/win32/dxmath/pg-xnamath-internals#Call_Conventions) calling convention types to improve parameter passing of ``XMVECTOR`` and ``XMMATRIX`` types.

# DLL vs. static library
The generally recommended usage of *DirectXTex* is as a static C++ library. For some scenarios, however, DLL usage can be helpful and this is supported through the CMake project via `BUILD_SHARED_LIBS=ON`. The define `DIRECTX_TEX_API` is used to export/import specific classes & methods.

For classes, the primary method is to export the whole class via `class DIRECTX_TEX_API X`. For classes using the pImpl idiom, however, we do not want to export the `Impl` class. Therefore, you have to annotate each method with `DIRECTX_TEX_API` instead of the whole class.

Note you do not dllexport `=default` or `=delete` methods.

# Further Reading
[Dual-use Coding Techniques for Games](https://aka.ms/Fo3su4)
[C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
