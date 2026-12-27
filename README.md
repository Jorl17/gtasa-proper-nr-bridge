# Proper NR Bridge

The small DLL that [Proper Shaders](https://www.patreon.com/djjr) needs for NVIDIA DLSS 5 Neural Rendering.

An add-on for GTA San Andreas. It is part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game. That repository lists all the parts.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). Other versions have other addresses, and Steam and Rockstar copies must be downgraded first.
- [SA Proper Shaders](https://www.patreon.com/djjr) 12-26 by Junior_Djjr and Jéssica Natália.
- `nvngx_dlssnr.dll` from NVIDIA, which is not in this repository.

## Install

1. Install everything under "What you need".
2. Build the add-on, see "Build". There are no ready builds here yet.
3. Close the game and put `nvngx.dll_dlssnr.dll` into `modloader/Proper Shaders/library/DLSS5/`, next to `nvngx_dlssnr.dll`.
4. Start the game. To remove the add-on, delete the file again.

I install my own setup with [App Recipes](https://github.com/Jorl17/app-recipes), my personal tool that puts a whole modded game together from a recipe. You do not need it for this add-on.

## Details

SA Proper Shaders (ProperUpscaler64.exe) runs NVIDIA DLSS 5 Neural Rendering through a small DLL named
`nvngx.dll_dlssnr.dll` with six exports: ProperNrLoad, ProperNrInit, ProperNrCreate, ProperNrEvaluate,
ProperNrRelease and ProperNrShutdown. The Proper Shaders downloads do not contain it. We read the calls in
ProperUpscaler64.exe (12-26) and wrote this DLL, which passes each call on to the matching
NVSDK_NGX_D3D12_* export of NVIDIA's `nvngx_dlssnr.dll`.

Build with llvm-mingw:

    clang --target=x86_64-w64-mingw32 -O2 -Wall -Wextra -Werror -fno-optimize-sibling-calls -shared -s -static bridge.c -o nvngx.dll_dlssnr.dll

Put it next to `nvngx_dlssnr.dll` in `modloader\Proper Shaders\library\DLSS5\`.

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods to their authors. This project has no connection to them.
