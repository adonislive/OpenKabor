#include <stdlib.h>  // atexit (the real C runtime header)
void CLootWnd_AtexitDestructor();   // the definer's declaration (?CLootWnd_AtexitDestructor@@YAXXZ, 0x00426d42)
// 0x00426d36
void CLootWnd_RegisterAtexit() { atexit(CLootWnd_AtexitDestructor); }  // 0x00426d42; 0x00426d36; 0x005c660c
