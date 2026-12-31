#include "Login.h"

// 0x10022620 -- clears the login screens' status line
void __cdecl clearStatusMessage()
{
    surface_blit(screenSurface, 0x136, 0x190, statusBackground, 0, 0, 0x12c, 0x14, 0);   // 0x1005e1b0, 0x1007fb24
}
