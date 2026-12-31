#include <string.h>  // memset (the real C runtime header)
extern int g_0x006253d8; // mouseInitialized
extern int g_0x00807df8; // MouseWheelSupport (Mac's data symbol _MouseWheelSupport, by use): set here when the mouse has a third axis
// 0x0055b60c initializeDirectInputMouse
// The form of its sibling initializeDirectInputKeyboard 0x0055b7bc: a named `int zero = 0` first, cached root /
// device locals, and early returns (no single errorCode variable).

#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" IDirectInput8A* g_0x008092dc;          // DirectInputRoot
#include "EQMisc.h"   // g_DI8Mouse
extern "C" IDirectInputDevice8A* g_0x008092e4;          // DirectInputDeviceMouse
extern "C" DIPROPDWORD g_0x00809090;   // mouseProperty

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

int __cdecl initializeDirectInputMouse(void* hwnd)   // 0x0055b60c; void*, as its link name ?initializeDirectInputMouse@@YAHPAX@Z says
{
    int zero = 0;
    IDirectInput8A* root = g_DI8Main;   // 0x008092dc
    if (root == 0) {
        fdebug((const char*)((int)"DirectInputCreate has not been created!\n"));   // 0x00564b10; 0x006264d0
        return 1;
    }
    if (FAILED(root->CreateDevice(GUID_SysMouse, &g_DI8Mouse, (IUnknown*)zero))) {   // 0x005ea92c, 0x008092e4
        return 2;
    }
    IDirectInputDevice8A* dev = g_DI8Mouse;   // 0x008092e4
    DIDEVCAPS caps;
    caps.dwSize = sizeof(DIDEVCAPS);
    dev->GetCapabilities(&caps);
    if ((caps.dwFlags & DIDC_ATTACHED) == 0 || (g_0x00807df8 = 1, caps.dwAxes <= 2)) {
        g_0x00807df8 = zero;
    }
    dev = g_DI8Mouse;   // 0x008092e4
    if (FAILED(dev->SetDataFormat(&c_dfDIMouse))) {   // 0x005ea6fc
        return 4;
    }
    dev = g_DI8Mouse;   // 0x008092e4
    if (FAILED(dev->SetCooperativeLevel((HWND)hwnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND))) {
        return 5;
    }
    DIPROPHEADER* prop = &g_0x00809090.diph;
    memset(prop, zero, sizeof(DIPROPDWORD));  // 0x005c6810
    g_0x00809090.diph.dwSize = sizeof(DIPROPDWORD);
    g_0x00809090.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    g_0x00809090.diph.dwObj = zero;
    g_0x00809090.diph.dwHow = zero;   // DIPH_DEVICE
    g_0x00809090.dwData = 0x80;
    dev = g_DI8Mouse;   // 0x008092e4
    if (FAILED(dev->SetProperty(DIPROP_BUFFERSIZE, prop))) {
        return 6;
    }
    dev = g_DI8Mouse;   // 0x008092e4
    if (FAILED(dev->Acquire())) {
        return 7;
    }
    g_0x006253d8 = 1;
    return 0;
}
