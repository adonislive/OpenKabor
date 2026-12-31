/* 0x1006b050 t3dGetCharWidths: puts the widths of the characters 0 to 255 into widths, 256 bytes, none above 127. For a font of Windows (bGDI),
   and only after _t3dPrepareDeferredText 0x1006b4a0 has run once: that makes the scratchDC it needs. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dGetCharWidths(T3D_FONT* font, char* widths)
{
    int buffer[256];
    int i;

    SelectObject(scratchDC, font->hFont);
    GetCharWidth32W(scratchDC, 0, 255, buffer);
    for (i = 0; i < 256; i++)
        widths[i] = (char)max(min(buffer[i], 127), -127);
}
