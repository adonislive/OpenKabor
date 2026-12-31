#include "Text.h"

// 0x1000b990 -- sets the text color that a letter stands for; a letter without a color changes nothing
void __cdecl text_set_color(HDC dc, wchar_t code)
{
    switch (code) {
    case L'w':
        SetTextColor(dc, TEXTCOLOR_WHITE);
        break;
    case L'y':
        SetTextColor(dc, TEXTCOLOR_YELLOW);
        break;
    case L'o':
        SetTextColor(dc, TEXTCOLOR_BROWN);
        break;
    case L'r':
        SetTextColor(dc, TEXTCOLOR_RED);
        break;
    case L'g':
        SetTextColor(dc, TEXTCOLOR_GREEN);
        break;
    case L'b':
        SetTextColor(dc, TEXTCOLOR_BLUE);
        break;
    case L'x':
        SetTextColor(dc, TEXTCOLOR_TEAL);
        break;
    case L'k':
        SetTextColor(dc, TEXTCOLOR_BLACK);
        break;
    }
}
