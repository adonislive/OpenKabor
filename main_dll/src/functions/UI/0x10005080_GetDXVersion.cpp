#include "UI.h"

typedef HRESULT (WINAPI *DirectDrawCreateFunction)(GUID *device, IDirectDraw **ddraw, IUnknown *outer);
typedef HRESULT (WINAPI *DirectDrawCreateExFunction)(GUID *device, void **ddraw, const IID &iid, IUnknown *outer);

extern "C" const CLSID CLSID_DirectMusic;
extern "C" const IID IID_IDirectMusic;

// 0x10005080 -- which DirectX is installed: 0x600 for 6.0, 0x601 for 6.1; 0 for none. It is GetDXVersion from GetDXVer.cpp, a sample of
// Microsoft's DirectX SDK
DWORD __cdecl GetDXVersion()
{
    DirectDrawCreateFunction create = 0;
    DirectDrawCreateExFunction createEx = 0;
    FARPROC createInput = 0;
    HINSTANCE ddrawDll = 0;
    HINSTANCE dinputDll = 0;
    HINSTANCE d3d8Dll = 0;
    IDirectDraw *ddraw = 0;
    IDirectDraw2 *ddraw2 = 0;
    IDirectDrawSurface *surface = 0;
    IDirectDrawSurface3 *surface3 = 0;
    IDirectDrawSurface4 *surface4 = 0;
    int version = 0;
    HRESULT result;

    ddrawDll = LoadLibraryA("DDRAW.DLL");
    if (ddrawDll == 0) {
        version = 0;
        return version;
    }
    create = (DirectDrawCreateFunction)GetProcAddress(ddrawDll, "DirectDrawCreate");
    if (create == 0) {
        version = 0;
        FreeLibrary(ddrawDll);
        OutputDebugStringA("Couldn't LoadLibrary DDraw\r\n");
        return version;
    }
    result = create(0, &ddraw, 0);
    if (FAILED(result)) {
        version = 0;
        FreeLibrary(ddrawDll);
        OutputDebugStringA("Couldn't create DDraw\r\n");
        return version;
    }
    version = 0x100;
    result = ddraw->QueryInterface(IID_IDirectDraw2, (void **)&ddraw2);
    if (FAILED(result)) {
        ddraw->Release();
        FreeLibrary(ddrawDll);
        OutputDebugStringA("Couldn't QI DDraw2\r\n");
        return version;
    }
    ddraw2->Release();
    version = 0x200;
    dinputDll = LoadLibraryA("DINPUT.DLL");
    if (dinputDll == 0) {
        OutputDebugStringA("Couldn't LoadLibrary DInput\r\n");
        ddraw->Release();
        return version;
    }
    createInput = GetProcAddress(dinputDll, "DirectInputCreateA");
    if (createInput == 0) {
        FreeLibrary(dinputDll);
        FreeLibrary(ddrawDll);
        ddraw->Release();
        OutputDebugStringA("Couldn't GetProcAddress DInputCreate\r\n");
        return version;
    }
    version = 0x300;
    FreeLibrary(dinputDll);
    DDSURFACEDESC description;
    ZeroMemory(&description, sizeof(description));
    description.dwSize = sizeof(description);
    description.dwFlags = DDSD_CAPS;
    description.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    result = ddraw->SetCooperativeLevel(0, DDSCL_NORMAL);
    if (FAILED(result)) {
        ddraw->Release();
        FreeLibrary(ddrawDll);
        version = 0;
        OutputDebugStringA("Couldn't Set coop level\r\n");
        return version;
    }
    result = ddraw->CreateSurface(&description, &surface, 0);
    if (FAILED(result)) {
        ddraw->Release();
        FreeLibrary(ddrawDll);
        version = 0;
        OutputDebugStringA("Couldn't CreateSurface\r\n");
        return version;
    }
    if (FAILED(surface->QueryInterface(IID_IDirectDrawSurface3, (void **)&surface3))) {
        ddraw->Release();
        FreeLibrary(ddrawDll);
        return version;
    }
    version = 0x500;
    if (FAILED(surface->QueryInterface(IID_IDirectDrawSurface4, (void **)&surface4))) {
        ddraw->Release();
        FreeLibrary(ddrawDll);
        return version;
    }
    version = 0x600;
    surface->Release();
    ddraw->Release();
    IUnknown *music = 0;
    CoInitialize(0);
    result = CoCreateInstance(CLSID_DirectMusic, 0, CLSCTX_INPROC_SERVER, IID_IDirectMusic, (void **)&music);
    if (FAILED(result)) {
        OutputDebugStringA("Couldn't create CLSID_DirectMusic\r\n");
        FreeLibrary(ddrawDll);
        return version;
    }
    version = 0x601;
    music->Release();
    CoUninitialize();
    IDirectDraw7 *ddraw7;
    createEx = (DirectDrawCreateExFunction)GetProcAddress(ddrawDll, "DirectDrawCreateEx");
    if (createEx == 0) {
        FreeLibrary(ddrawDll);
        return version;
    }
    if (FAILED(createEx(0, (void **)&ddraw7, IID_IDirectDraw7, 0))) {
        FreeLibrary(ddrawDll);
        return version;
    }
    version = 0x700;
    ddraw7->Release();
    d3d8Dll = LoadLibraryA("D3D8.DLL");
    if (d3d8Dll == 0) {
        FreeLibrary(ddrawDll);
        return version;
    }
    version = 0x800;
    FreeLibrary(ddrawDll);
    FreeLibrary(d3d8Dll);
    return version;
}
