# nvngx.dll_dlssnr.dll for SA Proper Shaders

SA Proper Shaders (ProperUpscaler64.exe) runs NVIDIA DLSS 5 Neural Rendering through a small DLL named
`nvngx.dll_dlssnr.dll` with six exports: ProperNrLoad, ProperNrInit, ProperNrCreate, ProperNrEvaluate,
ProperNrRelease and ProperNrShutdown. The Proper Shaders downloads do not contain it. We read the calls in
ProperUpscaler64.exe (12-26) and wrote this DLL, which passes each call on to the matching
NVSDK_NGX_D3D12_* export of NVIDIA's `nvngx_dlssnr.dll`.

Build with llvm-mingw:

    clang --target=x86_64-w64-mingw32 -O2 -Wall -Wextra -Werror -fno-optimize-sibling-calls -shared -s -static bridge.c -o nvngx.dll_dlssnr.dll

Put it next to `nvngx_dlssnr.dll` in `modloader\Proper Shaders\library\DLSS5\`.
