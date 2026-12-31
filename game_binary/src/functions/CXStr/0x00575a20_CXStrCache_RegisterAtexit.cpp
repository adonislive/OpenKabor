#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXStrCache_AtexitDestructor();   // 0x00575a30; definer's declaration (?CXStrCache_AtexitDestructor@@YAXXZ)
// 0x00575a20 CXStrCache_RegisterAtexit
void CXStrCache_RegisterAtexit() { atexit(&CXStrCache_AtexitDestructor); }  // 0x00575a30; 0x00575a20; 0x005c660c
