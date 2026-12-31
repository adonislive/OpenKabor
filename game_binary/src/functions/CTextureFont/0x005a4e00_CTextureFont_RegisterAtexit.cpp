#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CTextureFont_AtexitDestructor();   // the definer's declaration (?CTextureFont_AtexitDestructor@@YAXXZ, 0x005a4e10)
// 0x005a4e00
void CTextureFont_RegisterAtexit() { atexit(CTextureFont_AtexitDestructor); }  // 0x005a4e10; 0x005a4e00; 0x005c660c
