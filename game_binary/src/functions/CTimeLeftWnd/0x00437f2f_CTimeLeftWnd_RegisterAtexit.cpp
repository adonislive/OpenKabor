#include <stdlib.h>  // atexit (the real C runtime header)
void CTimeLeftWnd_AtexitDestructor();   // the definer's declaration (?CTimeLeftWnd_AtexitDestructor@@YAXXZ, 0x00437f3b)
// 0x00437f2f
void CTimeLeftWnd_RegisterAtexit() { atexit(CTimeLeftWnd_AtexitDestructor); }  // 0x00437f3b; 0x00437f2f; 0x005c660c
