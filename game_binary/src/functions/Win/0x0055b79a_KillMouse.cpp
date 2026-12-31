
// 0x0055b79a KillMouse
// cdecl, no params. Reads global pointer, calls vtable methods, clears global.
// =====================================================
#include "EQMisc.h"   // g_DI8Mouse
#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" IDirectInputDevice8A* g_0x008092e4;  // mouse interface pointer

void __cdecl KillMouse()   // 0x0055b79a
{
    IDirectInputDevice8A* dev = g_DI8Mouse;   // 0x008092e4
    if (dev) {
        dev->Unacquire();
        dev = g_DI8Mouse;   // 0x008092e4
        dev->Release();
        g_DI8Mouse = 0;   // 0x008092e4
    }
}
