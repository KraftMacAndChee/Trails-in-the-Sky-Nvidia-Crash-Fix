TRAILS IN THE SKY 2ND CHAPTER DEMO
D3D11 COMPILER COMPATIBILITY MOD
Version 0.2.0-demo-silent

PURPOSE
=======

This mod applies a narrowly scoped D3D11 device-creation compatibility option
that prevented recurring crashes in NVIDIA's nvgpucomp64.dll during testing.


WHAT THE MOD DOES
=================

The supplied d3d11.dll forwards the game's D3D11 calls to the Windows
System32 d3d11.dll. It only changes the flags passed to D3D11 device creation by
adding:

    D3D11_CREATE_DEVICE_PREVENT_INTERNAL_THREADING_OPTIMIZATIONS (0x8)


INSTALLATION
============

1. Close the game.
2. Open the game directory containing sora_2nd.exe. The default Steam path is:

   D:\SteamLibrary\steamapps\common\Trails in the Sky 2nd Chapter Demo

   Your Steam library may be elsewhere.

3. Check whether that directory already contains d3d11.dll. If it does and it
   is from another mod (for example, ReShade), do not overwrite it blindly;
   two independent d3d11 proxy mods cannot normally occupy the same filename.

4. Copy only this file beside sora_2nd.exe:

   mod\d3d11.dll

That is the entire installation. Installing the DLL
enables the compatibility option; removing it disables the mod.


UNINSTALLATION
==============

Close the game and delete only the game-local d3d11.dll that came from this
package. Do not delete C:\Windows\System32\d3d11.dll.


This is an unofficial compatibility mod. Source and reproducible build files
are included in the source directory.
