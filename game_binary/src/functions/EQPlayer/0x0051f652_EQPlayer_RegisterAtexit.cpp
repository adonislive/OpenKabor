#include <stdlib.h>  // atexit (the real C runtime header)
void EQPlayer_AtexitDestructor();   // the definer's declaration (?EQPlayer_AtexitDestructor@@YAXXZ, 0x0051f65e)
// 0x0051f652
void EQPlayer_RegisterAtexit() { atexit(EQPlayer_AtexitDestructor); }  // 0x0051f65e; 0x0051f652; 0x005c660c
