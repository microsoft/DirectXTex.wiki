DirectXTex sample is a command-line texture utility analyzing the content of images.

> This tool is primarily used for debugging and development purposes.

# Syntax
``Texdiag.exe`` uses the following command syntax:

    texdiag <command>
    [-r] [-if filter]
    [-nologo]
    <file-name(s)>

The file-name parameter indicates the file(s) to diagnose using ``dds``, ``tga``, ``hdr``, or a WIC-supported format (``bmp``, ``jpg``, ``png``, ``jxr``, etc.).

# Commands

**info**: Outputs image metadata information such as width, height, format, etc.

**analyze**: Analyzes the image and generates statistics.

**compare**: Compares two images and returns the mean-square-error and peak-signal-to-noise ratio between them. _Images must be the same size in width & height_.

**dumpbc**: Prints out the content of a BC compressed image in a human readable form. Can output all blocks or just a block for a given target pixel.

# Optional Switches Description 
**-r**: Input file names can contain wildcard characters (``?`` or ``*``). If this switch is used, subdirectories are also searched.

**-if _filter_**: Image filter used for resizing the images. Use one of the following: ``POINT``, ``LINEAR``, ``CUBIC``, ``FANT``, ``BOX``, ``TRIANGLE``, ``POINT_DITHER``, ``LINEAR_DITHER``, ``CUBIC_DITHER``, ``FANT_DITHER``, ``BOX_DITHER``, ``TRIANGLE_DITHER``, ``POINT_DITHER_DIFFUSION``, ``LINEAR_DITHER_DIFFUSION``, ``CUBIC_DITHER_DIFFUSION``, ``FANT_DITHER_DIFFUSION``, ``BOX_DITHER_DIFFUSION``, or ``TRIANGLE_DITHER_DIFFUSION``. Filters with ``DITHER`` in their name indicate that the 4x4 ordered dither algorithm, while ``DITHER_DIFFUSION`` is error diffusion dithering. 

**-nologo**: Suppress copyright message. 
