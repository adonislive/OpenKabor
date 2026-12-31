#include <stdlib.h>  // atexit (the real C runtime header)
void CSocialEditWnd_AtexitDestructor();   // the definer's declaration (?CSocialEditWnd_AtexitDestructor@@YAXXZ, 0x0043324e)
// 0x00433242
void CSocialEditWnd_RegisterAtexit() { atexit(CSocialEditWnd_AtexitDestructor); }  // 0x0043324e; 0x00433242; 0x005c660c
