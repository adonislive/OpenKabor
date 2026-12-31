#include <stdlib.h>  // atexit (the real C runtime header)
void CEverQuest_AtexitDestructor2();   // the definer's declaration (?CEverQuest_AtexitDestructor2@@YAXXZ, 0x004e34aa)
// 0x004e349e
void CEverQuest_RegisterAtexit2() { atexit(CEverQuest_AtexitDestructor2); }  // 0x004e34aa; 0x004e349e; 0x005c660c
