#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0057eed0 CButtonTemplate::CButtonTemplate (Mac CButtonTemplate(CParamButton*))
// Source shape: mid = the call's result directly (no named local), so VC6 keeps the result pointer in a saved register.

#pragma optimize("t", on)

#include "CButtonTemplate.h"
#include "CParamButton.h"   // the parameter's class
#include "CSidlManager.h"

// 0x0057eed0
CButtonTemplate::CButtonTemplate(CParamButton* elementData)
    : CControlTemplate(elementData), ButtonDrawTemplate(0), DecalOffset(0, 0)   // DecalOffset before the compiler's vtable store
{

    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the type id 0x17
    int idx = a->Count;
    if (idx >= 0) {
        a->Assure(idx + 1);   // 0x005706f0
        if (RuntimeTypes.Valid) {
            RuntimeTypes.Count = idx + 1;
        }
        if (RuntimeTypes.Valid) {
            RuntimeTypes.Pages[idx >> RuntimeTypes.PageShift][RuntimeTypes.PageMask & idx] = 0x17;
        }
    }

    if (elementData) {
        Style_Checkbox = elementData->Style_Checkbox;
        RadioGroup = elementData->RadioGroup;
        SoundFlyby = elementData->SoundFlyby;
        SoundPressed = elementData->SoundPressed;
        SoundUp = elementData->SoundUp;
        ButtonText = elementData->Text;

        ButtonDrawTemplate = g_pSidlManager->GetButtonDrawTemplateFromParamButtonDrawTemplate(elementData->ButtonDrawTemplate);   // 0x00809dbc; 0x00597220

        int decalY = elementData->DecalOffset.Y;
        int decalX = elementData->DecalOffset.X;
        DecalOffset.x = decalX;
        DecalOffset.y = decalY;
        DecalSize.cx = elementData->DecalSize.CX;
        DecalSize.cy = elementData->DecalSize.CY;
    }
}
