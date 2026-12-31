#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CPageWnd_AtexitDestructor();   // the definer's declaration (?CPageWnd_AtexitDestructor@@YAXXZ, 0x005c1d10)
// 0x005c1d00
void CPageWnd_RegisterAtexit() { atexit(CPageWnd_AtexitDestructor); }  // 0x005c1d10; 0x005c1d00; 0x005c660c
