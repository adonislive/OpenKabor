#include "CSidlManager.h"
// 0x0057fa40 CSliderTemplate::CSliderTemplate(CParamSlider* controlParams)
// Source shape: model the paged-array fields (field_4..field_1c) as a sub-struct at this+0x04
// accessed via `PagedArr* a = &arr` -> pins the vptr-init ahead of the n-load, defers the
// EH-state write (as in the CEditboxTemplate ctor 0x0057f830).
#pragma optimize("t", on)
#include "CSliderTemplate.h"   // after the pragma: the inline ~CXStr in the compiler-generated dtors
#include "CParamSlider.h"   // the parameter's class


// 0x0057fa40
CSliderTemplate::CSliderTemplate(CParamSlider* controlParams) : CControlTemplate(controlParams)
{
    ArrayClass2<int>* a = &RuntimeTypes;   // the append of the class's type id, inline
    int n = a->Count;
    int np1;
    if (n < 0)
        goto L_fba2;

    np1 = n + 1;
    if (a->Valid != 0 && 0 < np1) {
        int reqSize = ((np1 - 1) >> a->PageShift) + 1;
        if (reqSize <= a->PageCount)
            goto L_fb3a;
        {
            int** newArr = (int**)::operator new(reqSize * 4);  // 0x005c675d
            if (newArr == 0) {
                a->Valid = 0;
                goto L_fb3a;
            }
            int ci = 0;
            if (a->PageCount > 0) {
                do {
                    ci++;
                    newArr[ci - 1] = a->Pages[ci - 1];
                } while (ci < a->PageCount);
            }
            int cur = a->PageCount;
            if (cur < reqSize) {
                int** slot = newArr + cur;
                for (; cur < reqSize; cur++, slot++) {
                    int* nb = (int*)::operator new(a->PageSize << 2);  // 0x005c675d
                    *slot = nb;
                    if (nb == 0) {
                        a->Valid = 0;
                        break;
                    }
                }
            }
            if (a->Valid != 0) {
                ::operator delete(a->Pages);  // 0x005c63b3
                a->Pages = newArr;
                a->PageCount = reqSize;
            }
        }
    L_fb3a:
        if (a->Valid != 0)
            goto L_fb78;
    L_clean:
        {
            int ai = 0;
            if (0 < a->PageCount) {
                do {
                    ::operator delete(a->Pages[ai]);  // 0x005c63b3
                    ai++;
                } while (ai < a->PageCount);
            }
            ::operator delete(a->Pages);  // 0x005c63b3
            a->Pages = 0;
            a->PageCount = 0;
            a->Count = 0;
        }
    }
L_fb78:
    if (a->Valid != 0)
        a->Count = n + 1;
    if (a->Valid != 0) {
        int hi = n >> a->PageShift;
        int lo = a->PageMask & n;
        a->Pages[hi][lo] = 0x1c;
    }
L_fba2:
    if (controlParams != 0) {
        SliderArt = g_pSidlManager->FindSliderDrawTemplate(controlParams->SliderArt);   // 0x00809dbc; 0x0059bbd0 (CParamSlider +0xE8: XML SliderArt)
    }
}
#pragma optimize("", on)
