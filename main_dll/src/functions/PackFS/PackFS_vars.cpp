// COMPILE_FLAGS: /O2
// PackFS: the zero-filled variable at 0x1005e210. The section name gives it its address; "= 0" would put it elsewhere.
#include <windows.h>
#include "PackFS.h"

#pragma bss_seg(".datz$1005e210")
CRITICAL_SECTION _packfsCS;          // 0x1005e210 (the Mac client's name): the critical section of the pack files
// 0x1005e240..0x1005e24f: the four static members (_Nil and _Nilrefs) of the pack files' two maps, which <map> defines
#pragma bss_seg()
