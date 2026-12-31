#include "CSpellGemWnd.h"
// 0x005a5fa0 CSpellGemWnd::SetSpellGemTint (Mac, MMOBUGS): the background tint and its ten fading steps (fadeBackground, FadeAlpha)
#pragma optimize("t", on)

void CSpellGemWnd::SetSpellGemTint(unsigned long color)   // 0x005a5fa0
{
    unsigned int red_byte = (color >> 16) & 0xFFu;
    unsigned char r11 = (unsigned char)(red_byte / 11);
    unsigned int green_byte = (color >> 8) & 0xFFu;
    unsigned char g11 = (unsigned char)(green_byte / 11);
    fadeBackground[0] = color;
    unsigned int blue = color & 0xFFu;
    unsigned int b11 = blue / 11;
    b11 &= 0xFF;
    FadeAlpha[0] = 0xFF;

    unsigned int step = ((unsigned int)r11 << 16) | ((unsigned int)g11 << 8) | b11;

    int op = 0xEA;
    int i = 1;
    do {
        fadeBackground[i] = fadeBackground[i - 1] - (int)step;
        FadeAlpha[i] = op;
        i++;
        op -= 0x15;
    } while (op > 0x18);
}
#pragma optimize("", on)
