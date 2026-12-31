#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005baf70 CParamListboxColumn::CParamListboxColumn (Mac, MMOBUGS EQClasses.h:3279): CParamClass's constructor (0x005b2540), then
// class index 21, the name "ListboxColumn", and Header, Width, Sortable 0 (Heading and DataType are constructed too)
#pragma optimize("t", on)


#include "CParamListboxColumn.h"   // the real class

// 0x005baf70
CParamListboxColumn::CParamListboxColumn()
{
    ClassIdx = 0x15;   // CXMLData's +0x08
    ClassName = "ListboxColumn";  // 0x0062b94c (CXMLData's +0x14)
    Header = 0;
    Width = 0;
    Sortable = 0;
}
