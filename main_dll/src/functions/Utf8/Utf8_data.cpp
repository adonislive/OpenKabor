// COMPILE_FLAGS: /O2
// Utf8: the zero-filled variables from 0x1022c990 to 0x1026ccb8. The section names give them their addresses. "= 0" would put a variable elsewhere.
// What the variables are for: the modules' headers.
#include "Utf8.h"

#pragma bss_seg(".datz$1022c990")
wchar_t in_buffer[0x20000];             // 0x1022c990 (the Mac client's name): the text that IncommingConvert returns
#pragma bss_seg(".datz$1026c990")
char g_0x1026c990[0x2a8];               // 0x1026c990: no code uses it
#pragma bss_seg(".datz$1026ccb8")
char out_buffer[0x20000];               // 0x1026ccb8 (the Mac client's name): the text that OutgoingConvert returns
#pragma bss_seg()
