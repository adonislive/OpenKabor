#include <stdlib.h>  // atexit (the real C runtime header)
void CSkillsSelectWnd_AtexitDestructor();   // 0x00432729
void CSkillsSelectWnd_RegisterAtexit()   // 0x0043271d
{
    atexit(CSkillsSelectWnd_AtexitDestructor);  // 0x005c660c; 0x00432729
}
