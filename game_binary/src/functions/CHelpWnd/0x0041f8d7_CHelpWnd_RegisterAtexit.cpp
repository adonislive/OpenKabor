#include <stdlib.h>  // atexit (the real C runtime header)
void CHelpWnd_AtexitDestructor();   // the definer's declaration (?CHelpWnd_AtexitDestructor@@YAXXZ, 0x0041f8e3)
// 0x0041f8d7
void CHelpWnd_RegisterAtexit() { atexit(CHelpWnd_AtexitDestructor); }  // 0x0041f8e3; 0x0041f8d7; 0x005c660c
