#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXStr_AtexitDestructor();   // the definer's declaration (?CXStr_AtexitDestructor@@YAXXZ, 0x00578a50)
// 0x00578a40 CXStr_RegisterAtexit: registers CXStr_AtexitDestructor 0x00578a50 with atexit 0x005c660c
void CXStr_RegisterAtexit() { atexit(CXStr_AtexitDestructor); }  // 0x00578a50; 0x00578a40; 0x005c660c
