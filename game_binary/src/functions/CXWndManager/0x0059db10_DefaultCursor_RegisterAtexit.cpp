#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void DefaultCursor_AtexitDestructor();   // the definer's declaration (?DefaultCursor_AtexitDestructor@@YAXXZ, 0x0059db20)
// 0x0059db10
void DefaultCursor_RegisterAtexit() { atexit(DefaultCursor_AtexitDestructor); }  // 0x0059db20; 0x0059db10; 0x005c660c
