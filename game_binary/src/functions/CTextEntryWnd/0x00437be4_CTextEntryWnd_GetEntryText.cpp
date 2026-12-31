// 0x00437be4 CTextEntryWnd_GetEntryText
// CTextEntryWnd.h's CXStr GetEntryText() -- the by-value result through CXStr.h's inline
// copy ctor (was int** CTextEntryWnd_7be4::g_0x00437be4(int** outStr) on a stand-in class)
#include "CTextEntryWnd.h"

#pragma optimize("y", off)
// 0x00437be4
CXStr CTextEntryWnd::GetEntryText()
{
    return TextRep;
}
#pragma optimize("", on)
