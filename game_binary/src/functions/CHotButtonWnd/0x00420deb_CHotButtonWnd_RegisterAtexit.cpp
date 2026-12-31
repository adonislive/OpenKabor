#include <stdlib.h>  // atexit (the real C runtime header)
void CHotButtonWnd_AtexitDestructor();   // the definer's declaration (?CHotButtonWnd_AtexitDestructor@@YAXXZ, 0x00420df7)
// 0x00420deb
void CHotButtonWnd_RegisterAtexit() { atexit(CHotButtonWnd_AtexitDestructor); }  // 0x00420df7; 0x00420deb; 0x005c660c
