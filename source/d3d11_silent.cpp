#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>

namespace {

INIT_ONCE g_runtime_once = INIT_ONCE_STATIC_INIT;
HMODULE g_real_d3d11 = nullptr;
DWORD g_runtime_error = ERROR_MOD_NOT_FOUND;

using PFN_D3D11CreateDevice = HRESULT(WINAPI*)(
    IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL*, UINT,
    UINT, ID3D11Device**, D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);

using PFN_D3D11CreateDeviceAndSwapChain = HRESULT(WINAPI*)(
    IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL*, UINT,
    UINT, const DXGI_SWAP_CHAIN_DESC*, IDXGISwapChain**, ID3D11Device**,
    D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);

BOOL CALLBACK InitRuntime(PINIT_ONCE, PVOID, PVOID*) {
    wchar_t path[MAX_PATH];
    const UINT length = GetSystemDirectoryW(path, static_cast<UINT>(_countof(path)));
    constexpr wchar_t suffix[] = L"\\d3d11.dll";
    if (!length) {
        g_runtime_error = GetLastError();
        return TRUE;
    }
    if (length + _countof(suffix) > _countof(path)) {
        g_runtime_error = ERROR_INSUFFICIENT_BUFFER;
        return TRUE;
    }
    for (UINT index = 0; index < _countof(suffix); ++index) {
        path[length + index] = suffix[index];
    }
    g_real_d3d11 = LoadLibraryW(path);
    g_runtime_error = g_real_d3d11 ? ERROR_SUCCESS : GetLastError();
    return TRUE;
}

HMODULE RealD3D11() {
    InitOnceExecuteOnce(&g_runtime_once, InitRuntime, nullptr, nullptr);
    return g_real_d3d11;
}

HRESULT RuntimeFailure() {
    const DWORD error = g_runtime_error ? g_runtime_error : ERROR_MOD_NOT_FOUND;
    return HRESULT_FROM_WIN32(error);
}

constexpr UINT CompatibilityFlags(UINT original_flags) {
    return original_flags |
        D3D11_CREATE_DEVICE_PREVENT_INTERNAL_THREADING_OPTIMIZATIONS;
}

}  // namespace

extern "C" HRESULT WINAPI ProxyD3D11CreateDevice(
    IDXGIAdapter* adapter, D3D_DRIVER_TYPE driver_type, HMODULE software, UINT flags,
    const D3D_FEATURE_LEVEL* feature_levels, UINT feature_level_count, UINT sdk_version,
    ID3D11Device** device, D3D_FEATURE_LEVEL* selected_feature_level,
    ID3D11DeviceContext** immediate_context) {
    const HMODULE runtime = RealD3D11();
    if (!runtime) {
        return RuntimeFailure();
    }
    const auto create = reinterpret_cast<PFN_D3D11CreateDevice>(
        GetProcAddress(runtime, "D3D11CreateDevice"));
    if (!create) {
        return E_NOINTERFACE;
    }
    return create(
        adapter, driver_type, software, CompatibilityFlags(flags), feature_levels,
        feature_level_count, sdk_version, device, selected_feature_level,
        immediate_context);
}

extern "C" HRESULT WINAPI ProxyD3D11CreateDeviceAndSwapChain(
    IDXGIAdapter* adapter, D3D_DRIVER_TYPE driver_type, HMODULE software, UINT flags,
    const D3D_FEATURE_LEVEL* feature_levels, UINT feature_level_count, UINT sdk_version,
    const DXGI_SWAP_CHAIN_DESC* swap_chain_desc, IDXGISwapChain** swap_chain,
    ID3D11Device** device, D3D_FEATURE_LEVEL* selected_feature_level,
    ID3D11DeviceContext** immediate_context) {
    const HMODULE runtime = RealD3D11();
    if (!runtime) {
        return RuntimeFailure();
    }
    const auto create = reinterpret_cast<PFN_D3D11CreateDeviceAndSwapChain>(
        GetProcAddress(runtime, "D3D11CreateDeviceAndSwapChain"));
    if (!create) {
        return E_NOINTERFACE;
    }
    return create(
        adapter, driver_type, software, CompatibilityFlags(flags), feature_levels,
        feature_level_count, sdk_version, swap_chain_desc, swap_chain, device,
        selected_feature_level, immediate_context);
}

extern "C" BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
    }
    return TRUE;
}
