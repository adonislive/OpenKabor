// 0x0057fc60 CLabelTemplate::CLabelTemplate (Mac CLabelTemplate(CParamLabel*)): the shape of the CEditboxTemplate ctor 0x0057f830
// (PagedArr* a = &arr, goto control flow, a for-loop fill), with the class id 0x1d and the +0x6c..+0x70 tail.
#pragma optimize("t", on)
#include "CLabelTemplate.h"   // after the pragma: the inline ~CXStr in the compiler-generated dtors
#include "CParamLabel.h"   // the parameter's class


// 0x0057fc60
CLabelTemplate::CLabelTemplate(CParamLabel* initParams) : CControlTemplate(initParams)
{
    int newButtonIndex;
    int pageCount;
    int nPlus1;
    int requiredArraySize;
    int** buttonArrayPtr;
    int** newButtonArray;
    int arrayIndex;
    int* newButtonMemory;
    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the class's type id, inline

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
        }

L92a:
        if (a->Valid != 0)
            goto L968;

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
        page[a->PageMask & newButtonIndex] = 0x1d;
    }

L992:
    if (initParams != 0) {
        EQType = initParams->EQType;   // CParamLabel +0xE8 (XML EQType)
        NoWrap = initParams->NoWrap;   // XML NoWrap
        AlignRight = initParams->AlignRight;   // XML AlignRight
        AlignCenter = initParams->AlignCenter;   // XML AlignCenter
    }
}
