#include <stdlib.h>  // atexit (the real C runtime header)
void CTextEntryWnd_AtexitDestructor();   // the definer's declaration (?CTextEntryWnd_AtexitDestructor@@YAXXZ, 0x00437c51)
// 0x00437c45
void CTextEntryWnd_RegisterAtexit() { atexit(CTextEntryWnd_AtexitDestructor); }  // 0x00437c51; 0x00437c45; 0x005c660c
