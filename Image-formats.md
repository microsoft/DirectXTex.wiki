The DirectXTex library primarily uses [Windows Imaging Component](https://msdn.microsoft.com/en-us/library/windows/desktop/ee719654.aspx) (aka WIC) to perform image I/O, but includes a custom codec for ``DDS`` and ``TGA`` files. A complete, detailed description of image file formats is well beyond the scope of this wiki. This page does provide a quick overview of the comment formats the library deals with.

# BMP
The ``BMP`` file format is a long-lived Windows-specific format for images which is supported by a built-in WIC codec. See [Wikipedia](https://en.wikipedia.org/wiki/BMP_file_format) for more details.

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXTex/wiki/bmpdump.cpp) for dumping out the content of a BMP header in a human-readable form.

# DDS
The ``DDS`` file format is not so much an image format as a "Direct3D resource" container for textures. It can contain data in all DXGI formats, 1D textures, 2D textures, 1D & 2D texture arrays, cubemaps, cubemap arrays, and volume maps. For more details, see [The DDS File Format Lives](http://blogs.msdn.com/b/chuckw/archive/2010/02/05/the-dds-file-format-lives.aspx) and [DDS Programmer's Guide](http://msdn.microsoft.com/en-us/library/bb943991.aspx)

To aid in debugging, here is a [simple console program](https://github.com/Microsoft/DirectXTex/wiki/ddsdump.cpp) for dumping out the content of a DDS header in a human-readable form. It requires the ``dds.h`` header in the DirectXTex library to build.

# GIF
The ``GIF`` file format is a Web meme standard that can contain multiple 'frames' of animation, but is otherwise limited to 256 colors. It is supported by a built-in WIC codec. For more, see [Wikipedia](https://en.wikipedia.org/wiki/GIF) for more.

# HD Photo

# JPG

# PNG

# TIFF

# TGA