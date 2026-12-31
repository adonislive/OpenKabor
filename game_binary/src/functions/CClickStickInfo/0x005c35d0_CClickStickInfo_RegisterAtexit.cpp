#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CClickStickInfo_AtexitDestructor();   // the definer's declaration (?CClickStickInfo_AtexitDestructor@@YAXXZ, 0x005c35e0)
// 0x005c35d0
void CClickStickInfo_RegisterAtexit() { atexit(CClickStickInfo_AtexitDestructor); }  // 0x005c35e0; 0x005c35d0; 0x005c660c
