#include "CSkillsSelectWnd.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*); // 0x005e31c0 SetEvent

// 0x005641a0 uevent_signal
#pragma optimize("t", on)
// 0x005641a0
void __cdecl uevent_signal(uevent_t* event_handle) {
    int h = (int)event_handle->event;
    SetEvent((void*)h); // 0x005e31c0
}
#pragma optimize("", on)

// Link-steering item, NOT recovered source: a never-called function that names FlushFileBuffers, so the
// link resolves it at eqgame's place in its DLL's import order; /OPT:REF drops the function itself.
extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void*);
void tu_context_005641a0_1() { FlushFileBuffers(0); }
