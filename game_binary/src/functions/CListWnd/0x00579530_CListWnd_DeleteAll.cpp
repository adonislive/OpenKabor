// 0x00579530 CListWnd::DeleteAll (Zeal's ListWnd::DeleteAll, MMOBUGS, Mac DeleteAll(); slot 69): clears the selection and every line,
// then recalculates the scroll range (CalculateVSBRange 0x0057b8f0)

#include "CListWnd.h"

#pragma optimize("t", on)

// Left on purpose: the definer's declaration -- 0x0057d260, ArrayClass<SListWndLine>::AssureExact (Mac), is still defined on ArrayClass_SListWndLine under that link name (name_va.txt; ArrayClass/0x0057d260), so the call goes through it.
class ArrayClass_SListWndLine { public:
 void AssureExact(int newSize); };   // definer's declaration (?AssureExact@ArrayClass_SListWndLine@@QAEXH@Z)
void CListWnd::DeleteAll() {
    ArrayClass<SListWndLine>* arr = &Lines;
    CurSel = -1;
    CurCol = -1;
    ((ArrayClass_SListWndLine*)(arr))->AssureExact(0); // 0x0057d260
    if (arr->data != 0) {
        arr->count = 0;
    }
    CalculateVSBRange();
}

#pragma optimize("", on)
