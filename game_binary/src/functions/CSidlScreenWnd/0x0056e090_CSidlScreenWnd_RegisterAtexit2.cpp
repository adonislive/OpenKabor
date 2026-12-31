#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CSidlScreenWnd_AtexitDestructor2();   // the definer's declaration (?CSidlScreenWnd_AtexitDestructor2@@YAXXZ, 0x0056e0a0)
// 0x0056e090
void CSidlScreenWnd_RegisterAtexit2() { atexit(CSidlScreenWnd_AtexitDestructor2); }  // 0x0056e0a0; 0x0056e090; 0x005c660c
