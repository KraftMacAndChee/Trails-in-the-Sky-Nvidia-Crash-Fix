#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d11.h>
#include <stdio.h>

using PFN_D3D11CreateDevice = HRESULT(WINAPI*)(
    IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL*, UINT,
    UINT, ID3D11Device**, D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);

int wmain(int argc, wchar_t** argv) {
    if (argc != 2) {
        fwprintf(stderr, L"usage: smoke_test.exe <absolute-path-to-d3d11.dll>\n");
        return 2;
    }
    const HMODULE proxy = LoadLibraryW(argv[1]);
    if (!proxy) {
        fwprintf(stderr, L"LoadLibraryW failed: %lu\n", GetLastError());
        return 3;
    }
    const auto create = reinterpret_cast<PFN_D3D11CreateDevice>(
        GetProcAddress(proxy, "D3D11CreateDevice"));
    if (!create) {
        fwprintf(stderr, L"D3D11CreateDevice export missing\n");
        FreeLibrary(proxy);
        return 4;
    }

    ID3D11Device* device = nullptr;
    ID3D11DeviceContext* context = nullptr;
    D3D_FEATURE_LEVEL selected = D3D_FEATURE_LEVEL_9_1;
    const HRESULT result = create(
        nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION,
        &device, &selected, &context);
    if (context) {
        context->Release();
    }
    if (device) {
        device->Release();
    }
    FreeLibrary(proxy);

    if (FAILED(result)) {
        fwprintf(stderr, L"WARP D3D11CreateDevice failed: 0x%08X\n",
                 static_cast<unsigned int>(result));
        return 5;
    }
    wprintf(L"PASS: WARP device creation succeeded (feature level 0x%04X).\n",
            static_cast<unsigned int>(selected));
    return 0;
}
