#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXStrCriticalSection_AtexitDestructor();   // 0x005758a0; definer's declaration (?CXStrCriticalSection_AtexitDestructor@@YAXXZ)
// 0x00575890 CXStrCriticalSection_RegisterAtexit
void CXStrCriticalSection_RegisterAtexit() { atexit(&CXStrCriticalSection_AtexitDestructor); }  // 0x005758a0; 0x00575890; 0x005c660c
