#include "Text.h"
#include "Language.h"

// 0x1000abe0 -- returns a font (Arial) of this height and weight, with the characters of the language. Asked for it again, fontManager returns the same
// one
HFONT __cdecl font_get(int language, int height, int weight)
{
    switch (language) {
    case LANGUAGE_JAPANESE:
        return fontManager->getFont(height, 0, 0, 0, weight, 0, 0, 0, SHIFTJIS_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1b8
    case LANGUAGE_KOREAN:
        return fontManager->getFont(height, 0, 0, 0, weight, 0, 0, 0, HANGUL_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1b8
    default:
        return fontManager->getFont(height, 0, 0, 0, weight, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, "Arial");   // 0x1005e1b8
    }
}
