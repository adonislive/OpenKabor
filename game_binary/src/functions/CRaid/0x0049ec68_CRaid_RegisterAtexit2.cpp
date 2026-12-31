#include <stdlib.h>  // atexit (the real C runtime header)
void CRaid_AtexitDestructor2();   // the definer's declaration (?CRaid_AtexitDestructor2@@YAXXZ, 0x0049ec74)
// 0x0049ec68
void CRaid_RegisterAtexit2() { atexit(CRaid_AtexitDestructor2); }  // 0x0049ec74; 0x0049ec68; 0x005c660c
