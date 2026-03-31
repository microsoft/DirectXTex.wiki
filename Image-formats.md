The DirectXTex library primarily uses [Windows Imaging Component](https://docs.microsoft.com/windows/win32/wic/-wic-about-windows-imaging-codec) (aka WIC) to perform image I/O, but includes a custom codec for ``DDS``, ``HDR``, and ``TGA`` files as well as optional support for ``EXR``. A complete, detailed description of image file formats is well beyond the scope of this wiki. This page does provide a quick overview of the common formats the library is designed to read/write.

# BMP (Windows Bitmap Format)
The ``BMP`` file format is a long-lived Windows-specific format for images which is supported by a built-in WIC codec. See [Wikipedia](https://wikipedia.org/wiki/BMP_file_format) for more details.

> There is an unofficial extension of BMP for DXTn compressed data that was created primarily for use by the Microsoft flight simulator team. This format is not widely useful enough to support in the DirectXTex library, but [[texconv]] supports reading them.

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXTex/wiki/bmpdump.cpp) for dumping out the content of a BMP header in a human-readable form.

# DDS (DirectDraw Surface)
The ``DDS`` file format is not so much an image format as a "Direct3D resource" container for textures. It can contain data in all DXGI formats, 1D textures, 2D textures, 1D & 2D texture arrays, cubemaps, cubemap arrays, and volume maps. For more details, see [The DDS File Format Lives](https://walbourn.github.io/the-dds-file-format-lives/) and [DDS Programmer's Guide](https://docs.microsoft.com/windows/win32/direct3ddds/dx-graphics-dds-pguide).

> Windows 8.x and Windows 10 include a built-in WIC codec which supports ``DDS`` files in DXTn (aka BC1-BC3) format. No other formats are supported.

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXTex/wiki/ddsdump.cpp) for dumping out the content of a DDS header in a human-readable form. It requires the [dds.h](https://raw.githubusercontent.com/Microsoft/DirectXTex/main/DirectXTex/DDS.h) header in the DirectXTex library to build.

# EXR (OpenEXR)
The ``EXR`` file format is a high dynamic-range (HDR) image file format developed by Industrial Light & Magic for use in computer imaging applications. This format is implemented by the [OpenEXR](https://openexr.com/) library.

> Use of ``EXR`` requires the OpenEXR library and additional code. See [[Adding OpenEXR]] for more details.

Kainz, Bogart, and Hess. "Chapter 26. The OpenEXR Image File Format", _GPU Gems_, Addison-Wesley, 2004 [link](https://developer.nvidia.com/sites/all/modules/custom/gpugems/books/GPUGems/gpugems_ch26.html)

# GIF (Graphics Interchange Format)
The ``GIF`` file format is a Web meme standard that can contain multiple 'frames' of animation, but is otherwise limited to 256 colors. It is supported by a built-in WIC codec. See [Wikipedia](https://wikipedia.org/wiki/GIF) for more details and history.

# HD Photo (Windows Media Photo)
The ``WDP`` file format (aka JPEG-XR) is a High-Dynamic Range (HDR) image file format. It is supported by a built-in WIC codec. See the [HD Photo Specification](https://go.microsoft.com/fwlink/p/?linkid=74506) and [Wikipedia](https://wikipedia.org/wiki/JPEG_XR) for more details.

> Note that the Xbox One XDK version of WIC does not include the HD Photo codec.

# HDR (Radiance RGBE)
The ``HDR`` file format is a High-Dynamic Range (HDR) image file format, and is commonly used as a source for textures. See [Wikipedia](https://wikipedia.org/wiki/RGBE_image_format) for more details.

Greg Ward, "Real Pixels", *Graphics Gems II*, James Arvo (editor), Academic Press, 1991, ISBN: 0120644819, p. 80-83 ([code](https://www.realtimerendering.com/resources/GraphicsGems/gemsii/RealPixels/))

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXTex/wiki/hdrdump.cpp) for dumping out the content of a HDR header.

# JPEG (Joint Photographic Experts Group)
The ``JPG`` or ``JPEG`` file format is a lossy compressed image file format commonly used for photos. See [Independent JPEG Group](https://ijg.org/) and [Wikipedia](https://wikipedia.org/wiki/JPEG) for more details.

> For support for this file format on *Windows Subsystem for Linux*, see [[Using-JPEG-PNG-OSS]].

# PNG (Portable Network Graphics)
The ``PNG`` file format is a commonly used lossless compressed image file format, which has largely taken over for ``GIF`` in use for general web graphics. See [libpng](https://libpng.org/pub/png/libpng.html) and [Wikipedia](https://wikipedia.org/wiki/Portable_Network_Graphics) for more details and history.

> For support for this file format on *Windows Subsystem for Linux*, see [[Using-JPEG-PNG-OSS]].

# PPM/PFM (Portable PixMap/Portable Float Map)
The ``PPM`` file is an 80s era extremely simple file format that supports RGB values in ASCII or binary format. ``PFM`` is an extension of this format for floating-point RGB values. This format does not support compression or alpha channels, and it's primary utility is for loading some academic-provided image data.

These formats are not generally useful enough to be put into the DirectXTex library, but [[texconv]] supports them for interop with these academic repositories.

> Legacy D3DX9 supports reading PPM, reading PFM, and writing PFM files. The PBM/PGM (BitMap / GreyMap) formats were not supported by legacy D3DX9.

See [PPM / PGM / PBM image files](https://paulbourke.net/dataformats/ppm/) and [Unofficial PBM format for HDR images, PFM (Portable Float Map)](https://paulbourke.net/dataformats/pbmhdr/)

> The original proposal for PFM states there are no ``# comment lines`` like in ``ppm``. That said some tools like to add comments unless you explicitly tell them to not add them. D3DX9 fails to load a ``pfm`` with header comments.

# TIFF (Tagged Image File Format)
The ``TIF`` or ``TIFF`` file format is kind of meta-container that is often used for image files used in various compressed formats, as well as other application. The image uses of this file format are supported by a built-in WIC codec. See [Wikipedia](https://wikipedia.org/wiki/Tagged_Image_File_Format) for more details.

# TGA (Truevision Graphics Adapter)
The ``TGA`` file format is one of the earliest and simplest file formats for 24-bits-per-pixel images, and is commonly used as a source file for textures. See [Wikipedia](https://wikipedia.org/wiki/Truevision_TGA), [this text file](https://www.gamers.org/dEngine/quake3/TGA.txt), and the [Version 2.0 specification](https://www.dca.fee.unicamp.br/~martino/disciplinas/ea978/tgaffs.pdf) for more details.

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXTex/wiki/tgadump.cpp) for dumping out the content of a TGA header in a human-readable form.
