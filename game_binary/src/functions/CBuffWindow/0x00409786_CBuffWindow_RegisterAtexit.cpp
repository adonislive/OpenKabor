#include <stdlib.h>  // atexit (the real C runtime header)
void CBuffWindow_AtexitDestructor();   // the definer's declaration (?CBuffWindow_AtexitDestructor@@YAXXZ, 0x00409792)
// 0x00409786
void CBuffWindow_RegisterAtexit() { atexit(CBuffWindow_AtexitDestructor); }  // 0x00409792; 0x00409786; 0x005c660c
