#include <stdlib.h>  // atexit (the real C runtime header)
void CItemDisplayWnd_AtexitDestructor();   // the definer's declaration (?CItemDisplayWnd_AtexitDestructor@@YAXXZ, 0x00425e13)
// 0x00425e07
void CItemDisplayWnd_RegisterAtexit() { atexit(CItemDisplayWnd_AtexitDestructor); }  // 0x00425e13; 0x00425e07; 0x005c660c
