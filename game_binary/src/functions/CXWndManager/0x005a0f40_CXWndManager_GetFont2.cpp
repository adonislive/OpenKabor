#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005a0f40 CXWndManager::GetFont (Mac, MMOBUGS EQClasses.h:5081 CTextureFont* GetFont(CXStr); our earlier name: FindFontByName): the
// first font in the font list with that name (GetName 0x005a4940); 0 if none

extern "C" int g_ctx_pad_CXWndManager_GetFont2(int a, int b) { return a * b + 1; }   // 0x005a0f40; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("t", on)


#include "CTextureFont.h"


#include "CXWndManager.h"

CTextureFont* CXWndManager::GetFont(CXStr fontName)   // 0x005a0f40
{
    for (int i = 0; i < Fonts.count; i++) {
        CTextureFont* font = Fonts[i];
        if (font->GetName() == fontName)   // 0x005a4940
            return font;
    }
    return 0;
}
#pragma optimize("", on)
