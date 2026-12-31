#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CursorResizeNS_AtexitDestructor();   // the definer's declaration (?CursorResizeNS_AtexitDestructor@@YAXXZ, 0x0059dc60)
// 0x0059dc50
void CursorResizeNS_RegisterAtexit() { atexit(CursorResizeNS_AtexitDestructor); }  // 0x0059dc60; 0x0059dc50; 0x005c660c
