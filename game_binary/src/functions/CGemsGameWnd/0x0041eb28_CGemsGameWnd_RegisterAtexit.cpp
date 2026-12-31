#include <stdlib.h>  // atexit (the real C runtime header)
void CGemsGameWnd_AtexitDestructor();   // the definer's declaration (?CGemsGameWnd_AtexitDestructor@@YAXXZ, 0x0041eb34)
// 0x0041eb28
void CGemsGameWnd_RegisterAtexit() { atexit(CGemsGameWnd_AtexitDestructor); }  // 0x0041eb34; 0x0041eb28; 0x005c660c
