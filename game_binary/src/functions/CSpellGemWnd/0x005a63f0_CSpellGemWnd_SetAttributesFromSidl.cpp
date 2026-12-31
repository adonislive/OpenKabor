#include "CSpellGemWnd.h"
// 0x005a63f0 CSpellGemWnd::SetAttributesFromSidl (Mac, MMOBUGS)
// CXWnd::SetAttributesFromSidl(p); if p->ClassIdx == 0x19: the text (p->Text), the three SpellGemDrawTemplate animations
//   (FindAnimation) and SpellIconOffsetX / Y, all from CParamSpellGem


#include "CXStr.h"
#include "CParamSpellGem.h"   // the parameter's class
#include "CSidlManager.h"



#pragma optimize("t", on)
void CSpellGemWnd::SetAttributesFromSidl(CParamScreenPiece* piece)   // 0x005a63f0
{
    CXWnd::SetAttributesFromSidl(piece); // 0x00574f60
    if (((CParamSpellGem*)piece)->ClassIdx == 0x19) {
        ((CXStr*)(((char*)&Text)))->operator=(*(CXStr*)(&((CParamSpellGem*)piece)->Text)); // 0x00576140
        GemTemplate.Background = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamSpellGem*)piece)->SpellGemDrawTemplate.Background)); // 0x00809dbc; 0x0059b270
        GemTemplate.Holder = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamSpellGem*)piece)->SpellGemDrawTemplate.Holder)); // 0x00809dbc; 0x0059b270
        GemTemplate.Highlight = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamSpellGem*)piece)->SpellGemDrawTemplate.Highlight)); // 0x00809dbc; 0x0059b270
        spellIconOffsetX = ((CParamSpellGem*)piece)->SpellIconOffsetX;
        spellIconOffsetY = ((CParamSpellGem*)piece)->SpellIconOffsetY;
    }
}
#pragma optimize("", on)
