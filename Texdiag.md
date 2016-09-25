DirectXTex sample is a command-line utility analyzing the content of images.

> This tool is primarily used for debugging and development purposes.

# Syntax
``Texdiag.exe`` uses the following command syntax:

    texdiag <command> [-r]
    [-if filter] [-tu | -tf] [-dword] [-badtails] [-xlum]
    [-targetx <num>] [-targety <num>] [-nologo]
    <file-name(s)>

The file-name parameter indicates the file(s) to diagnose using ``dds``, ``tga``, ``hdr``, or a WIC-supported format (``bmp``, ``jpg``, ``png``, ``jxr``, etc.).

# Commands

**info**: Outputs image metadata information such as width, height, format, etc.

**analyze**: Analyzes the image and generates statistics.

**compare**: Compares two images and returns the mean-square-error and peak-signal-to-noise ratio between them. _Images must be the same size in width & height_.

**dumpbc**: Prints out the content of a BC compressed image in a human readable form. Can output all blocks or just a block for a given target pixel.

# Optional Switches Description 
**-r**: Input file names can contain wildcard characters (``?`` or ``*``). If this switch is used, subdirectories are also searched.

**-if _filter_**: Image filter used for loading WIC-based images required for some formats. Use one of the following: ``POINT``, ``LINEAR``, ``CUBIC``, ``FANT``, ``BOX``, ``TRIANGLE``, ``POINT_DITHER``, ``LINEAR_DITHER``, ``CUBIC_DITHER``, ``FANT_DITHER``, ``BOX_DITHER``, ``TRIANGLE_DITHER``, ``POINT_DITHER_DIFFUSION``, ``LINEAR_DITHER_DIFFUSION``, ``CUBIC_DITHER_DIFFUSION``, ``FANT_DITHER_DIFFUSION``, ``BOX_DITHER_DIFFUSION``, or ``TRIANGLE_DITHER_DIFFUSION``. Filters with ``DITHER`` in their name indicate that the 4x4 ordered dither algorithm, while ``DITHER_DIFFUSION`` is error diffusion dithering. 

**-tu**: DDS files with TYPELESS formats are treated as UNORM    
**-tf**: DDS files with TYPELESS formats are treated as FLOAT 

> Generally typeless formats will fail most operations, so these options let you override the type.

**-dword**: For DDS files that use a DWORD alignment instead of BYTE alignment (used for some legacy files typically 24bpp).

**-badtails**: For older DDS files that incorrectly encode the DXTn block compression mipchain surface blocks smaller than 4x4. This switch causes the loader to tolerate the slightly too short file length and to copy the 4x4 blocks to the smaller ones. The result is not identical to re-computing computing the mipchain fully, but does provide non-corrupted data.

**-xlum**: DDS files with L8, A8L8, or L16 formats are expanded to 8:8:8:8 or 16:16:16:16. Without this flag, they are converted to 1-channel (red) or 2-channel (red/green) formats.

**-targetx** _num_, **-targety** _num_: Provides a target pixel location for the ``dumpbc`` command. For ``DDS`` files with mipmap chains it will match the block that maps to the pixel location in subsequently lower mip-levels. By default ``dumpbc`` dumps out all blocks.

**-nologo**: Suppress copyright message. 

# Examples

The basic use for this tool is just printing out the metadata for the image:

    texdiag info reftexture.dds

Results in the following output:

    reftexture.dds
            width = 256
           height = 256
            depth = 1
        mipLevels = 9
        arraySize = 1
           format = B8G8R8A8_UNORM
        dimension = 2D
       alpha mode = Unknown

The analyzer computes statistics for the image:

    texdiag info tex_dxt1.DDS

