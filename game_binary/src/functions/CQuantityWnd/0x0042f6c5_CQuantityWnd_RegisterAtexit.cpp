#include <stdlib.h>  // atexit (the real C runtime header)
void CQuantityWnd_AtexitDestructor();   // the definer's declaration (?CQuantityWnd_AtexitDestructor@@YAXXZ, 0x0042f6d1)
// 0x0042f6c5
void CQuantityWnd_RegisterAtexit() { atexit(CQuantityWnd_AtexitDestructor); }  // 0x0042f6d1; 0x0042f6c5; 0x005c660c
