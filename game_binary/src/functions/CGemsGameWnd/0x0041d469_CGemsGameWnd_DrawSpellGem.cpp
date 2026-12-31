#include "CGemsGameWnd.h"

// 0x0041d469 CGemsGameWnd_DrawSpellGem - v3
// Mac (__ZNK12CGemsGameWnd12DrawSpellGemEi6CXRectib), PPC (DrawSpellGem__12CGemsGameWndCFi6CXRectib) and MMOBUGS's list
// (EQClasses.h:1994; all three const, with bool last); ours: DrawGemSprite. It draws a gem's background frame (brighter when
// highlighted), its icon tinted by the colour index, and the highlight frame. Caller: PostDraw 0x0041d57c (three calls).
// Defeating tail merge: duplicate Draw calls in if/else
#pragma optimize("y", off)

#include "CXWnd.h"
#include "CTextureAnimation.h"



void CGemsGameWnd::DrawSpellGem(int cellIndex, CXRect rect, int colorIndex, bool isHighlighted)   // 0x0041d469 (bool: Mac, PPC, MMOBUGS's list; ours was char)
{
    CXRect clipRect = GetClientClipRect(); // 0x00574c10
    GemAnim->SetCurCell(cellIndex); // 0x00596430

    if (BgFrameAnim) {
        if (isHighlighted)
            BgFrameAnim->Draw(*(CXRect*)&((*(CXRect*)&rect)), *(CXRect*)&(clipRect), ColorBg[colorIndex] + 0x202020, 0xff000000); // 0x00596140
        else
            BgFrameAnim->Draw(*(CXRect*)&((*(CXRect*)&rect)), *(CXRect*)&(clipRect), ColorBg[colorIndex], 0xff000000); // 0x00596140
    }

    CTextureAnimation* gem = GemAnim;
    if (gem) {
        CXRect destRect;
        destRect.left = GemOffsetX + (*(CXRect*)&rect).left;
        destRect.top = GemOffsetY + (*(CXRect*)&rect).top;
        destRect.right = gem->CellWidth + destRect.left;
        destRect.bottom = gem->CellHeight + destRect.top;
        if (colorIndex == 0)
            gem->Draw(*(CXRect*)&(destRect), *(CXRect*)&(clipRect), -1, 0xff000000); // 0x00596140
        else
            gem->Draw(*(CXRect*)&(destRect), *(CXRect*)&(clipRect), (ColorAlpha[colorIndex] << 24) | 0xffffff, 0xff000000); // 0x00596140
    }

    if (HighlightAnim) {
        HighlightAnim->Draw(*(CXRect*)&((*(CXRect*)&rect)), *(CXRect*)&(clipRect), -1, 0xff000000); // 0x00596140
    }
}
#pragma optimize("", on)
