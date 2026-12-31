#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0057e8d0 CControlTemplate::CControlTemplate(CParamControl* controlData) - SEH constructor
// Source shape: the array grow of the CStaticHeaderTemplate ctor 0x0057e680: the array through a pointer (a = &RuntimeTypes), the
// vptr stored by the compiler, a while-guarded loop over the sub-array, reqSize at function scope, an unsigned count (this in
// ESI, the parameter in EDI, Count in EBX, reqSize in EBP, as the original). The tail: six bit tests into Style, the
// TooltipReference CXStr assigned at +0xE0, then the draw template looked up.
#pragma optimize("t", on)


#include "CControlTemplate.h"
#include "CParamControl.h"   // the parameter's class

#include "CSidlManager.h"
// 0x0057e8d0
CControlTemplate::CControlTemplate(CParamControl* controlData) : CScreenPieceTemplate(controlData)
{
    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the type id 0x14
    unsigned int count = a->Count;
    int requiredArraySize;
    if ((int)count >= 0) {
        requiredArraySize = (int)count + 1;
        if ((a->Valid != 0) && (0 < requiredArraySize)) {
            int pageCount;
            requiredArraySize = ((requiredArraySize - 1) >> a->PageShift) + 1;
            if (requiredArraySize > a->PageCount) {
                void* newArray = operator new(requiredArraySize * 4); // op_new
                if (newArray == 0) {
                    a->Valid = 0;
                }
                else {
                    int arrayIndex = 0;
                    if (0 < a->PageCount) {
                        do {
                            arrayIndex = arrayIndex + 1;
                            ((int**)newArray)[arrayIndex - 1] = a->Pages[arrayIndex - 1];
                        } while (arrayIndex < a->PageCount);
                    }
                    pageCount = a->PageCount;
                    if (pageCount < requiredArraySize) {
                        void** arrayPtr = (void**)((int)newArray + pageCount * 4);
                        while (pageCount < requiredArraySize) {
                            void* newSubArray = operator new(a->PageSize << 2); // op_new
                            *arrayPtr = newSubArray;
                            if (newSubArray == 0) {
                                a->Valid = 0;
                                break;
                            }
                            pageCount = pageCount + 1;
                            arrayPtr = arrayPtr + 1;
                        }
                    }
                    if (a->Valid != 0) {
                        operator delete(a->Pages); // op_delete
                        a->Pages = (int**)newArray;
                        a->PageCount = requiredArraySize;
                    }
                }
            }
            if (a->Valid == 0) {
                pageCount = 0;
                if (0 < a->PageCount) {
                    do {
                        operator delete(a->Pages[pageCount]); // op_delete
                        pageCount = pageCount + 1;
                    } while (pageCount < a->PageCount);
                }
                operator delete(a->Pages); // op_delete
                a->Pages = 0;
                a->PageCount = 0;
                a->Count = 0;
            }
        }
        if (a->Valid != 0) {
            a->Count = count + 1;
        }
        if (a->Valid != 0) {
            a->Pages[(int)count >> a->PageShift][a->PageMask & count] = 0x14;
        }
    }
    int controlFlags = 0;
    if (controlData == 0) {
        DrawTemplate = 0;
        Style = 0;
    }
    else {
        if (controlData->RelativePosition) controlFlags = 0x80;
        if (controlData->AutoStretch) controlFlags |= 0x100;
        if (controlData->Style_HScroll) controlFlags |= 2;
        if (controlData->Style_VScroll) controlFlags |= 1;
        if (controlData->Style_Transparent) controlFlags |= 0x400;
        if (controlData->Style_Border) controlFlags |= 0x40;
        Style = controlFlags;
        TooltipReference = controlData->TooltipReference;   // XML TooltipReference
        DrawTemplate = g_pSidlManager->FindDrawTemplate(controlData->DrawTemplate);   // 0x00809dbc; 0x0059b340 (XML DrawTemplate)
    }
}
#pragma optimize("", on)
