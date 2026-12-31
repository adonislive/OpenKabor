#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CSpellGemWnd_AtexitDestructor();   // the definer's declaration (?CSpellGemWnd_AtexitDestructor@@YAXXZ, 0x005a69c0)
// 0x005a69b0
void CSpellGemWnd_RegisterAtexit() { atexit(CSpellGemWnd_AtexitDestructor); }  // 0x005a69c0; 0x005a69b0; 0x005c660c
