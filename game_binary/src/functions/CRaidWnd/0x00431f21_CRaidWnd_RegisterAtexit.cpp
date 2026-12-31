#include <stdlib.h>  // atexit (the real C runtime header)
void CRaidWnd_AtexitDestructor();   // the definer's declaration (?CRaidWnd_AtexitDestructor@@YAXXZ, 0x00431f2d)
// 0x00431f21
void CRaidWnd_RegisterAtexit() { atexit(CRaidWnd_AtexitDestructor); }  // 0x00431f2d; 0x00431f21; 0x005c660c
