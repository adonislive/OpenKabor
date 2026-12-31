#include "Login.h"
#include "TextStyles.h"

// 0x10021df0 -- draws the next line of the credits into creditsLineImage; <y> in front makes it yellow. After the last line 24 empty ones follow
void __cdecl drawNextCreditLine()
{
    int color = TEXTCOLOR_WHITE;
    char *to;

    surface_fillcolor(creditsLineImage, 0xff00ff);   // 0x1007fb18  magenta, which UIBLIT_TRANSPARENT leaves out
    if (*creditsNext == 0) {   // 0x1007fb20
        creditsLinesLeft = 0x18;   // 0x100585d8
        return;
    }
    if (*creditsNext == '\n') {   // 0x1007fb20
        creditsNext++;   // 0x1007fb20
        return;
    }
    if (*creditsNext == '<' && creditsNext[2] == '>') {   // 0x1007fb20
        if (creditsNext[1] == 'y')   // 0x1007fb20
            color = TEXTCOLOR_YELLOW;
        creditsNext += 3;   // 0x1007fb20
    }
    to = creditsLine;   // 0x1007f718
    while (*creditsNext != '\n' && *creditsNext != 0)   // 0x1007fb20
        *to++ = *creditsNext++;   // 0x1007fb20
    *to = 0;
    if (*creditsNext == '\n')   // 0x1007fb20
        creditsNext++;   // 0x1007fb20
    text_draw_centered(creditsLineImage, 0xfa, 0, color, IncommingConvert(creditsLine), TEXTSIZE_BOLD, FW_SEMIBOLD);   // 0x1007fb18, 0x1007f718
}
