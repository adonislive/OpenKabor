// 0x00538eaa CXWndManager::GetFont
#include "CXWndManager.h"
#pragma optimize("s", on)
CTextureFont* CXWndManager::GetFont(int fontIndex)   // 0x00538eaa
{
    return Fonts[fontIndex];   // past the ends (or with no array), the first font
}
#pragma optimize("", on)
