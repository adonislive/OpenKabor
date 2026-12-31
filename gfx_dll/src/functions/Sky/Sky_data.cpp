// COMPILE_FLAGS: /O2
/* sky.c's data; the section name gives it its address. */
#include "Sky.h"

#pragma bss_seg(".datz$103cc84c")
int bPreSkyFogEnabled;  /* 0x103cc84c: whether there was fog before t3dPaintSky turned it off; name as in the Mac client's symbols */
