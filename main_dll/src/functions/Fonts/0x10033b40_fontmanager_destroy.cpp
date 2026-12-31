#include "Fonts.h"

// 0x10033b40 -- frees the font manager with all its fonts
void __cdecl fontmanager_destroy()
{
    if (fontManagerInstance != 0) {   // 0x10295ab0
        delete fontManagerInstance;   // 0x10295ab0
        fontManagerInstance = 0;   // 0x10295ab0
    }
}
