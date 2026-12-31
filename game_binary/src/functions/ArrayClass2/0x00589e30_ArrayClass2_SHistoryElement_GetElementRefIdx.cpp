
// 0x00589e30 ArrayClass2<SHistoryElement>::GetElementRefIdx (ArrayClass2.h's member), on the stand-in
// ArrayContainer::GetHistoryEntryByIndex: the address of history entry index (its page, then its place in the page), as a char*;
// GoToBackHistoryLink 0x00589080 reads the history through it

#pragma optimize("t", on)

// Left on purpose: ArrayClass2<SHistoryElement>::GetElementRefIdx (this file's name), defined on ArrayContainer under
// the link name name_va.txt gives it (?GetHistoryEntryByIndex@ArrayContainer@@QAEPADH@Z) and read through the view HistoryTable_v:
// SHistoryElement has no class definition in include/, so ArrayClass2.h's member cannot be instantiated for it yet.
struct SHistoryElement_e30 { char d[0x14]; };   // the 0x14-byte history entry (this file reads none of its fields)
struct HistoryTable_v {   // ArrayClass2<SHistoryElement> (ArrayClass2.h's field names)
    int PageSize;                    // +0x00
    unsigned int PageMask;           // +0x04
    int PageShift;                   // +0x08
    SHistoryElement_e30** Pages;     // +0x0c
};

#include "ArrayContainer.h"
char* ArrayContainer::GetHistoryEntryByIndex(int index)   // 0x00589e30
{
    int pageIndex = index >> ((HistoryTable_v*)this)->PageShift;
    int offset = ((HistoryTable_v*)this)->PageMask & index;
    return (char*)&((HistoryTable_v*)this)->Pages[pageIndex][offset];
}
// Link-steering item, NOT recovered source: eqgame's run after
// this function holds ??_EStyledTextElement_2d0. The helper is never called (/OPT:REF drops it); at inline_depth(0) under "t" its
// delete[] calls the ??_E instead of expanding it, so VC6 makes the ??_E here in eqgame's /Ot form. Element dtor declared only (0x00584200).
struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element (??1StyledTextElement_2d0@@QAE@XZ)
#pragma inline_depth(0)
void tu_context_00589e30_1(StyledTextElement_2d0* p) { delete[] p; }   // Link-steering item, NOT recovered source
#pragma inline_depth()
