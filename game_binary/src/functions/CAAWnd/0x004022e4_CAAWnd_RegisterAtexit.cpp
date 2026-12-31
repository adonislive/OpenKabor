#include <stdlib.h>  // atexit (the real C runtime header)
void CAAWnd_AtexitDestructor();   // the definer's declaration (?CAAWnd_AtexitDestructor@@YAXXZ, 0x004022f0)
// 0x004022e4
void CAAWnd_RegisterAtexit() { atexit(CAAWnd_AtexitDestructor); }  // 0x004022f0; 0x004022e4; 0x005c660c
