
// 0x00564180 uevent_create
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
extern "C" __declspec(dllimport) int __stdcall CreateEventA(int, int, int, int); // 0x005e31d4 CreateEventA
// 0x00564180
unsigned int __cdecl uevent_create(uevent_t* event_out) {
    int h = CreateEventA(0, 0, 0, 0); // 0x005e31d4
    event_out->event = (void*)h;
    if (h) return 0;
    return 3;
}
#pragma optimize("", on)
