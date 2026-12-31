#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CursorResizeNESW_AtexitDestructor();   // the definer's declaration (?CursorResizeNESW_AtexitDestructor@@YAXXZ, 0x0059dc10)
// 0x0059dc00
void CursorResizeNESW_RegisterAtexit() { atexit(CursorResizeNESW_AtexitDestructor); }  // 0x0059dc10; 0x0059dc00; 0x005c660c
