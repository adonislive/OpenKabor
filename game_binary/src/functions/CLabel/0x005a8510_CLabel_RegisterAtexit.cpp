#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CLabel_AtexitDestructor();   // the definer's declaration (?CLabel_AtexitDestructor@@YAXXZ, 0x005a8520)
// 0x005a8510
void CLabel_RegisterAtexit() { atexit(CLabel_AtexitDestructor); }  // 0x005a8520; 0x005a8510; 0x005c660c
