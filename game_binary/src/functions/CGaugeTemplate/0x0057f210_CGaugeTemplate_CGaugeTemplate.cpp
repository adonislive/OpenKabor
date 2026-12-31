#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x0057f210 CGaugeTemplate::CGaugeTemplate (Mac CGaugeTemplate(CParamGauge*))
// Source shape: GaugeDrawTemplate assigned from GetGaugeDrawTemplateFromParamGaugeDrawTemplate 0x005973a0's by-value return;
// CGaugeDrawTemplate's compiler-generated operator= does CXStr::operator= 0x00576140 for Name and copies the six pointers,
// and the returned temporary's dtor registers after the call 0x005973a0 (state 2 written just before the
// CXStr::operator= 0x00576140 call).
#pragma optimize("t", on)


#include "CGaugeTemplate.h"
#include "CParamGauge.h"   // the parameter's class


#include "CSidlManager.h"   // 0x005971f0: the definer's static CSidlManager::GetD3DCOLOR (was extern "C" int g_0x005971f0(int* p))

// 0x0057f210
CGaugeTemplate::CGaugeTemplate(CParamGauge* xmlData)
    : CControlTemplate(xmlData)
{
    ArrayClass2<int>* arr = &RuntimeTypes;   // the append of the type id 0x18
    int oldSize = arr->Count;
    if (oldSize >= 0) {
        arr->Assure(oldSize + 1);   // 0x005706f0
        if (arr->Valid) {
            arr->Count = oldSize + 1;
        }
        if (arr->Valid) {
            int shift = arr->PageShift;
            int late = oldSize;
            arr->Pages[late >> shift][arr->PageMask & late] = 0x18;
        }
    }

    if (xmlData) {
        GaugeDrawTemplate = g_pSidlManager->GetGaugeDrawTemplateFromParamGaugeDrawTemplate(xmlData->GaugeDrawTemplate);   // 0x00809dbc; 0x005973a0 (CParamGauge +0xE8: XML GaugeDrawTemplate)

        EQType = xmlData->EQType;                                                   // +0x120 XML EQType
        FillTint = CSidlManager::GetD3DCOLOR(xmlData->FillTint);   // 0x005971f0 (+0x124 XML FillTint)
        DrawLinesFill = xmlData->DrawLinesFill;                         // XML DrawLinesFill
        LinesFillTint = CSidlManager::GetD3DCOLOR(xmlData->LinesFillTint);   // 0x005971f0 (XML LinesFillTint)
        TextOffsetX = xmlData->TextOffsetX;
        TextOffsetY = xmlData->TextOffsetY;
        GaugeOffsetX = xmlData->GaugeOffsetX;
        GaugeOffsetY = xmlData->GaugeOffsetY;
    }
}
