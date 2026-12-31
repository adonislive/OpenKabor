#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void Error_AtexitDestructor();   // the definer's declaration (?Error_AtexitDestructor@@YAXXZ, 0x005a8ed0)
// 0x005a8ec0
void Error_RegisterAtexit() { atexit(Error_AtexitDestructor); }  // 0x005a8ed0; 0x005a8ec0; 0x005c660c
