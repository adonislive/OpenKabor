#include <stdlib.h>  // atexit (the real C runtime header)
void CRaid_AtexitDestructor();   // the definer's declaration (?CRaid_AtexitDestructor@@YAXXZ, 0x0049eb75)
// 0x0049eb69
void CRaid_RegisterAtexit() { atexit(CRaid_AtexitDestructor); }  // 0x0049eb75; 0x0049eb69; 0x005c660c
