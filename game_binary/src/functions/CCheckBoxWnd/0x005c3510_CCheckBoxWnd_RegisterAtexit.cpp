#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CCheckBoxWnd_AtexitDestructor();   // the definer's declaration (?CCheckBoxWnd_AtexitDestructor@@YAXXZ, 0x005c3520)
// 0x005c3510
void CCheckBoxWnd_RegisterAtexit() { atexit(CCheckBoxWnd_AtexitDestructor); }  // 0x005c3520; 0x005c3510; 0x005c660c
