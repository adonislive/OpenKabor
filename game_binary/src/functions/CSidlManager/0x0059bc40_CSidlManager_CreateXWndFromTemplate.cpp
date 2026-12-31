#include "CSidlScreenWnd.h"
#include "CComboWnd.h"
// 0x0059bc40 CSidlManager::CreateXWndFromTemplate (Mac, MMOBUGS EQClasses.h:3981 CreateXWndFromTemplate(CXWnd*, CControlTemplate*)):
// the window a control template describes, by the template's class: a check box or button, gauge, spell gem, inventory slot, screen
// (its children made: CreateChildren 0x0056f4f0), page, list box (its columns), edit box, slider, label, STML window, combo box (its
// choices) or tab box, made with the parent and the template's id and rectangle; then the template's draw template and font are set
// and it is shown (Show 0x00572310). 0 for no template, or one that is not a control (IsType 0x0057ded0)
// Source shape: compiled with /Oy off (the pragma below), as eqgame's EBP frame has it

#include "Interlocked.h"

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXStr.h"
#include "CListWnd.h"

#include "CXPoint.h"   // the CButtonWnd 0x00594930 / CCheckBoxWnd 0x005c3040 ctor arguments
#include "CXSize.h"
#include "CButtonWnd.h"
#include "CCheckBoxWnd.h"
#include "CGaugeWnd.h"
#include "CSpellGemWnd.h"
#include "CInvSlotWnd.h"
#include "CPageWnd.h"
#include "CEditWnd.h"
#include "CSliderWnd.h"
#include "CLabel.h"
#include "CStmlWnd.h"
#include "CTabWnd.h"
#include "CSidlManager.h"
#include "ArrayClass2.h"
#include "CControlTemplate.h"
#include "CButtonTemplate.h"
#include "CGaugeTemplate.h"
#include "CSpellGemTemplate.h"
#include "CInvSlotTemplate.h"
#include "CListboxTemplate.h"
#include "CEditboxTemplate.h"
#include "CLabelTemplate.h"
#include "CComboboxTemplate.h"
class CSliderTemplate;
class CTabBoxTemplate;
class CPageTemplate;

// The template's class id: the last entry of its RuntimeTypes (as GetScreenPieceEnum reads it)
#define TYPE_IS(K) (tmpl->RuntimeTypes.Count > 0 && \
    tmpl->RuntimeTypes.Pages[(tmpl->RuntimeTypes.Count - 1) >> tmpl->RuntimeTypes.PageShift][(unsigned int)tmpl->RuntimeTypes.PageMask & (tmpl->RuntimeTypes.Count - 1)] == (K))

