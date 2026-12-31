// COMPILE_FLAGS: /O2
// Fonts: the zero-filled variable at 0x10295ab0. The section name gives it its address; "= 0" would put it elsewhere. What it is for: the module's
// header.
#include "Fonts.h"

#pragma bss_seg(".datz$10295ab0")
FontManager *fontManagerInstance;       // 0x10295ab0 (our name): the only font manager
#pragma bss_seg()
