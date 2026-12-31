#include <stdlib.h>  // atexit (the real C runtime header)
void DrawHandler_AtexitDestructor();   // the definer's declaration (?DrawHandler_AtexitDestructor@@YAXXZ, 0x004195b6)
// 0x004195aa DrawHandler_RegisterAtexit
void DrawHandler_RegisterAtexit() { atexit(DrawHandler_AtexitDestructor); }  // 0x004195b6; 0x004195aa; 0x005c660c
