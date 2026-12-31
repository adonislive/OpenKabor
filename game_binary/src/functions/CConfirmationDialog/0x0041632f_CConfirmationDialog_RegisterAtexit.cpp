#include <stdlib.h>  // atexit (the real C runtime header)
void CConfirmationDialog_AtexitDestructor();   // the definer's declaration (?CConfirmationDialog_AtexitDestructor@@YAXXZ, 0x0041633b)
// 0x0041632f
void CConfirmationDialog_RegisterAtexit() { atexit(CConfirmationDialog_AtexitDestructor); }  // 0x0041633b; 0x0041632f; 0x005c660c
