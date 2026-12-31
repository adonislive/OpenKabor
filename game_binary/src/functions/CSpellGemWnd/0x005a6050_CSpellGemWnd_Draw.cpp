#include "CSpellGemWnd.h"
// 0x005a6050 CSpellGemWnd::Draw (Mac, MMOBUGS): the holder, the background tinted by state, the spell icon at its offsets, the highlight
extern "C" char g_0x0062ffe0[];
void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00
#pragma optimize("t", on)
#include "CXWnd.h"
#include "CXStr.h"
#include "CTextureAnimation.h"
struct CTextureAnimation_dbt : CTextureAnimation {   // left on purpose: the real class's CellWidth / CellHeight read through member accessors, which keep eqgame's code (measured: plain reads change the code, 832 -> 768 B)
    int GetWidth() { return CellWidth; }
    int GetHeight() { return CellHeight; }
};
int CSpellGemWnd::Draw()   // 0x005a6050
{
    int drawResult;
    int returnValue = -1;
    CXRect rect = GetClientRect();
    CXRect clipRect = GetClientClipRect(); // 0x00574c10
    CXStr unused;
    if (spellicon < 0) {
        CTextureAnimation* tex = GemTemplate.Holder;
        if (!tex) goto success;
        drawResult = tex->Draw(rect, clipRect, -1, 0xff000000);   // 0x00596140
        if (drawResult < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SpellGemWnd.cpp", 0x96); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062b580
    } else {
        unsigned int btnColor = (unsigned int)fadeBackground[gemTintStage];
        unsigned int tintedColor = btnColor + 0x202020;
        if ((CTextureAnimation*)GemTemplate.Background) {
            if (BrightnessBoost) { drawResult = GemTemplate.Background->Draw(rect, clipRect, -1, 0xff000000); }   // 0x00596140
            else if (IsMouseOver) { drawResult = GemTemplate.Background->Draw(rect, clipRect, (int)tintedColor, 0xff000000); }   // 0x00596140
            else { drawResult = GemTemplate.Background->Draw(rect, clipRect, (int)btnColor, 0xff000000); }   // 0x00596140
            if (drawResult < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SpellGemWnd.cpp", 0xb0); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062b580
        }
        if (textureIcon) {
            int destX = spellIconOffsetX + rect.left;
            int destXEnd = destX + ((CTextureAnimation_dbt*)textureIcon)->GetWidth();
            int destY = spellIconOffsetY + rect.top;
            int destYEnd = destY + ((CTextureAnimation_dbt*)textureIcon)->GetHeight();
            if (gemTintStage == 0) {
                drawResult = textureIcon->Draw(CXRect(destX, destY, destXEnd, destYEnd), clipRect, -1, 0xff000000);   // 0x00596140
            } else {
                unsigned int alphaColor = ((unsigned int)FadeAlpha[gemTintStage] << 24) | 0xffffff;
                drawResult = textureIcon->Draw(CXRect(destX, destY, destXEnd, destYEnd), clipRect, (int)alphaColor, 0xff000000);   // 0x00596140
            }
            if (drawResult < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SpellGemWnd.cpp", 0xc9); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062b580
        }
        if ((CTextureAnimation*)GemTemplate.Highlight) {
            drawResult = GemTemplate.Highlight->Draw(rect, clipRect, -1, 0xff000000);   // 0x00596140
            if (drawResult < 0) { TRACE_MESSAGE("%s at: %s, %d\n", g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SpellGemWnd.cpp", 0xd1); goto end; }   // 0x005a8e00; 0x0062a790; 0x0062b580
        }
    }
success:
    returnValue = 0;
end:
    return returnValue;
}
#pragma optimize("", on)
