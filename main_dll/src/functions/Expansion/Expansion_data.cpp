// COMPILE_FLAGS: /O2
// Expansion: the zero-filled variable at 0x101e8908. The section name gives it its address; "= 0" would put it elsewhere. What it is for: the
// module's header.
#include "Expansion.h"

#pragma bss_seg(".datz$101e8908")
UIInputField *expansionKeyField;        // 0x101e8908 (our name): the key of an expansion is typed here
#pragma bss_seg(".datz$101e890c")
char g_0x101e890c[0x28];                // 0x101e890c: no code uses it
#pragma bss_seg()
