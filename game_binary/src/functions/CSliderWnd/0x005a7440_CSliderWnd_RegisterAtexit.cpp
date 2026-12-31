#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CSliderWnd_AtexitDestructor();   // the definer's declaration (?CSliderWnd_AtexitDestructor@@YAXXZ, 0x005a7450)
// 0x005a7440
void CSliderWnd_RegisterAtexit() { atexit(CSliderWnd_AtexitDestructor); }  // 0x005a7450; 0x005a7440; 0x005c660c
