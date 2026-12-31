#include <stdlib.h>  // atexit (the real C runtime header)
void COptionsWnd_AtexitDestructor();   // the definer's declaration (?COptionsWnd_AtexitDestructor@@YAXXZ, 0x0042c2c4)
// 0x0042c2b8
void COptionsWnd_RegisterAtexit() { atexit(COptionsWnd_AtexitDestructor); }  // 0x0042c2c4; 0x0042c2b8; 0x005c660c
