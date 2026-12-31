#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CTabWnd_AtexitDestructor();   // the definer's declaration (?CTabWnd_AtexitDestructor@@YAXXZ, 0x005948f0)
// 0x005948e0
void CTabWnd_RegisterAtexit() { atexit(CTabWnd_AtexitDestructor); }  // 0x005948f0; 0x005948e0; 0x005c660c
