# Proper NR Bridge

A small DLL that [SA Proper Shaders](https://www.patreon.com/djjr) needs before you can use [NVIDIA DLSS](https://www.nvidia.com/en-us/geforce/technologies/dlss/) 5 Neural Rendering with it. The downloads of [Proper Shaders](https://www.patreon.com/djjr) do not contain this DLL.

This is one part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). If you have the Steam or the Rockstar version, downgrade it to 1.0 US first.
- [SA Proper Shaders](https://www.patreon.com/djjr) 12-26 by Junior_Djjr and Jéssica Natália.
- `nvngx_dlssnr.dll` from NVIDIA, which is not in this repository.
- [llvm-mingw](https://github.com/mstorsjo/llvm-mingw), to build the DLL. There is no finished file to download yet.

## Install

1. Install everything under "What you need", and put `nvngx_dlssnr.dll` into `modloader/Proper Shaders/library/DLSS5`.
2. Download this repository and build the DLL, see [Build and tests](#build-and-tests). You get the file `nvngx.dll_dlssnr.dll`. Do not rename it, because the DLL by NVIDIA works only when `nvngx.dll` is in the path of the caller.
3. Close the game and copy the file into `modloader/Proper Shaders/library/DLSS5` as well.
4. Start the game.

To remove it, delete `nvngx.dll_dlssnr.dll` again.

I normally install my whole game with [App Recipes](https://github.com/Jorl17/app-recipes), my personal installer. You do not need it here.

## How it works

`ProperUpscaler64.exe`, a part of [Proper Shaders](https://www.patreon.com/djjr), looks for a DLL with six functions: `ProperNrLoad`, `ProperNrInit`, `ProperNrCreate`, `ProperNrEvaluate`, `ProperNrRelease` and `ProperNrShutdown`. We read in version 12-26 how it calls them, and wrote this DLL. `ProperNrLoad` loads `nvngx_dlssnr.dll`. For each of the others, we call the matching `NVSDK_NGX_D3D12_` function there. All settings of Neural Rendering come from [Proper Shaders](https://www.patreon.com/djjr).

No call to the DLL by NVIDIA may be the last instruction of a function, because the compiler would turn it into a jump, and then the caller would no longer be this DLL. For this reason we store each result first and build with `-fno-optimize-sibling-calls`.

## Build and tests

Put the `bin` folder of [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) in `PATH` and run this in a shell such as [Git Bash](https://git-scm.com/downloads). It builds a 64-bit DLL:

    sh build.sh

There is no test for this DLL.

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods belong to their authors. This project has no connection to them.
