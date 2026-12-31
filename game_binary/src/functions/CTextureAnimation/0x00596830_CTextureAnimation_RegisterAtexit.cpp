#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CTextureAnimation_AtexitDestructor();   // the definer's declaration (?CTextureAnimation_AtexitDestructor@@YAXXZ, 0x00596840)
// 0x00596830
void CTextureAnimation_RegisterAtexit() { atexit(CTextureAnimation_AtexitDestructor); }  // 0x00596840; 0x00596830; 0x005c660c
