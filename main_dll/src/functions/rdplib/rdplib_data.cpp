// COMPILE_FLAGS: /O2
// rdplib: the zero-filled variables from 0x102a5cdc to 0x102a5ce8. The section names give them their addresses. "= 0" would put a variable elsewhere.
// What the variables are for: the modules' headers.
#include <stdio.h>
#include "rdplib.h"

#pragma bss_seg(".datz$102a5cdc")
extern "C" { int g_fast_malloc_ready; }        // 0x102a5cdc (the Mac client's name): the size that was passed to fast_malloc_init; 0 while there is no store
#pragma bss_seg(".datz$102a5ce0")
FILE* s_discard_log;                           // 0x102a5ce0 (the Mac client's name): the open discard.log; discard_log_append opens it and nothing closes it
#pragma bss_seg(".datz$102a5ce4")
extern "C" { unsigned int s_last_retire; }     // 0x102a5ce4 (eqgame's name): when a serial function last ran, in ms; nothing reads it
#pragma bss_seg(".datz$102a5ce8")
extern "C" { char net_error_string[0x80]; }    // 0x102a5ce8 (the Mac client's name): where net_strerror writes the number of an error it has no text for
#pragma bss_seg()
