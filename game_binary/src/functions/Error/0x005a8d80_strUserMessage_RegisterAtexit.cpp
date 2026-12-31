#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void strUserMessage_AtexitDestructor();   // the definer's declaration (?strUserMessage_AtexitDestructor@@YAXXZ, 0x005a8d90)
// 0x005a8d80
void strUserMessage_RegisterAtexit() { atexit(strUserMessage_AtexitDestructor); }  // 0x005a8d90; 0x005a8d80; 0x005c660c
