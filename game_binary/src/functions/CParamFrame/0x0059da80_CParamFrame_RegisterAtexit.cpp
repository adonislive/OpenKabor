#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CParamFrame_AtexitDestructor();   // the definer's declaration (?CParamFrame_AtexitDestructor@@YAXXZ, 0x0059da90)
// 0x0059da80
void CParamFrame_RegisterAtexit() { atexit(CParamFrame_AtexitDestructor); }  // 0x0059da90; 0x0059da80; 0x005c660c
