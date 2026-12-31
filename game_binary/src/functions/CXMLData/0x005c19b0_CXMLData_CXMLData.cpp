// 0x005c19b0 CXMLData::CXMLData (Mac, MMOBUGS EQClasses.h:4735): RefCount 0, ClassIdx -1, ItemIdx 0, Unknown10 -1 (the vtable
// 0x005eb16c and the two empty CXStr members set first)

#include "CXMLData.h"   // on the header class (0x005c19b0)
#pragma optimize("t", on)
// The compiler stores the vtable (0x005eb16c); the CXStr members +0x14 / +0x18 start empty (the inline CXStr default ctor).
// 0x005c19b0
CXMLData::CXMLData()
{
    RefCount = 0;
    ClassIdx = -1;
    ItemIdx = 0;
    Unknown10 = -1;
}
#pragma optimize("", on)
