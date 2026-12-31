#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x00582640 GetThisChar
#pragma optimize("t", on)
#include "CStmlWnd.h"
unsigned short CStmlWnd::GetThisChar(int position, CXStr str)   // 0x00582640
{
    return ((CXStr*)(&str))->GetUnicode(position); // 0x005762c0
}
#pragma optimize("", on)
