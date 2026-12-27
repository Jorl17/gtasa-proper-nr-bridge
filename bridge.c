/* nvngx.dll_dlssnr.dll for SA Proper Shaders.
 *
 * ProperUpscaler64.exe drives NVIDIA DLSS 5 Neural Rendering (nvngx_dlssnr.dll) through the six ProperNr*
 * functions below and sets every DLSSNR.* parameter itself. Each function passes its call on to the
 * matching NVSDK_NGX_D3D12_* export of nvngx_dlssnr.dll.
 *
 * nvngx_dlssnr.dll accepts calls only from a module whose path contains "nvngx.dll", which is the reason
 * for this file's name. For the same reason no call below may be a tail call: the compiler would turn it
 * into a jump, and nvngx_dlssnr.dll would see the caller of this module instead of this module. We keep
 * every result in a volatile local and build with -fno-optimize-sibling-calls. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wchar.h>

typedef int (*InitExt)(unsigned long long, const wchar_t *, void *, int, const void *);
typedef int (*CreateFeature)(void *, int, void *, void **);
typedef int (*EvaluateFeature)(void *, void *, void *, void *);
typedef int (*ReleaseFeature)(void *);
typedef int (*Shutdown1)(void *);

static HMODULE g_nr;
static InitExt g_init;
static CreateFeature g_create;
static EvaluateFeature g_evaluate;
static ReleaseFeature g_release;
static Shutdown1 g_shutdown;

enum { NGX_FAIL_NOT_LOADED = (int)0xBAD00002 };

/* Load nvngx_dlssnr.dll. ProperUpscaler64.exe passes its path. When the path is not that file, we load
 * nvngx_dlssnr.dll from the folder of this DLL. Returns nonzero on success. */
__declspec(dllexport) int ProperNrLoad(const wchar_t *path) {
    if (g_nr) return 1;
    size_t n = path ? wcslen(path) : 0;
    const wchar_t *want = L"nvngx_dlssnr.dll";
    if (n >= 16 && _wcsicmp(path + n - 16, want) == 0) {
        g_nr = LoadLibraryExW(path, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
    } else {
        wchar_t own[MAX_PATH];
        HMODULE self = NULL;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)(void *)&ProperNrLoad, &self);
        DWORD len = GetModuleFileNameW(self, own, MAX_PATH);
        while (len > 0 && own[len - 1] != L'\\') len--;
        if (len == 0 || len + 16 >= MAX_PATH) return 0;
        wcscpy(own + len, want);
        g_nr = LoadLibraryExW(own, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
    }
    if (!g_nr) return 0;
    g_init = (InitExt)(void *)GetProcAddress(g_nr, "NVSDK_NGX_D3D12_Init_Ext");
    g_create = (CreateFeature)(void *)GetProcAddress(g_nr, "NVSDK_NGX_D3D12_CreateFeature");
    g_evaluate = (EvaluateFeature)(void *)GetProcAddress(g_nr, "NVSDK_NGX_D3D12_EvaluateFeature");
    g_release = (ReleaseFeature)(void *)GetProcAddress(g_nr, "NVSDK_NGX_D3D12_ReleaseFeature");
    g_shutdown = (Shutdown1)(void *)GetProcAddress(g_nr, "NVSDK_NGX_D3D12_Shutdown1");
    if (g_init && g_create && g_evaluate && g_release) return 1;
    FreeLibrary(g_nr);
    g_nr = NULL;
    SetLastError(ERROR_PROC_NOT_FOUND);
    return 0;
}

__declspec(dllexport) int ProperNrInit(unsigned long long appId, const wchar_t *dataPath, void *device, int sdkVersion,
                                       const void *info) {
    if (!g_init) return NGX_FAIL_NOT_LOADED;
    volatile int r = g_init(appId, dataPath, device, sdkVersion, info);
    return r;
}

__declspec(dllexport) int ProperNrCreate(void *commandList, int feature, void *params, void **handle) {
    if (!g_create) return NGX_FAIL_NOT_LOADED;
    volatile int r = g_create(commandList, feature, params, handle);
    return r;
}

__declspec(dllexport) int ProperNrEvaluate(void *commandList, void *handle, void *params) {
    if (!g_evaluate) return NGX_FAIL_NOT_LOADED;
    volatile int r = g_evaluate(commandList, handle, params, NULL);
    return r;
}

__declspec(dllexport) int ProperNrRelease(void *handle) {
    if (!g_release) return NGX_FAIL_NOT_LOADED;
    volatile int r = g_release(handle);
    return r;
}

__declspec(dllexport) int ProperNrShutdown(void *device) {
    if (!g_shutdown) return NGX_FAIL_NOT_LOADED;
    volatile int r = g_shutdown(device);
    return r;
}
