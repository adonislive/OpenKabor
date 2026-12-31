#include "CDisplay.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004acbe9 CDisplay_NotifyVideoModeChange
// Our code's name (Mac and PPC have none); the file and label were named for the Win32 call inside, SendMessageA. Unless
// the new UI is on it sends the window message 0x4642 with the mode flag. Caller: ChangeVideoMode 0x004acc0f (20 calls).
// thiscall, 1 stack param (RET 4)
// checks is_new_ui byte, calls SendMessageA via IAT

typedef void* HWND;
typedef unsigned int UINT;
typedef unsigned int WPARAM;
typedef long LPARAM;
typedef long LRESULT;

extern "C" __declspec(dllimport) LRESULT __stdcall SendMessageA(HWND, UINT, WPARAM, LPARAM);

extern "C" unsigned char g_0x008092d8;  // is_new_ui

void CDisplay::NotifyVideoModeChange(long lParam)   // 0x004acbe9
{
    if (!g_bNewUI) {
        SendMessageA((HWND)Hwnd, 0x4642, 0x4242, lParam);
    }
}
