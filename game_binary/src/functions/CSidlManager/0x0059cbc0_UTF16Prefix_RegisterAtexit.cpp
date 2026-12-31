#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void UTF16Prefix_AtexitDestructor();   // the definer's declaration (?UTF16Prefix_AtexitDestructor@@YAXXZ, 0x0059cbd0)
// 0x0059cbc0
void UTF16Prefix_RegisterAtexit() { atexit(UTF16Prefix_AtexitDestructor); }  // 0x0059cbd0; 0x0059cbc0; 0x005c660c
