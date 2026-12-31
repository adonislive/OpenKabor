
// 0x0055afb3 FlushKey
#include "EQMisc.h"   // g_DI8Keyboard
#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" IDirectInputDevice8A* g_0x008092e0;  // keyboard device

int __cdecl FlushKey()   // 0x0055afb3
{
    char buffer[0x280];
    DWORD size = 0x20;
    IDirectInputDevice8A* obj = g_DI8Keyboard;   // 0x008092e0
    obj->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), (DIDEVICEOBJECTDATA*)buffer, &size, 0);
    return size;
}
