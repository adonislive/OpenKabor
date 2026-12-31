#include <stdlib.h>  // atexit (the real C runtime header)
void CCursorAttachment_AtexitDestructor2();   // the definer's declaration (?CCursorAttachment_AtexitDestructor2@@YAXXZ, 0x0041958c)
// 0x00419580
void CCursorAttachment_RegisterAtexit2() { atexit(CCursorAttachment_AtexitDestructor2); }  // 0x0041958c; 0x00419580; 0x005c660c
