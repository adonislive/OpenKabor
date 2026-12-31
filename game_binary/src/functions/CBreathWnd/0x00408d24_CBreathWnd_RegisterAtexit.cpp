#include <stdlib.h>  // atexit (the real C runtime header)
void CBreathWnd_AtexitDestructor();   // the definer's declaration (?CBreathWnd_AtexitDestructor@@YAXXZ, 0x00408d30)
// 0x00408d24
void CBreathWnd_RegisterAtexit() { atexit(CBreathWnd_AtexitDestructor); }  // 0x00408d30; 0x00408d24; 0x005c660c
