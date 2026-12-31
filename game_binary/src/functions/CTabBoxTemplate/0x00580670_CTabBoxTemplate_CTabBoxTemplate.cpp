#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x00580670 CTabBoxTemplate::CTabBoxTemplate
// (on the real classes -- was local copies of CScreenPieceTemplate, CControlTemplate, CTabBoxTemplate and
// CSidlManager, with the views ArrayClass2_uitv (this + 4), ItemArray_uitv (Pages), XmlData_uitv (the CParamTabBox) and
// the stand-in Mgr_uitv). Same shape as the CPageTemplate ctor 0x00580390.

#pragma optimize("t", on)
#include "CXStr.h"
#include "CTabBoxTemplate.h"
#include "CParamTabBox.h"
#include "CSidlManager.h"

// 0x00580670
CTabBoxTemplate::CTabBoxTemplate(CParamTabBox* initParams) : CControlTemplate(initParams)
{
    // (the compiler stores the vtable here -- 0x5eacf8)

    ArrayClass2<int>* types = &RuntimeTypes;
    int idx = types->Count;
    if (idx >= 0) {
        types->Assure(idx + 1);   // 0x005706f0
        if (types->Valid) {
            types->Count = idx + 1;
        }
        if (types->Valid) {
            types->Pages[idx >> types->PageShift][idx & types->PageMask] = 0x21;   // this class's id
        }
    }

    if (initParams != 0) {
        int i = 0;
        if (initParams->Pages.Count > 0) {
            do {
                Pages.Add(g_pSidlManager->FindScreenPieceTemplate(initParams->Pages.Pages[i >> initParams->Pages.PageShift][initParams->Pages.PageMask & i]));   // 0x00809dbc; 0x0059b3f0
                i++;
            } while (i < initParams->Pages.Count);
        }
        TabBorderTemplate = g_pSidlManager->FindFrameDraw(initParams->TabBorderTemplate);    // 0x00809dbc; 0x0059b320
        PageBorderTemplate = g_pSidlManager->FindFrameDraw(initParams->PageBorderTemplate);   // 0x00809dbc; 0x0059b320
    }
}
