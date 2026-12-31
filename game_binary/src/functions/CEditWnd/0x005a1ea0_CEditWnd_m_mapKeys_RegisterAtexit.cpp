#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CEditWnd_m_mapKeys_AtexitDestructor();   // the definer's declaration (?CEditWnd_m_mapKeys_AtexitDestructor@@YAXXZ, 0x005a1eb0)
// 0x005a1ea0
void CEditWnd_m_mapKeys_RegisterAtexit() { atexit(CEditWnd_m_mapKeys_AtexitDestructor); }  // 0x005a1eb0; 0x005a1ea0; 0x005c660c
