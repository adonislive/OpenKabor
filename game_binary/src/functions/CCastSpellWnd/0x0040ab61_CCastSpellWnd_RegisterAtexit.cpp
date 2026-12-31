#include <stdlib.h>  // atexit (the real C runtime header)
void CCastSpellWnd_AtexitDestructor();   // the definer's declaration (?CCastSpellWnd_AtexitDestructor@@YAXXZ, 0x0040ab6d)
// 0x0040ab61
void CCastSpellWnd_RegisterAtexit() { atexit(CCastSpellWnd_AtexitDestructor); }  // 0x0040ab6d; 0x0040ab61; 0x005c660c
