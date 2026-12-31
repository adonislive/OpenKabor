#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CDIMap_AtexitDestructor();   // the definer's declaration (?CDIMap_AtexitDestructor@@YAXXZ, 0x005c3750)
// 0x005c3740
void CDIMap_RegisterAtexit() { atexit(CDIMap_AtexitDestructor); }  // 0x005c3750; 0x005c3740; 0x005c660c
