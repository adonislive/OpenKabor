#include <stdlib.h>  // atexit (the real C runtime header)
void CTargetWnd_AtexitDestructor();   // the definer's declaration (?CTargetWnd_AtexitDestructor@@YAXXZ, 0x004377d1)
// 0x004377c5
void CTargetWnd_RegisterAtexit() { atexit(CTargetWnd_AtexitDestructor); }  // 0x004377d1; 0x004377c5; 0x005c660c
