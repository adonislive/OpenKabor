// 0x0057f830 CEditboxTemplate::CEditboxTemplate (Mac CEditboxTemplate(CParamEditbox*))
// The base's RuntimeTypes (+0x04) is reached through a pointer `a = &RuntimeTypes` -> separate base pointer
// set up before the vptr store (the load stops hoisting above vptr-init).

#pragma optimize("t", on)
#include "CEditboxTemplate.h"   // after the pragma: the inline ~CXStr in the compiler-generated dtors
#include "CParamEditbox.h"   // the parameter's class


// 0x0057f830
CEditboxTemplate::CEditboxTemplate(CParamEditbox* initParams) : CControlTemplate(initParams)
{
    int newButtonIndex;
    int pageCount;
    int nPlus1;
    int requiredArraySize;
    int** buttonArrayPtr;
    int** newButtonArray;
    int arrayIndex;
    int* newButtonMemory;
    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the type id 0x1B, inline

    newButtonIndex = a->Count;
    if (newButtonIndex < 0)
        goto L992;

    nPlus1 = newButtonIndex + 1;
    if (a->Valid != 0 && nPlus1 > 0) {
        requiredArraySize = ((nPlus1 - 1) >> a->PageShift) + 1;
        if (requiredArraySize <= a->PageCount)
            goto L92a;

        newButtonArray = (int**)::operator new(requiredArraySize * 4);  // 0x005c675d
        if (newButtonArray == 0) {
            a->Valid = 0;
            goto L92a;
        }
        arrayIndex = 0;
        if (a->PageCount > 0) {
            do {
                arrayIndex++;
                newButtonArray[arrayIndex - 1] = a->Pages[arrayIndex - 1];
            } while (arrayIndex < a->PageCount);
        }
        pageCount = a->PageCount;
        if (pageCount < requiredArraySize) {
            buttonArrayPtr = newButtonArray + pageCount;
            for (; pageCount < requiredArraySize; pageCount++, buttonArrayPtr++) {
                newButtonMemory = (int*)::operator new(a->PageSize << 2);  // 0x005c675d
                *buttonArrayPtr = newButtonMemory;
                if (newButtonMemory == 0) {
                    a->Valid = 0;
                    break;
                }
            }
        }
        if (a->Valid != 0) {
            ::operator delete(a->Pages);  // 0x005c63b3
            a->Pages = newButtonArray;
            a->PageCount = requiredArraySize;
            goto L92a;
        }
        goto cleanup;

L92a:
        if (a->Valid != 0)
            goto L968;

cleanup:
        pageCount = 0;
        if (a->PageCount > 0) {
            do {
                ::operator delete(a->Pages[pageCount]);  // 0x005c63b3
                pageCount++;
            } while (pageCount < a->PageCount);
        }
        ::operator delete(a->Pages);  // 0x005c63b3
        a->Pages = 0;
        a->PageCount = 0;
        a->Count = 0;
    }

L968:
    if (a->Valid != 0) {
        a->Count = newButtonIndex + 1;
    }
    if (a->Valid != 0) {
        int* page = a->Pages[newButtonIndex >> a->PageShift];
        page[a->PageMask & newButtonIndex] = 0x1b;
    }

L992:
    if (initParams != 0)
        Style_Multiline = initParams->Style_Multiline;   // CParamEditbox +0xE8 (XML Style_Multiline)
}
