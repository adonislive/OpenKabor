#include <stdlib.h>  // atexit (the real C runtime header)
void CRaidOptionsWnd_AtexitDestructor();   // the definer's declaration (?CRaidOptionsWnd_AtexitDestructor@@YAXXZ, 0x0042fc7f)
// 0x0042fc73
void CRaidOptionsWnd_RegisterAtexit() { atexit(CRaidOptionsWnd_AtexitDestructor); }  // 0x0042fc7f; 0x0042fc73; 0x005c660c
