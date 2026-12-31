#include <stdlib.h>  // atexit (the real C runtime header)
void CCursorAttachment_AtexitDestructor();   // the definer's declaration (?CCursorAttachment_AtexitDestructor@@YAXXZ, 0x004194d3)
// 0x004194c7
void CCursorAttachment_RegisterAtexit() { atexit(CCursorAttachment_AtexitDestructor); }  // 0x004194d3; 0x004194c7; 0x005c660c
