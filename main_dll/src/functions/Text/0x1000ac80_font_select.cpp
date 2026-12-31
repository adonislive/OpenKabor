#include "Text.h"

// 0x1000ac80 -- chooses the font for drawing on dc, in the language of eqfecfg.cfg. font is a TEXTSIZE_ word or a height in pixels.
// Returns the height
int __cdecl font_select(HDC dc, int font, int weight)
{
    switch (font) {
    case TEXTSIZE_LARGE:
        font = 25;
        break;
    case TEXTSIZE_SMALL:
        font = 12;
        break;
    case TEXTSIZE_NORMAL:
        font = 14;
        break;
    case TEXTSIZE_BOLD:
        font = 20;
        break;
    case TEXTSIZE_SMALL_BOLD:
        font = 16;
        break;
    }
    SelectObject(dc, font_get(getConfigFileReader(true, "eqfecfg.cfg")->language, font, weight));
    return font;
}
