#include <stdlib.h>  // atexit (the real C runtime header)
void EQ_Main_AtexitDestructor();   // the definer's declaration (?EQ_Main_AtexitDestructor@@YAXXZ, 0x00476f66)
// 0x00476f5a
void EQ_Main_RegisterAtexit() { atexit(EQ_Main_AtexitDestructor); }  // 0x00476f66; 0x00476f5a; 0x005c660c
