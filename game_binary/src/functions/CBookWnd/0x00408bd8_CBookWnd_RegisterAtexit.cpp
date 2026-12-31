#include <stdlib.h>  // atexit (the real C runtime header)
void CBookWnd_AtexitDestructor();   // the definer's declaration (?CBookWnd_AtexitDestructor@@YAXXZ, 0x00408be4)
// 0x00408bd8
void CBookWnd_RegisterAtexit() { atexit(CBookWnd_AtexitDestructor); }  // 0x00408be4; 0x00408bd8; 0x005c660c
