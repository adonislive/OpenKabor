#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CEditBaseWnd_AtexitDestructor();   // the definer's declaration (?CEditBaseWnd_AtexitDestructor@@YAXXZ, 0x005a75b0)
// 0x005a75a0
void CEditBaseWnd_RegisterAtexit() { atexit(CEditBaseWnd_AtexitDestructor); }  // 0x005a75b0; 0x005a75a0; 0x005c660c
