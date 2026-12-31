#include <stdlib.h>  // atexit (the real C runtime header)
void CBankWnd_AtexitDestructor();   // the definer's declaration (?CBankWnd_AtexitDestructor@@YAXXZ, 0x00404ddd)
// 0x00404dd1
void CBankWnd_RegisterAtexit() { atexit(CBankWnd_AtexitDestructor); }  // 0x00404ddd; 0x00404dd1; 0x005c660c
