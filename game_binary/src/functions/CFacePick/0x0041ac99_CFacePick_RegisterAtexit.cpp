#include <stdlib.h>  // atexit (the real C runtime header)
void CFacePick_AtexitDestructor();   // the definer's declaration (?CFacePick_AtexitDestructor@@YAXXZ, 0x0041aca5)
// 0x0041ac99
void CFacePick_RegisterAtexit() { atexit(CFacePick_AtexitDestructor); }  // 0x0041aca5; 0x0041ac99; 0x005c660c
