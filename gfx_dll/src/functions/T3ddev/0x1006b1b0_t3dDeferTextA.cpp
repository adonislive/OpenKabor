/* 0x1006b1b0 t3dDeferTextA: as t3dDeferTextW 0x1006b230, for a text of bytes in the code page of Windows.
   The DLL's own mistake: the text gets as many characters as it had bytes. In a code page where two bytes make one character, chance
   characters stand behind it. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dDeferTextA(const char* text, T3D_FONT* font, T3D_XYZ* point, D3DCOLOR color, DWORD flags)
{
    wchar_t* wide;

    wide = new wchar_t[strlen(text) + 2];
    MultiByteToWideChar(CP_ACP, 0, text, strlen(text), wide, strlen(text) * 2);
    wide[strlen(text)] = 0;
    t3dDeferTextW(wide, font, point, color, flags);
    delete[] wide;
}
