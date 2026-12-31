#include "EQMisc.h"   // g_HWnd, the viewport
// 0x004f60e0 /microphone
// A small wrapper around PostMessageA 0x005e3274 (an import).
// __cdecl slash command. Calls PostMessageA with g_HWnd.
// No frame, no callee-saves. Args declared (slash command sig) but unused.

extern "C" {
    extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object

    __declspec(dllimport) int __stdcall PostMessageA(int hwnd, int msg, int wParam, int lParam); // 0x005e3274 PostMessageA
}

class EQPlayer;   // Mac / PPC parameter type of do_microphone
// 0x004f60e0
void do_microphone(EQPlayer* unused_param, char* unused_arg)
{
    PostMessageA(g_HWnd, 0x4c8, 0, 0); // 0x005e3274
}

// Link-steering item, NOT recovered source: a never-called function that names SetFocus, so the
// link resolves it at eqgame's place in its DLL's import order; /OPT:REF drops the function itself.
extern "C" __declspec(dllimport) void* __stdcall SetFocus(void*);
void tu_context_004f60e0_1() { SetFocus(0); }
