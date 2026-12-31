#include <stdlib.h>  // atexit (the real C runtime header)
void CMusicPlayerWnd_AtexitDestructor();   // the definer's declaration (?CMusicPlayerWnd_AtexitDestructor@@YAXXZ, 0x004293ac)
// 0x004293a0
void CMusicPlayerWnd_RegisterAtexit() { atexit(CMusicPlayerWnd_AtexitDestructor); }  // 0x004293ac; 0x004293a0; 0x005c660c
