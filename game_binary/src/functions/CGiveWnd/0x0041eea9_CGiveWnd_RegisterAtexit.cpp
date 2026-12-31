#include <stdlib.h>  // atexit (the real C runtime header)
void CGiveWnd_AtexitDestructor();   // the definer's declaration (?CGiveWnd_AtexitDestructor@@YAXXZ, 0x0041eeb5)
// 0x0041eea9
void CGiveWnd_RegisterAtexit() { atexit(CGiveWnd_AtexitDestructor); }  // 0x0041eeb5; 0x0041eea9; 0x005c660c
