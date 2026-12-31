// CSidlManager::CreateScreenPieceTemplateFromParamScreenPiece (0x0059ad90) -- a new template of the parameter's class
// (MMOBUGS EQClasses.h:3967 and Mac: CreateScreenPieceTemplateFromParamScreenPiece(const CParamScreenPiece*) const; each template's
// constructor takes its Mac-attested CParam class, and the class number is CXMLData::ClassIdx)
// a switch on param->ClassIdx: result = new T(param) for the parameter's template class (0 for any other class)
#pragma optimize("t", on)
#include "CStaticAnimationTemplate.h"
#include "CStaticTextTemplate.h"
#include "CStaticFrameTemplate.h"
#include "CStaticHeaderTemplate.h"
#include "CListboxTemplate.h"
#include "CButtonTemplate.h"
#include "CGaugeTemplate.h"
#include "CSpellGemTemplate.h"
#include "CInvSlotTemplate.h"
#include "CEditboxTemplate.h"
#include "CSliderTemplate.h"
#include "CLabelTemplate.h"
#include "CSTMLboxTemplate.h"
#include "CPageTemplate.h"
#include "CTabBoxTemplate.h"
#include "CScreenTemplate.h"
#include "CComboboxTemplate.h"
#include "CParamStaticAnimation.h"
#include "CParamStaticText.h"
#include "CParamStaticFrame.h"
#include "CParamStaticHeader.h"
#include "CParamListbox.h"
#include "CParamButton.h"
#include "CParamGauge.h"
#include "CParamSpellGem.h"
#include "CParamInvSlot.h"
#include "CParamEditbox.h"
#include "CParamSlider.h"
#include "CParamLabel.h"
#include "CParamSTMLbox.h"
#include "CParamCombobox.h"
#include "CParamPage.h"
#include "CParamTabBox.h"
#include "CParamScreen.h"
#include "CSidlManager.h"
CScreenPieceTemplate* CSidlManager::CreateScreenPieceTemplateFromParamScreenPiece(const CParamScreenPiece* param) const   // 0x0059ad90
{
    void* result = 0;
    switch (param->ClassIdx) {
    case 0x10: result = new CStaticAnimationTemplate((CParamStaticAnimation*)param); break;
    case 0x11: result = new CStaticTextTemplate((CParamStaticText*)param); break;
    case 0x12: result = new CStaticFrameTemplate((CParamStaticFrame*)param); break;
    case 0x13: result = new CStaticHeaderTemplate((CParamStaticHeader*)param); break;
    case 0x16: result = new CListboxTemplate((CParamListbox*)param); break;
    case 0x17: result = new CButtonTemplate((CParamButton*)param); break;
    case 0x18: result = new CGaugeTemplate((CParamGauge*)param); break;
    case 0x19: result = new CSpellGemTemplate((CParamSpellGem*)param); break;
    case 0x1a: result = new CInvSlotTemplate((CParamInvSlot*)param); break;
    case 0x1b: result = new CEditboxTemplate((CParamEditbox*)param); break;
    case 0x1c: result = new CSliderTemplate((CParamSlider*)param); break;
    case 0x1d: result = new CLabelTemplate((CParamLabel*)param); break;
    case 0x1e: result = new CSTMLboxTemplate((CParamSTMLbox*)param); break;
    case 0x1f: result = new CComboboxTemplate((CParamCombobox*)param); break;
    case 0x20: result = new CPageTemplate((CParamPage*)param); break;
    case 0x21: result = new CTabBoxTemplate((CParamTabBox*)param); break;
    case 0x22: result = new CScreenTemplate((CParamScreen*)param); break;
    }
    return (CScreenPieceTemplate*)result;
}
#pragma optimize("", on)
