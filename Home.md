http://go.microsoft.com/fwlink/?LinkId=248926

![DirectX Logo](https://github.com/Microsoft/DirectXTex/wiki/X_jpg.jpg) **DirectXTex**, a shared source library for reading and writing DDS files, and performing various texture content processing operations including resizing, format conversion, mip-map generation, block compression for Direct3D runtime texture resources, and height-map to normal-map conversion. This library makes use of the Windows Image Component (WIC) APIs. It also includes a simple .TGA reader and writer since this image file format is commonly used for texture content processing pipelines, but is not currently supported by a built-in WIC codec.

See this [blog post](http://blogs.msdn.com/b/chuckw/archive/2011/10/28/directxtex.aspx) for an overview.

[[DirectXTex]] library

[[Texconv]] utility

[[Texassemble]] utility

[[DDSView]] sample

Supporting code: **DDSTextureLoader**, **WICTextureLoader**, **ScreenGrab**

[[Resources]]

# CodePlex
DirectXTex is hosted on [CodePlex](http://directxtex.codeplex.com/). See that website for documentation, issues tracking, and discussions.

# Porting from D3DX
See [this post](http://blogs.msdn.com/b/chuckw/archive/2013/08/21/living-without-d3dx.aspx) for a complete listing of D3DX equivalents.