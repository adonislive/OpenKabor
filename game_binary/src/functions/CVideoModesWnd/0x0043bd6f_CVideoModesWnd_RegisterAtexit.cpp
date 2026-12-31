#include <stdlib.h>  // atexit (the real C runtime header)
void CVideoModesWnd_AtexitDestructor();   // the definer's declaration (?CVideoModesWnd_AtexitDestructor@@YAXXZ, 0x0043bd7b)
// 0x0043bd6f
void CVideoModesWnd_RegisterAtexit() { atexit(CVideoModesWnd_AtexitDestructor); }  // 0x0043bd7b; 0x0043bd6f; 0x005c660c
