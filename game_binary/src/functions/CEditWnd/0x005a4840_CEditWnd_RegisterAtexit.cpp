#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CEditWnd_AtexitDestructor();   // the definer's declaration (?CEditWnd_AtexitDestructor@@YAXXZ, 0x005a4850)
// 0x005a4840
void CEditWnd_RegisterAtexit() { atexit(CEditWnd_AtexitDestructor); }  // 0x005a4850; 0x005a4840; 0x005c660c