extern "C" int g_ctx_pad_CSidlManager_CreateXWndFromTemplate(int a, int b) { return a * b + 1; }   // 0x0059bc40; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("t", on)
#pragma optimize("y", off)
#include "CXWnd.h"
#include "CTAFrameDraw.h"   // GetAnimation 0x0059cb20
CXWnd* CSidlManager::CreateXWndFromTemplate(CXWnd* parent, CControlTemplate* controlTemplate)   // 0x0059bc40
{
    CControlTemplate* tmpl = controlTemplate;
    if (tmpl == 0)
        return 0;
    if (!tmpl->IsType(0x14))   // 0x0057ded0: a control
        return 0;

    CXRect rect = tmpl->Rect;
    int m24 = tmpl->XMLIndex;   // the window id
    CXWnd* result = 0;
    CXWnd* w;

    if (TYPE_IS(0x17)) {
        CButtonTemplate* bt = (CButtonTemplate*)tmpl;
        if (bt->Style_Checkbox != 0 || (bt->RadioGroup.rep != 0 && ((int*)bt->RadioGroup.rep)[2] != 0)) {   // a check box, or a non-empty RadioGroup
            w = new CCheckBoxWnd(parent, (unsigned int)m24, rect, bt->DecalOffset, bt->DecalSize,
                bt->ButtonDrawTemplate.Normal, bt->ButtonDrawTemplate.Pressed, bt->ButtonDrawTemplate.Flyby, bt->ButtonDrawTemplate.Disabled, bt->ButtonDrawTemplate.PressedFlyby, bt->ButtonDrawTemplate.NormalDecal,
                bt->ButtonDrawTemplate.PressedDecal, bt->ButtonDrawTemplate.FlybyDecal, bt->ButtonDrawTemplate.DisabledDecal, bt->ButtonDrawTemplate.PressedFlybyDecal);
            if (bt->RadioGroup.rep != 0 && ((int*)bt->RadioGroup.rep)[2] != 0 && parent != 0 && parent->IsType(0xe)) { // 0x00571300
                ((CSidlScreenWnd*)(parent))->AddButtonToRadioGroup(bt->RadioGroup, (CButtonWnd*)(w));   // 0x0056f150
            }
        } else {
            w = new CButtonWnd(parent, (unsigned int)m24, rect, bt->DecalOffset, bt->DecalSize,
                bt->ButtonDrawTemplate.Normal, bt->ButtonDrawTemplate.Pressed, bt->ButtonDrawTemplate.Flyby, bt->ButtonDrawTemplate.Disabled, bt->ButtonDrawTemplate.PressedFlyby, bt->ButtonDrawTemplate.NormalDecal,
                bt->ButtonDrawTemplate.PressedDecal, bt->ButtonDrawTemplate.FlybyDecal, bt->ButtonDrawTemplate.DisabledDecal, bt->ButtonDrawTemplate.PressedFlybyDecal);
        }
        if (w != 0) {
            w->WindowStyleFlags |= 0x40400;
            w->Show(1, 1); // 0x00572310
            w->SetWindowTextA(bt->ButtonText);   // slot 59
            w->SetXMLTooltip(tmpl->TooltipReference);
            result = w;
        }
    }
    if (TYPE_IS(0x18)) {
        CGaugeTemplate* gt = (CGaugeTemplate*)tmpl;
        w = new CGaugeWnd(parent, (unsigned int)m24, rect, gt->GaugeDrawTemplate.Background, gt->GaugeDrawTemplate.Fill,
            gt->GaugeDrawTemplate.Lines, gt->GaugeDrawTemplate.LinesFill, gt->GaugeDrawTemplate.EndCapLeft, gt->GaugeDrawTemplate.EndCapRight, gt->EQType, gt->FillTint, gt->LinesFillTint, *(bool*)&gt->DrawLinesFill,
            gt->TextOffsetX, gt->TextOffsetY, gt->GaugeOffsetX, gt->GaugeOffsetY);
        if (w != 0) {
            w->WindowStyleFlags |= 0x400;
            w->Show(1, 1); // 0x00572310
            w->SetWindowTextA(tmpl->Text);
            w->SetXMLTooltip(tmpl->TooltipReference);
            result = w;
        }
    }
    if (TYPE_IS(0x19)) {
        CSpellGemTemplate* st = (CSpellGemTemplate*)tmpl;
        w = new CSpellGemWnd(parent, (unsigned int)m24, rect, st->SpellGemDrawTemplate.Background, st->SpellGemDrawTemplate.Holder, st->SpellGemDrawTemplate.Highlight, st->SpellIconOffsetX, st->SpellIconOffsetY, 0);   // 0x005a5be0
        if (w != 0) {
            w->WindowStyleFlags |= 0x400;
            w->Show(1, 1); // 0x00572310
            w->SetWindowTextA(tmpl->Text);
            w->SetXMLTooltip(tmpl->TooltipReference);
            result = w;
        }
    }
    if (TYPE_IS(0x1a)) {
        CInvSlotTemplate* it = (CInvSlotTemplate*)tmpl;
        w = new CInvSlotWnd(parent, (unsigned int)m24, rect, it->Background, it->EQType, it->ItemOffsetX, it->ItemOffsetY);
        if (w != 0) {
            w->WindowStyleFlags |= 0x400;
            w->Show(1, 1); // 0x00572310
            result = w;
        }
    }
    if (TYPE_IS(0x22)) {
        result = new CSidlScreenWnd(parent, (unsigned int)m24, rect, tmpl->Item);   // 0x0056e0e0 the CXRect-form ctor
        result->Show(1, 1); // 0x00572310
        ((CSidlScreenWnd*)(result))->CreateChildren(); // 0x0056f4f0
        result->SetWindowTextA(tmpl->Text);
        result->SetXMLTooltip(tmpl->TooltipReference);
        result->WindowStyleFlags |= tmpl->Style;
    }
    if (TYPE_IS(0x20)) {
        result = new CPageWnd(parent, m24, rect, tmpl->Item, (CPageTemplate*)tmpl);
        result->Show(0, 1); // 0x00572310
        ((CSidlScreenWnd*)(result))->CreateChildren(); // 0x0056f4f0
        result->WindowStyleFlags |= tmpl->Style;
    }
    if (TYPE_IS(0x16)) {
        CListboxTemplate* lt = (CListboxTemplate*)tmpl;
        CListWnd* lw = new CListWnd(parent, m24, rect);   // 0x00578a60
        int n = 0;
        if (lt->Columns.count > n) lw->WindowStyleFlags |= 0x200000;
        n = 0;
        while (n < lt->Columns.count) {
            CListboxColumnTemplate* col = &lt->Columns[n];
            CTAFrameDraw* t = col->Header;
            if (t)
                lw->AddColumn(col->Heading, t->GetAnimation(0xc),   // 0x0057a070; 0x0059cb20: the header frame's piece 12
                    col->Width, 0, 3, 0, 0);
            else
                lw->AddColumn(col->Heading, 0, col->Width, 0, 3, 0, 0);
            n++;
        }
        lw->Show(1, 1); // 0x00572310
        if (lt->OwnerDraw) lw->OwnerDraw = 1;
        int f60 = tmpl->Style;
        lw->WindowStyleFlags |= f60 | 0x10000;
        result = lw;
    }
    if (TYPE_IS(0x1b)) {
        result = new CEditWnd(parent, (unsigned int)m24, rect, 0);
        result->Show(1, 1); // 0x00572310
        result->WindowStyleFlags |= tmpl->Style;
        if (((CEditboxTemplate*)tmpl)->Style_Multiline != 0) result->WindowStyleFlags |= 0x10000;
    }
    if (TYPE_IS(0x1c)) {
        result = new CSliderWnd(parent, (unsigned int)m24, rect, (CSliderTemplate*)tmpl);
        result->Show(1, 1); // 0x00572310
        int f60c = tmpl->Style; result->WindowStyleFlags |= f60c;
        result->SetXMLTooltip(tmpl->TooltipReference);
    }
    if (TYPE_IS(0x1d)) {
        CLabelTemplate* lb = (CLabelTemplate*)tmpl;
        result = new CLabel(parent, m24, rect, lb->EQType);   // 0x005a80c0
        result->SetWindowTextA(tmpl->Text);
        result->SetXMLTooltip(tmpl->TooltipReference);
        ((CLabel*)result)->SetNoWrap(lb->NoWrap);
        ((CLabel*)result)->SetAlignRight(lb->AlignRight);
        ((CLabel*)result)->SetAlignCenter(lb->AlignCenter);
        result->Show(1, 1); // 0x00572310
        result->WindowStyleFlags |= tmpl->Style;
    }
    if (TYPE_IS(0x1e)) {
        result = new CStmlWnd(parent, (unsigned int)m24, rect);
        result->Show(1, 1); // 0x00572310
        result->SetXMLTooltip(tmpl->TooltipReference);
        int f60e = tmpl->Style; result->WindowStyleFlags |= f60e;
    }
    if (TYPE_IS(0x1f)) {
        CComboboxTemplate* ct = (CComboboxTemplate*)tmpl;
        CComboWnd* cw = new CComboWnd(parent, (unsigned int)m24, rect, ct->ListHeight,
            ct->Button, (CListWnd*)0);
        w = cw;
        int i = 0;
        while (i < ct->Choices.Count) {
            CXStr* v = &ct->Choices.GetElementRefIdx(i);
            cw->InsertChoice(*v); // 0x005a1750
            i++;
        }
        w->Show(1, 1); // 0x00572310
        w->SetXMLTooltip(tmpl->TooltipReference);
        w->WindowStyleFlags |= tmpl->Style;
        result = w;
    }
    if (TYPE_IS(0x21)) {
        result = new CTabWnd(parent, (unsigned int)m24, rect, (CTabBoxTemplate*)tmpl);
        result->Show(1, 1); // 0x00572310
        result->WindowStyleFlags |= tmpl->Style;
    }

    if (result != 0) {
        if (tmpl->DrawTemplate != 0) result->SetDrawTemplate(tmpl->DrawTemplate);   // slot 58
        result->WindowStyleFlags |= tmpl->Style;
        char b33 = tmpl->BottomAnchorToTop;
        int  t3c = tmpl->BottomAnchorOffset;
        char b35 = tmpl->RightAnchorToLeft;
        int  t44 = tmpl->RightAnchorOffset;
        char b32 = tmpl->TopAnchorToTop;
        int  t38 = tmpl->TopAnchorOffset;
        char b34 = tmpl->LeftAnchorToLeft;
        int  t40 = tmpl->LeftAnchorOffset;
        unsigned long* fp = &result->WindowStyleFlags;
        result->LeftAnchorOffset = t40;
        result->TopAnchorOffset = t38;
        result->RightAnchorOffset = t44;
        result->BottomAnchorOffset = t3c;
        result->LeftAnchorToLeft = b34;
        result->TopAnchorToTop = b32;
        result->RightAnchorToLeft = b35;
        result->BottomAnchorToTop = b33;
        if ((*fp & 0x80) != 0)
            result->ClipToParent = 1;
        result->TextColor = tmpl->TextColor;
        result->SetXMLTooltip(tmpl->TooltipReference);
        int idx = tmpl->Font;
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        CTextureFont** pv = &mgr->Fonts[idx];   // the template's font (past the ends, the first)
        unsigned char* visible = &result->IsVisible;
        result->FontPointer = *pv;
        result->Show(*visible, 1); // 0x00572310
    }
    return result;
}
#pragma optimize("", on)
