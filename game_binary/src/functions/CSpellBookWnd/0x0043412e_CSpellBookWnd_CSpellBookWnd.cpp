#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSidlManager.h"
// 0x0043412e CSpellBookWnd_CSpellBookWnd
// Twin: CAlarmWnd_CAlarmWnd (337B), CBuffWindow_CBuffWindow (392B), CItemDisplayWnd_CItemDisplayWnd (439B)


extern "C" int strings_ASpellIcons;  // "A_SpellIcons"; 0x005fb6f4

#include "CXStr.h"

#include "CTextureAnimation.h"


#include "CSidlScreenWnd.h"
#include "CSpellBookWnd.h"
#include "CButtonWnd.h"
#include "CControlTemplate.h"

// 0x0043412e CSpellBookWnd::CSpellBookWnd
CSpellBookWnd::CSpellBookWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("SpellBookWnd"))   // 0x005fe698
{
    MemorizingSpellIndex = -1;
    ScribeIndex = -1;
    Activated = 0;
    SpellBookIndex = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        CTextureAnimation* anim_icons = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr((const char*)&strings_ASpellIcons)));   // 0x00809dbc; 0x005fb6f4
        AnimBase = (CTextureAnimation*)g_pSidlManager->FindAnimation(CXStr("A_SpellBookSlot"));   // 0x00809dbc; 0x005fe688
        for (int i = 0; i < 16; i++) {
            char buf[0x100];
            sprintf(buf, "SBW_Spell%d", i);  // 0x005c5f6c; 0x005fe67c
            Spell[i] = (CButtonWnd*)GetChildItem(CXStr(buf));
            TextureAnim[i] = new CTextureAnimation();
            *TextureAnim[i] = *anim_icons;
            if (Spell[i]) {
                Spell[i]->ButtonTemplate.NormalDecal = TextureAnim[i];
            }
            sprintf(buf, "SBW_SpellName%d", i);  // 0x005c5f6c; 0x005fe66c
            SpellName[i] = (CStaticTextTemplate*)GetSidlPiece(CXStr(buf));
        }
        PageDownButton = (CButtonWnd*)GetChildItem(CXStr("SBW_PageDown_Button"));   // 0x005fe658
        PageUpButton = (CButtonWnd*)GetChildItem(CXStr("SBW_PageUp_Button"));   // 0x005fe644
        MemPage0Button = (CButtonWnd*)GetChildItem(CXStr("SBW_MemPage0_Button"));   // 0x005fe630
        MemPage1Button = (CButtonWnd*)GetChildItem(CXStr("SBW_MemPage1_Button"));   // 0x005fe61c
        DoneButton = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // 0x005fb2f0
        LeftPageNumber = (CStaticTextTemplate*)GetSidlPiece(CXStr("SBW_LeftPageNum"));   // 0x005fe60c
        RightPageNumber = (CStaticTextTemplate*)GetSidlPiece(CXStr("SBW_RightPageNum"));   // 0x005fe5f8
    }
}
