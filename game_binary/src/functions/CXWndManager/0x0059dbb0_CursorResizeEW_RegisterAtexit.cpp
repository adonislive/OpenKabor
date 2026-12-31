#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CursorResizeEW_AtexitDestructor();   // the definer's declaration (?CursorResizeEW_AtexitDestructor@@YAXXZ, 0x0059dbc0)
// 0x0059dbb0
void CursorResizeEW_RegisterAtexit() { atexit(CursorResizeEW_AtexitDestructor); }  // 0x0059dbc0; 0x0059dbb0; 0x005c660c
