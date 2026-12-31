#include "CStmlWnd.h"
#include "ArrayContainer.h"

// 0x00588d10 CStmlWnd::UpdateHistoryString (Mac UpdateHistoryString(int, CXStr), MMOBUGS (int, CXStr&); was ours, SetStmlHistoryEntry):
// makes History at least historyIndex + 1 entries (0x00589ca0) and sets that entry's text
// Source shape: the entry is reached in one chained expression, and the count is read before the index compare, as eqgame reads them
#pragma optimize("t", on)

#include "CXStr.h"

struct HistEntry {
    int f0;
    int f4;
    int f8;
    int fc;
    CXStr text;  // 0x10, sizeof(HistEntry) = 0x14
};


void CStmlWnd::UpdateHistoryString(int historyIndex, CXStr text)   // 0x00588d10
{
    int sz = History.Count;
    if (sz <= historyIndex) {
        int newSize = historyIndex + 1;
        ArrayClass2<stub_0x0058a1c0>* a = &History;
        ((ArrayContainer*)(a))->resizeArrayCapacity(newSize); // 0x00589ca0
        if (a->Pages != 0) {
            a->Count = newSize;
        }
    }
    if (historyIndex >= 0 && historyIndex < History.Count) {
        ((HistEntry*)History.Pages[historyIndex >> History.PageShift])[historyIndex & History.PageMask].text = text;   // the entry's page, then its slot
    }
}
