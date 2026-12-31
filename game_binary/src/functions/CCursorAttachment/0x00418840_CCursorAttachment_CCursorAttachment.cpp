#include "CCursorAttachment.h"
#include "CSpellGemWnd.h"
// (placement): CCursorAttachment is this file's own class below (CCursorAttachment.h's class has no ctor / dtor yet), so that header is not included
// 0x00418840 CCursorAttachment_CCursorAttachment


#include "CXStr.h"

#include "CSidlScreenWnd.h"

#include "CXWnd.h"
#include "CTextureAnimation.h"
#include "CControlTemplate.h"
#include "CStaticAnimationTemplate.h"


struct CursorObj_CCA {
    int* vptr;
    int type;
    CursorObj_CCA(int t) {
        type = t;
        vptr = (int*)0x5e4c40;   // ??_7CTextureFont@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable
    }
};


// 0x00418840 CCursorAttachment::CCursorAttachment
CCursorAttachment::CCursorAttachment(int* parent)   // 0x00418840
    : CSidlScreenWnd((CXWnd*)parent, CXStr("CursorAttachment"))   // 0x005fcbdc
{
    Activated = 0;
    Init(); // 0x00418aac
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        Anim = (CStaticAnimationTemplate*)GetSidlPiece(CXStr("CA_Anim"));   // 0x005fcbd4
        if (Anim) {
            Anim->Animation = new CTextureAnimation();
        }
        Anim2 = (CStaticAnimationTemplate*)GetSidlPiece(CXStr("CA_Anim2"));   // 0x005fcbc8
        if (Anim2) {
            Anim2->Animation = new CTextureAnimation();
        }
        SpellGem = (CSpellGemWnd*)GetChildItem(CXStr("CA_SpellGem"));   // 0x005fcbbc
        if (SpellGem) {
            SpellGem->Show(0, 0); // 0x00572310
        }
        SetZLayer(0x12c);
        QuantityFont = (CTextureFont*)(new CursorObj_CCA(1));
        ButtonFont = (CTextureFont*)(new CursorObj_CCA(2));
        ButtonText.~CXStr();
    }
}
