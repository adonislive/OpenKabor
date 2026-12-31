// COMPILE_FLAGS: /O2
// HostList: the zero-filled variables from 0x1028cdcc to 0x1028cdd4. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "HostList.h"

#pragma bss_seg(".datz$1028cdcc")
FILE *config_fp;                        // 0x1028cdcc (the Mac client's name): eqhost.txt
#pragma bss_seg(".datz$1028cdd0")
char *config_mem;                       // 0x1028cdd0 (the Mac client's name): its text
#pragma bss_seg(".datz$1028cdd4")
char g_0x1028cdd4[0x8];                 // 0x1028cdd4: no code uses it
#pragma bss_seg()
