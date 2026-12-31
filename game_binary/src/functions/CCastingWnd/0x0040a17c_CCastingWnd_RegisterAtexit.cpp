#include <stdlib.h>  // atexit (the real C runtime header)
void CCastingWnd_AtexitDestructor();   // the definer's declaration (?CCastingWnd_AtexitDestructor@@YAXXZ, 0x0040a188)
// 0x0040a17c
void CCastingWnd_RegisterAtexit() { atexit(CCastingWnd_AtexitDestructor); }  // 0x0040a188; 0x0040a17c; 0x005c660c
