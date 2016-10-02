The [OpenEXR](http://www.openexr.com/) library can be obtained from [GitHub](https://github.com/openexr/openexr). Building the library requires [CMake](https://cmake.org/download/) and [ZLib](http://www.zlib.net).

> To build the library with Visual C++ 2015 for x64, the [zlib.cmd](https://raw.githubusercontent.com/vfxpro99/usd-build-club/master/prerequisites-vc140-x64/zlib.cmd) script followed by the [openexr.cmd](
https://raw.githubusercontent.com/vfxpro99/usd-build-club/master/prerequisites-vc140-x64/openexr.cmd) script can be used. Be sure to have installed the _Git for Windows_ tools (optional feature of Visual Studio) before running as well.

# Building the OpenEXR auxiliary library

The DirectXTex auxiliary module for loading ``EXR`` files is in the [DirectXTexEXR.h](https://raw.githubusercontent.com/wiki/Microsoft/DirectXTex/DirectXTexEXR.h) and [DirectXTexEXR.cpp](https://raw.githubusercontent.com/wiki/Microsoft/DirectXTex/DirectXTexEXR.cpp) source files. Save these files to your project directory and add them to the project.

> Note if you want to add OpenEXR support directly to your local build of the DirectXTex library, you should edit ``DirectXTexEXR.cpp`` and add ``#include "DirectXTexP.h`` to the top of the file. This is required for proper Precompiled Header behavior. You should also comment out the first anonymous namespace as it defines helpers already defined in the ``DirectXTexP.h`` header such as ``safe_handle``, ``ScopedHandle``, ``auto_delete_file``, etc.

For the ``DirectXTexEXR.cpp`` file, update the project property _Additional Include Directories_ to include the OpenEXR library headers.

> If using the recommended scripts above, add ``.\openexr\local\include\OpenEXR``

For the executables that build with this support, you need to update the project property _Additional Library Directories_ to include the OpenEXR libraries.

> If using the recommended scripts above, add ``.\openexr\local\lib``

# Samples

Sample images can be obtained from [GitHub](https://github.com/openexr/openexr-images).

# Further reading

Kainz, Bogart, and Hess. "Chapter 26. The OpenEXR Image File Format", _GPU Gems_, Addison-Wesley, 2004 [link](http://http.developer.nvidia.com/GPUGems/gpugems_ch26.html)