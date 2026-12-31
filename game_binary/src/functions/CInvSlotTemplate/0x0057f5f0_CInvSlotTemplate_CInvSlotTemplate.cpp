// 0x0057f5f0 CInvSlotTemplate::CInvSlotTemplate(CParamInvSlot* initParams)
// Source shape: wrap the paged-array fields (this+0x04..0x1c) into a PagedArr sub-struct accessed
// via `PagedArr* a = &arr` -> pins vptr-init ahead of the currentIndex-load, defers EH-state.
#pragma optimize("t", on)
#include "CInvSlotTemplate.h"   // after the pragma: the inline ~CXStr in the compiler-generated dtors takes the /Ot form (as the binary's 0x0057f7d0)
#include "CParamInvSlot.h"   // the parameter's class


#include "CSidlManager.h"


// 0x0057f5f0
CInvSlotTemplate::CInvSlotTemplate(CParamInvSlot* initParams) : CControlTemplate(initParams)
{
    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the class's type id, inline
    int currentIndex = a->Count;
    if (currentIndex >= 0) {
        int newCount = currentIndex + 1;
        if (a->Valid != 0 && newCount > 0) {
            int requiredArraySize = ((newCount - 1) >> a->PageShift) + 1;
            if (requiredArraySize > a->PageCount) {
                int** newArrayMemory = (int**)::operator new(requiredArraySize * 4);  // 0x005c675d
                if (newArrayMemory == 0) {
                    a->Valid = 0;
                } else {
                    int arrayIndex = 0;
                    if (a->PageCount > 0) {
                        do {
                            arrayIndex++;
                            newArrayMemory[arrayIndex - 1] = a->Pages[arrayIndex - 1];
                        } while (arrayIndex < a->PageCount);
                    }
                    int cur = a->PageCount;
                    if (cur < requiredArraySize) {
                        int** arrayEntryPtr = newArrayMemory + cur;
                        for (; cur < requiredArraySize; cur++, arrayEntryPtr++) {
                            void* newEntryMemory = ::operator new(a->PageSize << 2);  // 0x005c675d
                            *arrayEntryPtr = (int*)newEntryMemory;
                            if (newEntryMemory == 0) {
                                a->Valid = 0;
                                break;
                            }
                        }
                    }
                    if (a->Valid != 0) {
                        ::operator delete(a->Pages);  // 0x005c63b3
                        a->Pages = newArrayMemory;
                        a->PageCount = requiredArraySize;
                    }
                }
            }
            if (a->Valid == 0) {
                int i = 0;
                if (a->PageCount > 0) {
                    do {
                        ::operator delete(a->Pages[i]);  // 0x005c63b3
                        i++;
                    } while (i < a->PageCount);
                }
                ::operator delete(a->Pages);  // 0x005c63b3
                a->Pages = 0;
                a->PageCount = 0;
                a->Count = 0;
            }
        }
        if (a->Valid != 0) {
            a->Count = currentIndex + 1;
        }
        if (a->Valid != 0) {
            a->Pages[currentIndex >> a->PageShift][a->PageMask & currentIndex] = 0x1a;
        }
    }
    if (initParams != 0) {
        Background = g_pSidlManager->FindAnimation(initParams->Background);   // 0x00809dbc; 0x0059b270 (CParamInvSlot +0xEC: XML Background)
        EQType = initParams->EQType;   // +0xE8
        ItemOffsetX = initParams->ItemOffsetX;   // +0xF0
        ItemOffsetY = initParams->ItemOffsetY;   // +0xF4
    }
}
#pragma optimize("", on)
