#include <stdlib.h>  // atexit (the real C runtime header)
void CMerchantWnd_AtexitDestructor();   // the definer's declaration (?CMerchantWnd_AtexitDestructor@@YAXXZ, 0x004285d9)
// 0x004285cd
void CMerchantWnd_RegisterAtexit() { atexit(CMerchantWnd_AtexitDestructor); }  // 0x004285d9; 0x004285cd; 0x005c660c
