#include <stdlib.h>  // atexit (the real C runtime header)
void CCharacterCreation_AtexitDestructor();   // the definer's declaration (?CCharacterCreation_AtexitDestructor@@YAXXZ, 0x0040ee58)
// 0x0040ee4c
void CCharacterCreation_RegisterAtexit() { atexit(CCharacterCreation_AtexitDestructor); }  // 0x0040ee58; 0x0040ee4c; 0x005c660c
