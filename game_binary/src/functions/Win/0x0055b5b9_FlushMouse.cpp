
// 0x0055b5b9 FlushMouse
#include "EQMisc.h"   // g_DI8Mouse
#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" IDirectInputDevice8A* g_0x008092e4;  // mouse device pointer
extern "C" int g_0x008092f0;
extern "C" int g_0x008092f4;

#pragma optimize("y", off)
int __cdecl FlushMouse()   // 0x0055b5b9
{
    char buf[0xA00];
    IDirectInputDevice8A* dev = g_DI8Mouse;   // 0x008092e4
    DWORD count = 128;
    g_0x008092f0 = 0;
    g_0x008092f4 = 0;
    if (FAILED(dev->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), (DIDEVICEOBJECTDATA*)buf, &count, 0))) {
        if (FAILED(g_DI8Mouse->Acquire()))   // 0x008092e4
            return 7;
    }
    return 1;
}
#pragma optimize("", on)
