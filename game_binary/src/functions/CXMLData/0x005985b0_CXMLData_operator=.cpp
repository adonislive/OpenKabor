// 0x005985b0 CXMLData::operator= (MMOBUGS EQClasses.h:4736 operator=(const CXMLData&)): copies the four ints and the class and item
// names (CXStr::operator= 0x00576140); returns itself; CParamScrollbarDrawTemplate::operator= 0x005981d0 copies each button's
// CXMLData part with it
// CXMLData::operator= on the header class -- written out, because the compiler-generated copy assignment
// is not byte-identical.
#include "CXMLData.h"
#pragma optimize("t", on)
CXMLData& CXMLData::operator=(const CXMLData& o)   // 0x005985b0
{
    RefCount = o.RefCount;
    ClassIdx = o.ClassIdx;
    ItemIdx = o.ItemIdx;
    Unknown10 = o.Unknown10;
    ClassName = o.ClassName;   // 0x00576140
    ItemName = o.ItemName;   // 0x00576140
    return *this;
}
#pragma optimize("", on)
