#include <stdlib.h>
#include "Fonts.h"

// 0x10033ac0 -- returns the font manager; the first call makes it. Without memory the program ends
FontManager * __cdecl fontmanager_get()
{
    if (fontManagerInstance == 0) {   // 0x10295ab0
        fontManagerInstance = new FontManager;   // 0x10295ab0
        if (fontManagerInstance == 0) {   // 0x10295ab0
            logMessage("Could not create the font manager object.");
            exit(-1);
        }
    }
    return fontManagerInstance;   // 0x10295ab0
}
