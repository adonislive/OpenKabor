#include <stdlib.h>  // atexit (the real C runtime header)
void CCompassWnd_AtexitDestructor();   // the definer's declaration (?CCompassWnd_AtexitDestructor@@YAXXZ, 0x004158f0)
// 0x004158e4
void CCompassWnd_RegisterAtexit() { atexit(CCompassWnd_AtexitDestructor); }  // 0x004158f0; 0x004158e4; 0x005c660c
