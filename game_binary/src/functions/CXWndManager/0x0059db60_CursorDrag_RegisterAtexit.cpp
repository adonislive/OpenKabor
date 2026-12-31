#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CursorDrag_AtexitDestructor();   // the definer's declaration (?CursorDrag_AtexitDestructor@@YAXXZ, 0x0059db70)
// 0x0059db60
void CursorDrag_RegisterAtexit() { atexit(CursorDrag_AtexitDestructor); }  // 0x0059db70; 0x0059db60; 0x005c660c
