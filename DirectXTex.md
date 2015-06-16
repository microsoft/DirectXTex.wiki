The DirectXTex library includes a full-featured DDS reader and writer including legacy format conversions, a TGA reader and writer, a WIC-based bitmap reader and writer (BMP, JPEG, PNG, TIFF, and HD Photo), and various texture processing functions. This is intended primarily for tool usage.

_The library assumes that the client code will have already called CoInitialize, CoInitializeEx, or Windows::Foundation::Initialize as needed by the application before calling any DirectXTex routines_

# Headers
The majority of the header files here are intended for internal implementation of the library only (BC.h, DDS.h, DirectXTexP.h, and scoped.h). Only **DirectXTex.h** (and **DirectXTex.inl**) is meant as a 'public' header for the library.

# Namespace
All the functions in the library are in the **DirectX** C++ namespace.

# Functions
## DDS I/O Functions
* **GetMetadataFromDDSMemory** - Extracts the metadata from a DDS file in memory
* **GetMetadataFromDDSFile** - Extracts the metadata from a DDS file on disk
* **LoadFromDDSMemory** - Loads image data from a DDS file in memory
* **LoadFromDDSFile** - Loads image data from a DDS file on disk
* **SaveToDDSMemory** - Creates a DDS file in memory
* **SaveToDDSFile** - Creates a DDS file on disk

## TGA I/O Functions
## WIC I/O Functions
## Texture Functions
## Direct3D 11 Helper Functions
## Utility Functions

# Adding to a VS solution
In your application's solution, right-click on the Solution and use "Add \ Existing Project..." to add the appropriate .vcxproj file to your solution.

* _DirectXTex_Desktop_2015_ is for Windows desktop applications building with VS 2015. 
* _DirectXTex_Desktop_2013_ is for Windows desktop applications building with VS 2013 Express for Desktop, VS 2013 Community, VS 2013 Professional or higher. 
* _DirectXTex_Desktop_2012_ is for Windows desktop applications building with VS 2012 Express for Desktop, VS 2012 Professional or higher 
* _DirectXTex_Desktop_2010_ is for Windows desktop applications building with VS 2010 using the Windows 8.1 SDK 
* _DirectXTex_Windows10_ is for universal Windows apps building with VS 2015 targeting Windows 10 
* _DirectXTex_Windows81_ is for Windows Store apps building with VS 2013 targeting Windows 8.1 
* _DirectXTex_Windows8_ is for Windows Store apps building with VS 2012 targeting Windows 8 
* _DirectXTex_WindowsPhone81_ is for Windows phone 8.1 apps building with VS 2013 Update 2 or later. 
* _DirectXTex_XboxOneXDK_ is for Xbox One exclusive apps building with VS 2012 using the Xbox One XDK 
* _DirectXTex_XboxOneADK_ is for Xbox One hub apps building with VS 2012 using the Xbox One ADK

In your application's project, right-click on the Project and use "References...", then "Add New Reference...", and then check the DirectXTex project name and click OK. For a Windows Store app, Windows phone, or Xbox One solution, you need to set Reference Assembly Output to false since DirectXTex is a static C++ library and not a WinRT component.

In your application's project settings, on the "C++ / General" page set Configuration to "All Configurations", set Platform to "All Platforms", and then add the relative path to `DirectXTex;`--assuming you have the DirectXTex folder in the same directory as your sln file, it should be `$(SolutionDir$)\DirectXTex;`--to the Additional Include Directories properties. Click Apply.

When using VS 2010 with the [Windows 8.1 SDK](http://go.microsoft.com/fwlink/?LinkID=323507), you'll need to apply the [correct .props files](http://blogs.msdn.com/b/vcblog/archive/2012/11/23/using-the-windows-8-sdk-with-visual-studio-2010-configuring-multiple-projects.aspx) to your projects as well as use the correct DirectXTex project.

See the [Visual C++ Team Blog](http://blogs.msdn.com/b/vcblog/archive/2010/05/03/flexible-project-to-project-references.aspx)

**Note:** DirectXTex is not supported on Windows Phone 8.0, because WIC is not available on that platform. The .DDS files it generates are suitable for use on Windows Phone 8.x assuming the pixel format is supported by the device (currently Feature Level 9.3).