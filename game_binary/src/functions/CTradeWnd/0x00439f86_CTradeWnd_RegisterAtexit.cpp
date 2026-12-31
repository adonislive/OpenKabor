#include <stdlib.h>  // atexit (the real C runtime header)
void CTradeWnd_AtexitDestructor();   // the definer's declaration (?CTradeWnd_AtexitDestructor@@YAXXZ, 0x00439f92)
// 0x00439f86
void CTradeWnd_RegisterAtexit() { atexit(CTradeWnd_AtexitDestructor); }  // 0x00439f92; 0x00439f86; 0x005c660c
