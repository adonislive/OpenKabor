#include <stdlib.h>  // atexit (the real C runtime header)
void CInventoryWnd_AtexitDestructor();   // the definer's declaration (?CInventoryWnd_AtexitDestructor@@YAXXZ, 0x00421b34)
// 0x00421b28
void CInventoryWnd_RegisterAtexit() { atexit(CInventoryWnd_AtexitDestructor); }  // 0x00421b34; 0x00421b28; 0x005c660c
