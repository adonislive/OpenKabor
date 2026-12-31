
// 0x0055b925 ReleaseDirectInputKeyboard
// Same pattern as KillMouse but different global
#include "EQMisc.h"   // g_DI8Keyboard
#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" IDirectInputDevice8A* g_0x008092e0;  // keyboard interface pointer

extern "C" void __cdecl ReleaseDirectInputKeyboard()   // 0x0055b925
{
    IDirectInputDevice8A* dev = g_DI8Keyboard;   // 0x008092e0
    if (dev) {
        dev->Unacquire();
        dev = g_DI8Keyboard;   // 0x008092e0
        dev->Release();
        g_DI8Keyboard = 0;   // 0x008092e0
    }
}
