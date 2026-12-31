#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CIMEStatusBar_AtexitDestructor();   // the definer's declaration (?CIMEStatusBar_AtexitDestructor@@YAXXZ, 0x005c3bb0)
// 0x005c3ba0
void CIMEStatusBar_RegisterAtexit() { atexit(CIMEStatusBar_AtexitDestructor); }  // 0x005c3bb0; 0x005c3ba0; 0x005c660c
