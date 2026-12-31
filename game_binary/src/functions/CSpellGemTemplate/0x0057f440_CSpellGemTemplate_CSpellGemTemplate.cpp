#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x0057f440 CSpellGemTemplate::CSpellGemTemplate (Mac CSpellGemTemplate(CParamSpellGem*)): the array's alloc and size through a, its rows inline

#include "CSpellGemTemplate.h"
#include "CParamSpellGem.h"   // the parameter's class
#include "CSidlManager.h"

#pragma optimize("t", on)
// 0x0057f440
CSpellGemTemplate::CSpellGemTemplate(CParamSpellGem* xmlData)
    : CControlTemplate(xmlData)
{
    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the type id 0x19
    int oldSize = a->Count;
    if (oldSize >= 0) {
        a->Assure(oldSize + 1);   // 0x005706f0
        if (a->Valid)
            a->Count = oldSize + 1;
        if (a->Valid)
            a->Pages[oldSize >> a->PageShift][oldSize & a->PageMask] = 0x19;
    }

    if (xmlData != 0) {
        SpellGemDrawTemplate = g_pSidlManager->GetSpellGemDrawTemplateFromParamSpellGemDrawTemplate(xmlData->SpellGemDrawTemplate);   // 0x00809dbc; 0x005974c0 (CParamSpellGem +0xE8: XML SpellGemDrawTemplate)
        SpellIconOffsetX = xmlData->SpellIconOffsetX;   // XML SpellIconOffsetX
        SpellIconOffsetY = xmlData->SpellIconOffsetY;   // XML SpellIconOffsetY
    }
}
#pragma optimize("", on)
