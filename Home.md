http://go.microsoft.com/fwlink/?LinkId=248926
 
[![GitHub All Releases](https://img.shields.io/github/downloads/Microsoft/DirectXTex/total?style=for-the-badge) ![GitHub Release Date](https://img.shields.io/github/release-date/Microsoft/DirectXTex?style=for-the-badge)](https://github.com/microsoft/DirectXTex/releases/latest)

[![Nuget UWP](https://img.shields.io/nuget/dt/directxtex_uwp?label=NuGet%20%28UWP%29&style=for-the-badge)](https://www.nuget.org/packages/directxtex_uwp/) [![Nuget Win32](https://img.shields.io/nuget/dt/directxtex_desktop_2017?label=NuGet%20%28Win32%29&style=for-the-badge)](https://www.nuget.org/packages/directxtex_desktop_2017/) [![Nuget Win10](https://img.shields.io/nuget/dt/directxtex_desktop_win10?label=NuGet%20%28Win10%29&style=for-the-badge)](https://www.nuget.org/packages/directxtex_desktop_win10/) [![Nuget VS2015](https://img.shields.io/nuget/dt/directxtex_desktop_2015?label=NuGet%20%28VS2015%29&style=for-the-badge)](https://www.nuget.org/packages/directxtex_desktop_2015/)

![GitHub last commit](https://img.shields.io/github/last-commit/Microsoft/DirectXTex?style=for-the-badge)
![Azure DevOps build](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/1143?style=for-the-badge)
![Azure DevOps test suite build](https://img.shields.io/azure-devops/build/mscodehub/ca4f06c8-d88d-40fb-ada3-b70b24a98714/1154?label=BUILD%20%28TEST%20SUITE%29&style=for-the-badge)

![DirectX Logo](https://github.com/Microsoft/DirectXTex/wiki/X_jpg.jpg) **DirectXTex**, a shared source library for reading and writing ``.DDS`` files, and performing various texture content processing operations including resizing, format conversion, mip-map generation, block compression for Direct3D runtime texture resources, and height-map to normal-map conversion. This library makes use of the Windows Image Component (WIC) APIs. It also includes simple ``.TGA`` and ``.HDR`` readers and writers since these image file format are commonly used for texture content processing pipelines, but are not supported by a built-in WIC codec.

See this [blog post](https://walbourn.github.io/directxtex/) for an overview.

[[DirectXTex]] library

[[Texconv]] utility

[[Texassemble]] utility

[[Texdiag]] utility

[[DDSView]] sample

[[Image formats]]

[[Resources]]

# CodePlex
DirectXTex was formerly hosted on [CodePlex](http://directxtex.codeplex.com/).

# NuGet
DirectXTex is also available on NuGet
* [Universal Windows Platform apps](https://www.nuget.org/packages/directxtex_uwp)
* [Windows desktop app using VS 2017 or VS 2019](https://www.nuget.org/packages/directxtex_desktop_2017)
* [Windows desktop app using VS 2017 or VS 2019 for Windows 10](https://www.nuget.org/packages/directxtex_desktop_win10)

# Porting from D3DX
See [this post](https://aka.ms/Kfsdiu) for a complete listing of D3DX equivalents.

# DirectXTex vs. DirectX Tool Kit
The _DirectXTex_ library is designed a full-featured texture processing library that includes a sophisticated DDS file reader. This reader can handle numerous legacy formats and automatically performs required conversions. This makes it extremely useful in tools and content pipelines, but is far more code that is really needed for a game or application at runtime that loads 'cooked' textures.

Instead, a game or application should make use of **DDSTextureLoader** ([DX9](https://github.com/microsoft/DirectXTex/tree/master/DDSTextureLoader) / [DX11](https://github.com/Microsoft/DirectXTK/wiki/DDSTextureLoader) / [DX12](https://github.com/Microsoft/DirectXTK12/wiki/DDSTextureLoader)) and/or **WICTextureLoader** ([DX9](https://github.com/microsoft/DirectXTex/tree/master/WICTextureLoader) / [DX11](https://github.com/Microsoft/DirectXTK/wiki/WICTextureLoader) / [DX12](https://github.com/Microsoft/DirectXTK12/wiki/WICTextureLoader)). These modules provide light-weight versions of texture creation from ``.dds``, ``.bmp``, ``.png``, ``.gif``, ``.jpg``, ``.tif``, and JPEG-XR / HD Photo files. **ScreenGrab** ([DX9](https://github.com/microsoft/DirectXTex/tree/master/ScreenGrab) / [DX11](https://github.com/Microsoft/DirectXTK/wiki/ScreenGrab) / [DX12](https://github.com/Microsoft/DirectXTK12/wiki/ScreenGrab)) is a light-weight screenshot capture utility for writing out the same file types.

These modules are included in _DirectX Tool Kit_ ([DX11](http://go.microsoft.com/fwlink/?LinkId=248929) and [DX12](http://go.microsoft.com/fwlink/?LinkID=615561)), and there are 'standalone' versions available in the _DirectXTex_ distribution as well.

See [Direct3D 11 Textures and Block Compression](https://walbourn.github.io/direct3d-11-textures-and-block-compression/)

# Xbox One XDK
The **xtexconv** sample also includes some auxiliary platform-specific functionality for Xbox One XDK development on the [Microsoft Game Developer Network](https://developer.xboxlive.com/en-us/platform/development/education/Pages/Samples.aspx) (_access required_). This includes functions for tiling & de-tiling textures, and a variant ``.DDS`` file reader/writer for storing tiled textures. The [DirectX Tool Kit](http://go.microsoft.com/fwlink/?LinkId=248929) includes the [XboxDDSTextureLoader](https://github.com/Microsoft/DirectXTK/wiki/XboxDDSTextureLoader) for using placement texture creation using this DDS file variant.

# Windows SDK Sample
There is another version of the _DirectXTex_ library and the ``texconv`` utility as an official Microsoft Windows SDK Sample on [MSDN Code Gallery](http://code.msdn.microsoft.com/windowsdesktop/DirectX-11-Texture-fecd4824). It is functionality similar to the June 2013 release.

# IHV compressors
The various video independent hardware vendors (IHVs) have their own texture toolsets as well.

* [AMD Compress](http://developer.amd.com/tools-and-sdks/graphics-development/amdcompress/) and [Compressonator](http://gpuopen.com/gaming-product/compressonator/)

* Intel ISPC compressors: [BC6H](https://software.intel.com/en-us/articles/fast-ispc-texture-compressor-update), [BC7](http://software.intel.com/en-us/articles/fast-ispc-texture-compressor)    
[Intel Texture Works Plugin for Photoshop](https://github.com/GameTechDev/Intel-Texture-Works-Plugin)

* [NVIDIA Texture Tools](https://github.com/castano/nvidia-texture-tools)  
[NVIDIA Texture Tools for Adobe Photoshop](https://developer.nvidia.com/nvidia-texture-tools-adobe-photoshop)


_Note that the NVIDIA tools haven't been updated in some time, and are currently missing support for the DX10 header extension, BC6H, and BC7._

# Credits

The DirectXTex library is the work of Chuck Walbourn, with contributions from Matt Lee, Xin Huang, Craig Peeper, and the numerous other Microsoft engineers who developed the D3DX utility library over the years.
