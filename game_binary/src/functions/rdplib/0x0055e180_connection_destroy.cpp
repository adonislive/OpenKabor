// 0x0055e180 connection_destroy
// tx_destroy 0x0055f020 (rdplib.h)
// rx_destroy 0x00562180 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*); // 0x005e3104 DeleteCriticalSection
#pragma optimize("t", on)
// 0x0055e180
void __cdecl connection_destroy(connection_t* c) {
    tx_destroy(c);   // 0x0055f020
    rx_destroy(c);   // 0x00562180
    DeleteCriticalSection(&c->cn_lock); // 0x005e3104
}
#pragma optimize("s", on)

