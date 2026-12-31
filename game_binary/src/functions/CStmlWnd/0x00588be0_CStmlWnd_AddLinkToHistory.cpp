#include "ArrayContainer.h"
// 0x00588be0 CStmlWnd::AddLinkToHistory (Mac, MMOBUGS AddLinkToHistory(SLinkInfo, CXStr); was ours, AddStmlHistoryEntry): makes History
// HistoryIndex + 1 entries (0x00589ca0) and stores the link record's fields and link in entry HistoryIndex

#pragma optimize("t", on)

#include "CXStr.h"

struct HistEntry {
    int f0;
    int f4;
    CXStr text;     // 0x08
    int fc;             // 0x0c
    CXStr link;     // 0x10
};                      // sizeof = 0x14

// the first four parameters as ONE by-value struct (its unwind destroys the CXStr at +8 with 0x005841e0)
struct HistLink_8be0 {
    int type;       // 0x00
    int flags;      // 0x04
    CXStr text;     // 0x08
    int state;      // 0x0c
};

#include "CStmlWnd.h"
void CStmlWnd::AddLinkToHistory(HistLink_8be0 entry, CXStr link)   // 0x00588be0
{
    ArrayClass2<stub_0x0058a1c0>* a = &History;
    int newSize = HistoryIndex + 1;
    ((ArrayContainer*)(a))->resizeArrayCapacity(newSize); // 0x00589ca0
    if (((volatile ArrayClass2<stub_0x0058a1c0>*)a)->Pages != 0) a->Count = newSize;   // the qualified read on purpose (measured: the plain read changes the code)
    HistEntry& e = ((HistEntry*)a->Pages[HistoryIndex >> a->PageShift])[HistoryIndex & a->PageMask];   // the entry's page, then its slot
    e.f0 = entry.type;
    e.f4 = entry.flags;
    e.text = entry.text;
    e.fc = entry.state;
    ((HistEntry*)a->Pages[HistoryIndex >> a->PageShift])[HistoryIndex & a->PageMask].link = link;
}

#pragma optimize("", on)
