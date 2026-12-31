// 0x005648c0 serial_rx_init
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#pragma optimize("t", on)
// 0x005648c0
void __cdecl serial_rx_init(serial_rx_t* ptr) {
    memset(ptr, 0, sizeof(serial_rx_t));
}
#pragma optimize("", on)
