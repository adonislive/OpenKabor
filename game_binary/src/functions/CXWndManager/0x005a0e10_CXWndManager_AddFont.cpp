// 0x005a0e10 CXWndManager::AddFont (Mac, MMOBUGS EQClasses.h:5089 int AddFont(CTextureFont*)): the font's index in the font list, adding
// it at the end if it is not there; -1 for no font

#pragma optimize("t", on)

#include "CXWndManager.h"



int CXWndManager::AddFont(CTextureFont* font)   // 0x005a0e10
{
    if (font == 0)
        return -1;

    for (int i = 0; i < Fonts.count; i++) {
        if (Fonts[i] == font)
            return i;
    }

    Fonts.Add(font);
    return Fonts.count - 1;
}

#pragma optimize("", on)
