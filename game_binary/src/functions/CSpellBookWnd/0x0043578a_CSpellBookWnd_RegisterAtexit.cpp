#include <stdlib.h>  // atexit (the real C runtime header)
void CSpellBookWnd_AtexitDestructor();   // the definer's declaration (?CSpellBookWnd_AtexitDestructor@@YAXXZ, 0x00435796)
// 0x0043578a
void CSpellBookWnd_RegisterAtexit() { atexit(CSpellBookWnd_AtexitDestructor); }  // 0x00435796; 0x0043578a; 0x005c660c
