#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CComboWnd_AtexitDestructor();   // the definer's declaration (?CComboWnd_AtexitDestructor@@YAXXZ, 0x005a1e70)
// 0x005a1e60
void CComboWnd_RegisterAtexit() { atexit(CComboWnd_AtexitDestructor); }  // 0x005a1e70; 0x005a1e60; 0x005c660c
