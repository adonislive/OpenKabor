#include <stdlib.h>  // atexit (the real C runtime header)
void CChatManager_AtexitDestructor();   // the definer's declaration (?CChatManager_AtexitDestructor@@YAXXZ, 0x004137b1)
// 0x004137a5
void CChatManager_RegisterAtexit() { atexit(CChatManager_AtexitDestructor); }  // 0x004137b1; 0x004137a5; 0x005c660c
