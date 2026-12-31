#include <stdlib.h>  // atexit (the real C runtime header)
void CCharacterSelect_AtexitDestructor();   // the definer's declaration (?CCharacterSelect_AtexitDestructor@@YAXXZ, 0x004100d8)
// 0x004100cc
void CCharacterSelect_RegisterAtexit() { atexit(CCharacterSelect_AtexitDestructor); }  // 0x004100d8; 0x004100cc; 0x005c660c
