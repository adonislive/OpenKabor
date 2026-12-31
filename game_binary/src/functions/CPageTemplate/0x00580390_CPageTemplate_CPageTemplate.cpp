#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x00580390 CPageTemplate::CPageTemplate
// (on the real classes -- was local copies of CScreenPieceTemplate, CControlTemplate and CPageTemplate, with
// the views ArrayClass2_eb (this + 4), EditArray_eb (Pieces), XmlData_eb (the CParamPage) and the stand-in Mgr_eb)
// The base CControlTemplate ctor (0x0057e8d0) -> EH state 0; Pieces (+0x6C) -> state 1; TabText (+0x7C) -> state 2.
// RuntimeTypes gets this class's id through Assure; Pieces.Add is ArrayClass's inline Add.

#pragma optimize("t", on)

#include "CXStr.h"
#include "CPageTemplate.h"
#include "CParamPage.h"
#include "CSidlManager.h"

// 0x00580390
CPageTemplate::CPageTemplate(CParamPage* xmlData) : CControlTemplate(xmlData)
{
    // (the compiler stores the vtable here -- 0x5eacf4)

    ArrayClass2<int>* types = &RuntimeTypes;
    int idx = types->Count;
    if (idx >= 0) {
        types->Assure(idx + 1);   // 0x005706f0
        if (types->Valid) {
            types->Count = idx + 1;
        }
        if (types->Valid) {
            types->Pages[idx >> types->PageShift][idx & types->PageMask] = 0x20;   // this class's id
        }
    }

    if (xmlData != 0) {
        int i = 0;
        if (xmlData->Pieces.Count > 0) {
            do {
                Pieces.Add(g_pSidlManager->FindScreenPieceTemplate(xmlData->Pieces.Pages[i >> xmlData->Pieces.PageShift][i & xmlData->Pieces.PageMask]));   // 0x00809dbc; 0x0059b3f0
                i++;
            } while (i < xmlData->Pieces.Count);
        }
        TabText = xmlData->TabText;   // 0x00576140
        TabTextColor = CSidlManager::GetD3DCOLOR(xmlData->TabTextColor);         // 0x005971f0
        TabTextActiveColor = CSidlManager::GetD3DCOLOR(xmlData->TabTextActiveColor);   // 0x005971f0
        TabIcon = g_pSidlManager->FindAnimation(xmlData->TabIcon);   // 0x00809dbc; 0x0059b270
        CTextureAnimation* active = g_pSidlManager->FindAnimation(xmlData->TabIconActive);   // 0x00809dbc; 0x0059b270
        TabIconActive = active;
        if (active == 0) {
            TabIconActive = TabIcon;
        }
    }
}
