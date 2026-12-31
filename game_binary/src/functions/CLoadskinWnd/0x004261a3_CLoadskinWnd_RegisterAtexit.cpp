#include <stdlib.h>  // atexit (the real C runtime header)
void CLoadskinWnd_AtexitDestructor();   // the definer's declaration (?CLoadskinWnd_AtexitDestructor@@YAXXZ, 0x004261af)
// 0x004261a3
void CLoadskinWnd_RegisterAtexit() { atexit(CLoadskinWnd_AtexitDestructor); }  // 0x004261af; 0x004261a3; 0x005c660c
