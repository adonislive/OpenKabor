#include "Text.h"

// 0x1000ba80 -- returns the letter that stands for a color, or a space when the color has none
wchar_t __cdecl text_get_color_code(COLORREF color)
{
    switch (color) {
    case TEXTCOLOR_WHITE:
        return L'w';
    case TEXTCOLOR_YELLOW:
        return L'y';
    case TEXTCOLOR_BROWN:
        return L'o';
    case TEXTCOLOR_RED:
        return L'r';
    case TEXTCOLOR_GREEN:
        return L'g';
    case TEXTCOLOR_BLUE:
        return L'b';
    case TEXTCOLOR_TEAL:
        return L'x';
    case TEXTCOLOR_BLACK:
        return L'k';
    }
    return L' ';
}
