#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CButtonWnd_AtexitDestructor();   // the definer's declaration (?CButtonWnd_AtexitDestructor@@YAXXZ, 0x00595910)
// 0x00595900
void CButtonWnd_RegisterAtexit() { atexit(CButtonWnd_AtexitDestructor); }  // 0x00595910; 0x00595900; 0x005c660c
