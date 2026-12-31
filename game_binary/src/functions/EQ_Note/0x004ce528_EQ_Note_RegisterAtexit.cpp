#include <stdlib.h>  // atexit (the real C runtime header)
void EQ_Note_AtexitDestructor();   // the definer's declaration (?EQ_Note_AtexitDestructor@@YAXXZ, 0x004ce534)
// 0x004ce528
void EQ_Note_RegisterAtexit() { atexit(EQ_Note_AtexitDestructor); }  // 0x004ce534; 0x004ce528; 0x005c660c
