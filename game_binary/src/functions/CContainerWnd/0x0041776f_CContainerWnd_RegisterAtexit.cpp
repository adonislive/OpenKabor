#include <stdlib.h>  // atexit (the real C runtime header)
void CContainerWnd_AtexitDestructor();   // the definer's declaration (?CContainerWnd_AtexitDestructor@@YAXXZ, 0x0041777b)
// 0x0041776f
void CContainerWnd_RegisterAtexit() { atexit(CContainerWnd_AtexitDestructor); }  // 0x0041777b; 0x0041776f; 0x005c660c
