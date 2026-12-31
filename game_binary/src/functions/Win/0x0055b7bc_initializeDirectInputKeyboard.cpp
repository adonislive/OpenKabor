// 0x0055b7bc initializeDirectInputKeyboard

#include <string.h>  // memset (the real C runtime header)
#include "EQMisc.h"   // g_DI8Main
#include "dinput.h"   // IDirectInput8A / IDirectInputDevice8A, DIDEVCAPS, DIPROPDWORD, DIDEVICEOBJECTDATA (DirectX 8 SDK header)
extern "C" char strings_FailedToAcquireKeyboard[];   // 0x006264fc
extern "C" IDirectInput8A* g_0x008092dc;   // DirectInputRoot
extern "C" IDirectInputDevice8A* g_0x008092e0;   // DirectInputDeviceKeyboard

extern int g_0x00807de0; // no source names it: the DIPROPDWORD (its dwSize, the next four ints after it) this function fills for SetProperty(DIPROP_BUFFERSIZE), a 0x20-event buffer
extern int g_0x00807de4;
extern int g_0x00807de8;
extern int g_0x00807dec;
extern int g_0x00807df0;
extern int g_0x0080931c; // SHIFTisPressed
extern int g_0x00809320; // CTRLisPressed
extern int g_0x00809324; // CAPSLOCKisEnabled
extern int g_0x00809328; // NUMLOCKisEnabled
extern int g_0x0080932c; // ALTisPressed

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

int __cdecl initializeDirectInputKeyboard(struct HWND__* hwnd)   // 0x0055b7bc
{
    int zero = 0;
    IDirectInput8A* root = g_DI8Main;   // 0x008092dc
    if (root == 0) {
        fdebug("DirectInputCreate has not been created!\n");   // 0x00564b10; 0x006264d0
        return 1;
    }
    g_0x0080931c = zero;
    g_0x00809320 = zero;
    g_0x00809324 = zero;
    g_0x00809328 = zero;
    g_0x0080932c = zero;
    if (FAILED(root->CreateDevice(GUID_SysKeyboard, &g_DI8Keyboard, (IUnknown*)zero))) {   // 0x005ea91c, 0x008092e0
        fdebug(strings_FailedToAcquireKeyboard + 168);   // 0x00564b10; 0x006265a4
        return 2;
    }
    IDirectInputDevice8A* dev = g_DI8Keyboard;   // 0x008092e0
    if (FAILED(dev->SetDataFormat(&c_dfDIKeyboard))) {   // 0x005ea904
        fdebug(strings_FailedToAcquireKeyboard + 128);   // 0x00564b10; 0x0062657c
        return 3;
    }
    dev = g_DI8Keyboard;   // 0x008092e0
    int r = dev->SetCooperativeLevel((HWND)hwnd, DISCL_NONEXCLUSIVE | DISCL_BACKGROUND);
    int lastErr = GetLastError(); // 0x005e314c
    if (FAILED(r)) {
        fdebug(strings_FailedToAcquireKeyboard + 72, r, lastErr);   // 0x00564b10; 0x00626544
        return 4;
    }
    void* prop = &g_0x00807de0;
    memset(prop, zero, sizeof(DIPROPDWORD));  // 0x005c6810
    g_0x00807de0 = sizeof(DIPROPDWORD);
    g_0x00807de4 = sizeof(DIPROPHEADER);
    g_0x00807de8 = zero;
    g_0x00807dec = zero;
    g_0x00807df0 = 0x20;
    dev = g_DI8Keyboard;   // 0x008092e0
    if (FAILED(dev->SetProperty(DIPROP_BUFFERSIZE, (DIPROPHEADER*)prop))) {
        fdebug(strings_FailedToAcquireKeyboard + 32);   // 0x00564b10; 0x0062651c
        return 5;
    }
    dev = g_DI8Keyboard;   // 0x008092e0
    if (dev == 0 ||
        dev->Acquire() == DI_OK ||
        SUCCEEDED(g_DI8Keyboard->Acquire())) {   // 0x008092e0
        short (__stdcall *getKeyState)(int) = GetKeyState; // 0x005e3244
        g_0x00809324 = getKeyState(VK_CAPITAL);
        g_0x00809328 = getKeyState(VK_NUMLOCK);
        return 0;
    }
    fdebug(strings_FailedToAcquireKeyboard);   // 0x00564b10; 0x006264fc
    return 1;
}
