#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXWndManager_AtexitDestructor();   // the definer's declaration (?CXWndManager_AtexitDestructor@@YAXXZ, 0x005a1410)
// 0x005a1400
void CXWndManager_RegisterAtexit() { atexit(CXWndManager_AtexitDestructor); }  // 0x005a1410; 0x005a1400; 0x005c660c
