#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CursorResizeNWSE_AtexitDestructor();   // the definer's declaration (?CursorResizeNWSE_AtexitDestructor@@YAXXZ, 0x0059dcb0)
// 0x0059dca0
void CursorResizeNWSE_RegisterAtexit() { atexit(CursorResizeNWSE_AtexitDestructor); }  // 0x0059dcb0; 0x0059dca0; 0x005c660c
