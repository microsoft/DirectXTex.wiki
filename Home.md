https://go.microsoft.com/fwlink/?LinkId=248926

[![OpenSSF Best Practices](https://www.bestpractices.dev/projects/8936/badge)](https://www.bestpractices.dev/projects/8936)

[![GitHub All Releases](https://img.shields.io/github/downloads/Microsoft/DirectXTex/total?style=for-the-badge) ![GitHub Release Date](https://img.shields.io/github/release-date/Microsoft/DirectXTex?style=for-the-badge)](https://github.com/microsoft/DirectXTex/releases/latest)

[![Nuget UWP](https://img.shields.io/nuget/dt/directxtex_uwp?label=NuGet%20%28UWP%29&style=for-the-badge)](https://www.nuget.org/packages/directxtex_uwp/) [![Nuget Win10](https://img.shields.io/nuget/dt/directxtex_desktop_win10?label=NuGet%20%28Win10%29&style=for-the-badge)](https://www.nuget.org/packages/directxtex_desktop_win10/)

![GitHub last commit](https://img.shields.io/github/last-commit/Microsoft/DirectXTex?style=for-the-badge)
![Code size](https://img.shields.io/github/languages/code-size/Microsoft/DirectXTex?style=for-the-badge)
![Vcpkg Version](https://img.shields.io/vcpkg/v/directxtex?style=for-the-badge)
![WinGet Package Version](https://img.shields.io/winget/v/Microsoft.DirectXTex.Texassemble?style=for-the-badge&label=winget)

![Azure DevOps VS 2022](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2167?label=BUILD%20%28VS%202022%29&style=for-the-badge)

![Azure DevOps GDK](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2176?label=BUILD%20%28GDK%20VS%202022%29&style=for-the-badge)

![Azure DevOps GDK Xbox Exts](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2186?label=BUILD%20GDK%20%28Xbox%29&style=for-the-badge)
![Azure DevOps GDK Xbox Exts](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2187?label=BUILD%20GDK%20%28Xbox%20VS%202022%29&style=for-the-badge)

![Azure DevOps CMake](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2168?label=BUILD%20%28CMake%29&style=for-the-badge)
![Azure DevOps CMake Latest](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2169?label=BUILD%20%28CMake%20VS%202022%29&style=for-the-badge)

![GitHub Actions Workflow Ubuntu](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/wsl.yml?style=for-the-badge&label=WSL%20(GCC%2012%2F13%2F14%20CLANG%2016%2F17%2F18))
![Azure DevOps WSL 11](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2171?label=BUILD%20%28WSL%20GCC%2011%29&style=for-the-badge)
![Azure DevOps MinGW](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2172?label=BUILD%20%28MinGW%29&style=for-the-badge)

![Azure DevOps test suite build](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/2174?label=BUILD%20%28TEST%20SUITE%20VS%202022%29&style=for-the-badge)
![GitHub Actions test suite VS 2022/VS2026](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/test.yml?style=for-the-badge&label=TEST%20SUITE%20(VS%202026))
![GitHub Actions native arm64 build](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/arm64.yml?style=for-the-badge&label=TEST%20SUITE%20(ARM64))

![GitHub Actions Workflow Build Verification Test x64](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/bvt.yml?style=for-the-badge&label=BVT%20(x64))
![GitHub Actions Workflow Build Verification Test arm64](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/arm64bvt.yml?style=for-the-badge&label=BVT%20(ARM64))
![GitHub Actions Workflow Build Verification Test auxiliary](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/auxbvt.yml?style=for-the-badge&label=BVT%20(Auxiliary))
![GitHub Actions Workflow using VCPKG](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/vcpkg.yml?style=for-the-badge&label=VCPKG)
![GitHub Actions Workflow Super-Linter](https://img.shields.io/github/actions/workflow/status/Microsoft/DirectXTex/lint.yml?style=for-the-badge&label=LINT)

![DirectX Logo](https://github.com/Microsoft/DirectXTex/wiki/X_jpg.jpg) **DirectXTex**, a shared source library for reading and writing ``.DDS`` files, and performing various texture content processing operations including resizing, format conversion, mip-map generation, block compression for Direct3D runtime texture resources, and height-map to normal-map conversion. This library makes use of the Windows Image Component (WIC) APIs. It also includes simple ``.TGA`` and ``.HDR`` readers and writers since these image file format are commonly used for texture content processing pipelines, but are not supported by a built-in WIC codec.

See this [blog post](https://walbourn.github.io/directxtex/) for an overview. For some recent changes, see [this blog post](https://walbourn.github.io/github-project-updates-2025/).

[[Getting Started]]

[[Integration]]

[[DirectXTex]] library

[[Texconv]] utility

[[Texassemble]] utility

[[Texdiag]] utility

[[DDSView]] sample

[[Image formats]]

[[Resources]]

# NuGet

DirectXTex is also available from the NuGet Gallery:
- [Windows desktop app using VS 2022 or VS 2026 for Windows 10 / DX 12](https://www.nuget.org/packages/directxtex_desktop_win10) *includes ARM64*
- [Universal Windows Platform apps using VS 2022](https://www.nuget.org/packages/directxtex_uwp)

# vcpkg C++ Package Manager

DirectXTex has a vcpkg installation [port](https://github.com/microsoft/vcpkg/tree/master/ports/directxtex) as well.

# Porting from D3DX
See [this post](https://aka.ms/Kfsdiu) for a complete listing of D3DX equivalents.

# DirectXTex vs. DirectX Tool Kit
The _DirectXTex_ library is designed a full-featured texture processing library that includes a sophisticated DDS file reader. This reader can handle numerous legacy formats and automatically performs required conversions. This makes it extremely useful in tools and content pipelines, but is far more code that is really needed for a game or application at runtime that loads 'cooked' textures.

Instead, a game or application should make use of [[DDSTextureLoader]] or [[WICTextureLoader]]. These modules provide light-weight versions of texture creation from ``.dds``, ``.bmp``, ``.png``, ``.gif``, ``.jpg``, ``.tif``, and JPEG-XR / HD Photo files. [[ScreenGrab]] is a light-weight screenshot capture utility for writing out the same file types.

These modules are included in _DirectX Tool Kit_ ([DX11](https://go.microsoft.com/fwlink/?LinkId=248929) and [DX12](https://go.microsoft.com/fwlink/?LinkID=615561)), and there are 'standalone' versions available in the _DirectXTex_ distribution as well.

If you are wanting to load DDS files on non-Direct3D platforms, take a look at [this project](https://github.com/redorav/ddspp).

See [Direct3D 11 Textures and Block Compression](https://walbourn.github.io/direct3d-11-textures-and-block-compression/)

# Xbox
The **xtexconv** sample also includes some auxiliary platform-specific functionality for Xbox One XDK / Microsoft GDKX development, which are in the *Auxiliary* folder. This includes functions for tiling & de-tiling textures, and a variant ``.DDS`` file reader/writer for storing tiled textures. The *DirectX Tool Kit* includes the XboxDDSTextureLoader [DX11](https://github.com/Microsoft/DirectXTK/wiki/XboxDDSTextureLoader) / [DX12](https://github.com/Microsoft/DirectXTK12/wiki/XboxDDSTextureLoader) for using placement texture creation using this DDS file variant.

# BC/DXT compression

The implementation of BC1-BC7 software compression & decompression in this library comes from the D3DX library, with some fixes included from Xbox variant libraries (XGraphics) for BC1-5. The intent of the software library here is a 'reference' compression scheme for these formats. In other words, it should always be as good as or better than legacy D3DX9/D3DX10/D3DX11.

The GPU implementation of BC6H/BC7 is from the **BC6HBC7EncoderCS** DirectCompute 4.0 sample that originally shipped in the legacy DirectX SDK.

## IHV compressors
The various video independent hardware vendors (IHVs) have their own texture toolsets as well.

* [AMD Compress](https://developer.amd.com/tools-and-sdks/graphics-development/amdcompress/) and [Compressonator](https://github.com/GPUOpen-Tools/compressonator)

* Intel ISPC compressors: [BC6H](https://software.intel.com/en-us/articles/fast-ispc-texture-compressor-update), [BC7](https://software.intel.com/en-us/articles/fast-ispc-texture-compressor), [ISPCTextureCompressor](https://github.com/GameTechDev/ISPCTextureCompressor)
[Intel Texture Works Plugin for Photoshop](https://github.com/GameTechDev/Intel-Texture-Works-Plugin)

* [NVIDIA Texture Tools](https://github.com/castano/nvidia-texture-tools)
[NVIDIA Texture Tools for Adobe Photoshop](https://developer.nvidia.com/nvidia-texture-tools-adobe-photoshop)

_Note that the NVIDIA tools haven't been updated in some time, and are currently missing support for the DX10 header extension, BC6H, and BC7._

## OSS libraries

* Aras Pranckevičius & Michael Schmidt: [bcdec](https://github.com/iOrange/bcdec)
* Binomial: [bc7e](https://github.com/BinomialLLC/bc7e)
* Eric Lasota: [convection](https://github.com/elasota/ConvectionKernels)
* Fabian Giesen & Sean Barrett: [stb](https://github.com/nothings/stb/blob/master/stb_dxt.h)
* Ignacio Castano: [icbc](https://github.com/castano/icbc)
* Rich Geldreich: [rgbcx, bc7enc](https://github.com/richgel999/bc7enc), [bc7enc_rdo](https://github.com/richgel999/bc7enc_rdo)
* Simon Brown: [libsquish](https://oblivioncth.github.io/libsquish/)

# Support

For questions, consider using [Stack Overflow](https://stackoverflow.com/questions/tagged/directxtk) with the *directxtk* tag, or the [DirectX Discord Server](https://discord.gg/directx) in the *dx12-developers* or *dx9-dx11-developers* channel.

For bug reports and feature requests, please use GitHub [issues](https://github.com/microsoft/DirectXTex/issues) for this project.

# Security

The DirectXTex library functions are invoked by client code. While effort is made to validate parameters and arguments in code, the client code is responsible for validating any relevant user-input. The primary security focus for DirectXTex is the image loading code which process potentially untrusted content from disk/memory. When using Windows Imaging Component (WIC), that component has a strong security guarantee and validation story for security vulnerabilities. For the custom DDS, HDR, and TGA codecs, significant hardening and validation has been applied and the code is subject to file-fuzzing.

This project is subject to Microsoft's Open Source [Security Policy](https://github.com/microsoft/DirectXTex/blob/main/SECURITY.md).

For a list of known vulnerabilities, see [GitHub](https://github.com/microsoft/DirectXTex/security/advisories).

A [minisign](https://jedisct1.github.io/minisign/) signature file is attached to the GitHub release. To verify the signature, download the `.minisig` file and `.zip` and run:

```
winget install --id jedisct1.minisign -e
minisign -Vm DirectXTex-???.zip -P RWTzwEYN1MsFqkM7jZSD40qno+B4scRpbEYkiAvP6fpEE1D+r/IA9Dqc
```

The pre-built binaries attached to the release are Authenticode signed with the *Microsoft 3rd Party Application Component* certificate.

# Roadmap

Planned work is implementing DirectX12 features like the DirectCompute-based GPU BC6/BC7 codec (currently only supports DirectX 11), and an implementation of Standard Swizzle.

New command-line tools are planned `texenvmap` for generating various styles of environment maps, and `textile` for processing data for texture tiling.

# Contributing

This project welcomes contributions and suggestions. Most contributions require you to agree to a Contributor License Agreement (CLA) declaring that you have the right to, and actually do, grant us the rights to use your contribution. For details, visit https://cla.opensource.microsoft.com.

When you submit a pull request, a CLA bot will automatically determine whether you need to provide a CLA and decorate the PR appropriately (e.g., status check, comment). Simply follow the instructions provided by the bot. You will only need to do this once across all repos using our CLA.

Tests for new features should also be submitted as a PR to the [Test Suite](https://github.com/walbourn/directxtextest/wiki) repository.

Information on coding-style can be found [here](https://github.com/microsoft/DirectXTK/wiki/Implementation).

# Code of Conduct

This project has adopted the [Microsoft Open Source Code of Conduct](https://opensource.microsoft.com/codeofconduct/). For more information see the [Code of Conduct FAQ](https://opensource.microsoft.com/codeofconduct/faq/) or contact [opencode@microsoft.com](mailto:opencode@microsoft.com) with any additional questions or comments.

# Trademarks

This project may contain trademarks or logos for projects, products, or services. Authorized use of Microsoft trademarks or logos is subject to and must follow [Microsoft's Trademark & Brand Guidelines](https://www.microsoft.com/en-us/legal/intellectualproperty/trademarks/usage/general). Use of Microsoft trademarks or logos in modified versions of this project must not cause confusion or imply Microsoft sponsorship. Any use of third-party trademarks or logos are subject to those third-party's policies.

# Governance

This project currently runs on a 'single-maintainer' governance model run by Chuck Walbourn. Contributions and participation from others is encouraged, but over the years it's mostly been a solo project.

# Credits

The DirectXTex library is the work of Chuck Walbourn, with contributions from Matt Lee, Xin Huang, Craig Peeper, and the numerous other Microsoft engineers who developed the D3DX utility library over the years.

Thanks to Paul Penson for his help with the implementation of ``MemoryStreamOnBlob``.

Thanks to Andrew Farrier and Scott Matloff for their on-going help with code reviews.

Thanks to Park DongHa for their contribution of the JPEG/PNG auxiliary functions.

Thanks to Isaac Plunkett, Danny Chen, Jesse Natalie, and James Stanard for their help with the Standard Swizzle implementation.
