#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CListWnd_AtexitDestructor();   // the definer's declaration (?CListWnd_AtexitDestructor@@YAXXZ, 0x0057dbd0)
// 0x0057dbc0 CListWnd_RegisterAtexit: registers CListWnd_AtexitDestructor 0x0057dbd0 with atexit 0x005c660c
void CListWnd_RegisterAtexit() { atexit(CListWnd_AtexitDestructor); }  // 0x0057dbd0; 0x0057dbc0; 0x005c660c
