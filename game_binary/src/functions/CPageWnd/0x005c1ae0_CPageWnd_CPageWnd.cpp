#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x005c1ae0 CPageWnd::CPageWnd (Mac, MMOBUGS EQClasses.h:3052): builds the CSidlScreenWnd part
// (CSidlScreenWnd::CSidlScreenWnd 0x0056e0e0); given a template, adds runtime type 4 (ArrayClass2<int>::Assure 0x005706f0), clears
// style bit 0x800 and copies the template's tab text, colours and icons
#include "Interlocked.h"

#pragma optimize("ty", on)
// (no #pragma optimize("y", off): the ctor is byte-identical without it, and under it the deleting dtor ??_GCPageWnd 0x005c1c40 this file
// emits takes a frame -- 33 B against eqgame's 30 B)

#include "CSidlScreenWnd.h"
#include "CPageWnd.h"
#include "CPageTemplate.h"

// 0x005c1ae0
CPageWnd::CPageWnd(CXWnd* parent, unsigned int id, CXRect rect, CXStr name, CPageTemplate* tmpl)   // 0x005c1ae0 (Mac's parameters)
    : CSidlScreenWnd(parent, id, rect, name)   // 0x0056e0e0
{
    if (tmpl) {
        int idx = RuntimeTypes.PageTable.Count;   // the window's runtime types: a page adds 4
        ArrayClass2_int* arr = &RuntimeTypes;
        if (idx >= 0) {
            ((ArrayClass2<int>*)(arr))->Assure(idx + 1);   // 0x005706f0
            if (arr->Valid)
                arr->PageTable.Count = idx + 1;
            if (arr->Valid) {
                int** rows = arr->PageTable.Pages;
                rows[idx >> arr->PageShift][idx & arr->PageMask] = 4;
            }
        }
        WindowStyleFlags &= 0xfffff7ff;
        TabText = tmpl->TabText;
        TabTextColor = tmpl->TabTextColor;
        TabTextActiveColor = tmpl->TabTextActiveColor;
        TabIcon = tmpl->TabIcon;
        TabIconActive = tmpl->TabIconActive;
    }
}
