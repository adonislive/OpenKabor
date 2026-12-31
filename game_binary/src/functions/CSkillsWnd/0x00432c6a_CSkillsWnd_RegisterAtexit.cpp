#include <stdlib.h>  // atexit (the real C runtime header)
void CSkillsWnd_AtexitDestructor();   // the definer's declaration (?CSkillsWnd_AtexitDestructor@@YAXXZ, 0x00432c76)
// 0x00432c6a
void CSkillsWnd_RegisterAtexit() { atexit(CSkillsWnd_AtexitDestructor); }  // 0x00432c76; 0x00432c6a; 0x005c660c
