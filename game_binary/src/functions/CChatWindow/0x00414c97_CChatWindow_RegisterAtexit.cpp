#include <stdlib.h>  // atexit (the real C runtime header)
void CChatWindow_AtexitDestructor();   // the definer's declaration (?CChatWindow_AtexitDestructor@@YAXXZ, 0x00414ca3)
// 0x00414c97
void CChatWindow_RegisterAtexit() { atexit(CChatWindow_AtexitDestructor); }  // 0x00414ca3; 0x00414c97; 0x005c660c
