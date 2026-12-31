#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CGaugeWnd_AtexitDestructor();   // the definer's declaration (?CGaugeWnd_AtexitDestructor@@YAXXZ, 0x005c2f50)
// 0x005c2f40
void CGaugeWnd_RegisterAtexit() { atexit(CGaugeWnd_AtexitDestructor); }  // 0x005c2f50; 0x005c2f40; 0x005c660c
