#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CTAFrameDraw_AtexitDestructor();   // the definer's declaration (?CTAFrameDraw_AtexitDestructor@@YAXXZ, 0x005a5bb0)
// 0x005a5ba0
void CTAFrameDraw_RegisterAtexit() { atexit(CTAFrameDraw_AtexitDestructor); }  // 0x005a5bb0; 0x005a5ba0; 0x005c660c
