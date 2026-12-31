#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void strTraceMessage_AtexitDestructor();   // the definer's declaration (?strTraceMessage_AtexitDestructor@@YAXXZ, 0x005a8de0)
// 0x005a8dd0
void strTraceMessage_RegisterAtexit() { atexit(strTraceMessage_AtexitDestructor); }  // 0x005a8de0; 0x005a8dd0; 0x005c660c