Results in the following output:

    tex_dxt1.DDS
    Results by item (  1) and mip (  8)

    Result item   0, mip   0:
	     Minimum - (0.000000 0.000000 0.000000 1.000000)
	     Average - (0.046211 0.051364 0.043492 1.000000)
	     Maximum - (0.870968 0.825397 0.806452 1.000000)
	    Variance - (438.820526 402.858032 295.667084 0.000000)
	     Std Dev - (20.948044 20.071323 17.194973 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 1024
	         4 color blocks - 132
	         3 color blocks - 892

    Result item   0, mip   1:
	     Minimum - (0.000000 0.000000 0.000000 1.000000)
	     Average - (0.046072 0.051374 0.043398 1.000000)
	     Maximum - (0.838710 0.746032 0.677419 1.000000)
	    Variance - (108.159210 98.821289 71.980316 0.000000)
	     Std Dev - (10.399962 9.940889 8.484121 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 256
	         4 color blocks - 45
	         3 color blocks - 211

    Result item   0, mip   2:
	     Minimum - (0.000000 0.000000 0.000000 1.000000)
	     Average - (0.046266 0.051228 0.043741 1.000000)
	     Maximum - (0.806452 0.698413 0.612903 1.000000)
	    Variance - (26.114519 23.424675 17.333866 0.000000)
	     Std Dev - (5.110237 4.839904 4.163396 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 64
	         4 color blocks - 14
	         3 color blocks - 50

    Result item   0, mip   3:
	     Minimum - (0.000000 0.000000 0.000000 1.000000)
	     Average - (0.045741 0.050141 0.042297 1.000000)
	     Maximum - (0.677419 0.650794 0.645161 1.000000)
	    Variance - (6.148984 5.431025 3.997676 0.000000)
	     Std Dev - (2.479715 2.330456 1.999419 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 16
	         4 color blocks - 8
	         3 color blocks - 8

    Result item   0, mip   4:
	     Minimum - (0.000000 0.000000 0.000000 1.000000)
	     Average - (0.044355 0.052497 0.041667 1.000000)
	     Maximum - (0.666667 0.544974 0.451613 1.000000)
	    Variance - (1.234477 0.926867 0.652908 0.000000)
	     Std Dev - (1.111070 0.962739 0.808027 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 4
	         4 color blocks - 4
	         3 color blocks - 0

    Result item   0, mip   5:
	     Minimum - (0.000000 0.015873 0.032258 1.000000)
	     Average - (0.044355 0.051587 0.056452 1.000000)
	     Maximum - (0.354839 0.301587 0.225806 1.000000)
	    Variance - (0.164383 0.106576 0.048907 0.000000)
	     Std Dev - (0.405442 0.326460 0.221150 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 1
	         4 color blocks - 1
	         3 color blocks - 0

    Result item   0, mip   6:
	     Minimum - (0.000000 0.031746 0.032258 1.000000)
	     Average - (0.048387 0.055556 0.048387 1.000000)
	     Maximum - (0.096774 0.079365 0.064516 1.000000)
	    Variance - (0.009365 0.002268 0.001041 0.000000)
	     Std Dev - (0.096774 0.047619 0.032258 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 1
	         4 color blocks - 0
	         3 color blocks - 1

    Result item   0, mip   7:
	     Minimum - (0.048387 0.055556 0.048387 1.000000)
	     Average - (0.048387 0.055556 0.048387 1.000000)
	     Maximum - (0.048387 0.055556 0.048387 1.000000)
	    Variance - (0.000000 0.000000 0.000000 0.000000)
	     Std Dev - (0.000000 0.000000 0.000000 0.000000)
	            Compression - BC1_UNORM
	           Total blocks - 1
	         4 color blocks - 0
	         3 color blocks - 1

For block-compressed (BC) DDS files

    texdiag.exe dumpbc -targetx 8 -targety 12 tex_dxt1.DDS

Results in the following output:

    tex_dxt1.DDS
    Compression: BC1_UNORM
    Results by item (  1) and mip (  8)

    [  0,   0]:
       Block 2 (pixel: 8 x 12)
            Transparent - E0: (R: 0.000, G: 0.000, B: 0.000)
                          E1: (R: 0.000, G: 0.000, B: 0.032)
                       Index: 0 0 0 0 | 0 0 0 0 | 0 0 0 0 | 0 0 0 0

    [  0,   1]:
       Block 1 (pixel: 4 x 4)
            Transparent - E0: (R: 0.000, G: 0.000, B: 0.000)
                          E1: (R: 0.000, G: 0.000, B: 0.032)
                       Index: 0 0 0 0 | 0 0 0 0 | 0 0 0 0 | 0 0 0 0

    [  0,   2]:
       Block 0 (pixel: 0 x 0)
            Transparent - E0: (R: 0.000, G: 0.000, B: 0.000)
                          E1: (R: 0.000, G: 0.000, B: 0.032)
                       Index: 0 0 0 0 | 0 0 0 0 | 0 0 0 0 | 0 0 0 0

    [  0,   3]:
       Block 0 (pixel: 0 x 0)
            Transparent - E0: (R: 0.000, G: 0.000, B: 0.000)
                          E1: (R: 0.000, G: 0.000, B: 0.032)
                       Index: 0 0 0 0 | 0 0 0 0 | 0 0 0 0 | 0 0 0 0

    [  0,   4]:
       Block 0 (pixel: 0 x 0)
                 Opaque - E0: (R: 0.000, G: 0.206, B: 0.194)
                          E1: (R: 0.000, G: 0.000, B: 0.000)
                       Index: 1 1 1 1 | 1 1 1 0 | 1 1 1 2 | 1 1 1 1

    [  0,   5]:
       Block 0 (pixel: 0 x 0)
                 Opaque - E0: (R: 0.355, G: 0.302, B: 0.226)
                          E1: (R: 0.000, G: 0.016, B: 0.032)
                       Index: 1 1 1 1 | 1 1 1 1 | 1 0 2 1 | 1 1 3 1

    [  0,   6]:
       Block 0 (pixel: 0 x 0)
            Transparent - E0: (R: 0.000, G: 0.032, B: 0.032)
                          E1: (R: 0.097, G: 0.079, B: 0.065)
                       Index: 0 0 3 3 | 1 1 3 3 | 3 3 3 3 | 3 3 3 3

    [  0,   7]:
       Block 0 (pixel: 0 x 0)
            Transparent - E0: (R: 0.032, G: 0.048, B: 0.032)
                          E1: (R: 0.065, G: 0.063, B: 0.065)
                       Index: 2 3 3 3 | 3 3 3 3 | 3 3 3 3 | 3 3 3 3

