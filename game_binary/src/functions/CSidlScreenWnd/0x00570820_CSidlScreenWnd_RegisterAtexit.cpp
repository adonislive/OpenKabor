#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CSidlScreenWnd_AtexitDestructor();   // the definer's declaration (?CSidlScreenWnd_AtexitDestructor@@YAXXZ, 0x00570830)
// 0x00570820
void CSidlScreenWnd_RegisterAtexit() { atexit(CSidlScreenWnd_AtexitDestructor); }  // 0x00570830; 0x00570820; 0x005c660c
