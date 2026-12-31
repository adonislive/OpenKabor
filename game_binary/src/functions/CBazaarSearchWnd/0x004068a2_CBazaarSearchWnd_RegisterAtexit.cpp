#include <stdlib.h>  // atexit (the real C runtime header)
void CBazaarSearchWnd_AtexitDestructor();   // the definer's declaration (?CBazaarSearchWnd_AtexitDestructor@@YAXXZ, 0x004068ae)
// 0x004068a2
void CBazaarSearchWnd_RegisterAtexit() { atexit(CBazaarSearchWnd_AtexitDestructor); }  // 0x004068ae; 0x004068a2; 0x005c660c
