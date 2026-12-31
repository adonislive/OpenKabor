#include <stdlib.h>  // atexit (the real C runtime header)
void CNoteWnd_AtexitDestructor();   // the definer's declaration (?CNoteWnd_AtexitDestructor@@YAXXZ, 0x0042975d)
// 0x00429751
void CNoteWnd_RegisterAtexit() { atexit(CNoteWnd_AtexitDestructor); }  // 0x0042975d; 0x00429751; 0x005c660c
