#include <stdlib.h>  // atexit (the real C runtime header)
void CPlayerWnd_AtexitDestructor();   // the definer's declaration (?CPlayerWnd_AtexitDestructor@@YAXXZ, 0x0042f196)
// 0x0042f18a
void CPlayerWnd_RegisterAtexit() { atexit(CPlayerWnd_AtexitDestructor); }  // 0x0042f196; 0x0042f18a; 0x005c660c
