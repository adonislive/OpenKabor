#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CParamFrame_AtexitDestructor2();   // the definer's declaration (?CParamFrame_AtexitDestructor2@@YAXXZ, 0x0059dae0)
// 0x0059dad0
void CParamFrame_RegisterAtexit2() { atexit(CParamFrame_AtexitDestructor2); }  // 0x0059dae0; 0x0059dad0; 0x005c660c
