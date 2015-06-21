# Presentations
Gamefest 2011 - [Presentation Modern Texture Content Pipelines](http://www.microsoft.com/download/en/details.aspx?id=27853)

Gamefest 2010 - [Block Compression Smorgasbord](http://download.microsoft.com/download/D/8/D/D8D077EF-CB8C-4CCA-BC24-F2CDE3F91FAA/Block_Compression_Smorgasbord_US.zip)

# Blog posts

## DirectX SDK and Games for Windows Blog
[GitHub](http://blogs.msdn.com/b/chuckw/archive/2015/04/18/github.aspx)

[CodePlex July 2014 Refresh](http://blogs.msdn.com/b/chuckw/archive/2014/07/31/codeplex-july-2014-refresh.aspx)

[CodePlex VS 2013 Refresh](http://blogs.msdn.com/b/chuckw/archive/2013/10/29/codeplex-vs-2013-refresh.aspx)

[DirectXTex and Effects 11 Update](http://blogs.msdn.com/b/chuckw/archive/2013/08/15/directxtex-and-effects-11-update.aspx)

[DirectXTex Update](http://blogs.msdn.com/b/chuckw/archive/2013/06/15/directxtex-update.aspx)

[DirectXTex](http://blogs.msdn.com/b/chuckw/archive/2011/10/28/directxtex.aspx)

[Direct3D 11 Textures and Block Compression](http://blogs.msdn.com/b/chuckw/archive/2012/05/04/direct3d-11-textures-and-block-compression.aspx)

[Windows Imaging Component and Windows 8](http://blogs.msdn.com/b/chuckw/archive/2012/11/19/windows-imaging-component-and-windows-8.aspx)

[Visual Studio 2013 and Windows 8.1 SDK RTM are now available](http://blogs.msdn.com/b/chuckw/archive/2013/10/18/visual-studio-2013-and-windows-8-1-sdk-rtm-are-now-available.aspx)

[Visual Studio 2012 and Windows 8.0 SDK RTM are now available](http://blogs.msdn.com/b/chuckw/archive/2012/08/15/visual-studio-2012-and-windows-8-0-sdk-rtm-are-now-available.aspx)

[The DDS File Format Lives](http://blogs.msdn.com/b/chuckw/archive/2010/02/05/the-dds-file-format-lives.aspx)

# MSDN
[DDS Programmer's Guide](http://msdn.microsoft.com/en-us/library/bb943991.aspx)

[Compressed Texture Resources (Direct3D 9)](http://msdn.microsoft.com/en-us/library/bb204843.aspx)

[Block Compression (Direct3D 10)](http://msdn.microsoft.com/en-us/library/bb694531.aspx)

[Texture Block Compression in Direct3D 11](http://msdn.microsoft.com/en-us/library/windows/desktop/hh308955.aspx)

# Block compression
[Understanding BCn Texture Compression Formats](http://www.reedbeta.com/blog/2012/02/12/understanding-bcn-texture-compression-formats/)

[BC1, BC2, and BC3 use the S3 Texture Compression (S3TC) algorithm](http://en.wikipedia.org/wiki/S3_Texture_Compression)

[BC4 is the 3Dc+ algorithm, BC5 is 3Dc algorithm originally developed by ATI](http://en.wikipedia.org/wiki/3Dc)

[BC6H and BC7 use the BPTC algorithm originally developed by NVIDIA](http://developer.download.nvidia.com/opengl/specs/GL_ARB_texture_compression_bptc.txt)

# 'Fast Block Compression' schemes
BC1 & BC3 algorithm from "Real-Time DXT Compression" by JMP van Waveren
[link](http://www.nvidia.com/object/real-time-ycocg-dxt-compression.html) [link](http://software.intel.com/en-us/articles/fast-cpu-dxt-compression)

BC5 algorithm from "Real-Time Normal Map DXT Compression" by JMP van Waveren & Ignacio Castaño [link](http://www.nvidia.com/object/real-time-normal-map-dxt-compression.html)

# IHV compressors

## AMD

[AMD Compress](http://developer.amd.com/tools-and-sdks/graphics-development/amdcompress/)

## Intel ISPC compressors
[BC6H](https://software.intel.com/en-us/articles/fast-ispc-texture-compressor-update)

[BC7](http://software.intel.com/en-us/articles/fast-ispc-texture-compressor) [link](http://gamma.cs.unc.edu/FasTC/)

## NVIDIA
[NVIDIA Texture Tools](https://developer.nvidia.com/gpu-accelerated-texture-compression)  
[NVIDIA Texture Tools for Adobe Photoshop](https://developer.nvidia.com/nvidia-texture-tools-adobe-photoshop)

_Note that the NVIDIA tools haven't been updated in some time, and are currently missing support for the DX10 header extension, BC6H, and BC7._

# Gamma correct rendering
[Gamma-correct rendering](http://molecularmusings.wordpress.com/2011/11/21/gamma-correct-rendering/)

[Linear-Space Lighting (i.e. Gamma)](http://filmicgames.com/archives/299)

[Gamma correction](http://en.wikipedia.org/wiki/Gamma_correction)

[GPU Gems3](http://http.developer.nvidia.com/GPUGems3/gpugems3_ch24.html)

# Samples
[BC6H/BC7 DirectCompute Encoder Tool](http://go.microsoft.com/fwlink/?LinkId=254494)

# Related KB articles
[KB2670838](http://support.microsoft.com/kb/2670838)

