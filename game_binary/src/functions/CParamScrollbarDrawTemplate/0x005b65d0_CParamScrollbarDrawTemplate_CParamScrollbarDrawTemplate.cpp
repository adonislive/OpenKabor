#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005b65d0 CParamScrollbarDrawTemplate::CParamScrollbarDrawTemplate (Mac, MMOBUGS EQClasses.h:3373): CParamClass's constructor
// (0x005b2540), then class index 11 and the name "ScrollbarDrawTemplate"; the members are built by their own constructors.
// Its object also gives the dtor 0x00597d90 and
// the deleting dtor 0x00597f50 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "CParamScrollbarDrawTemplate.h"

// 0x005b65d0
CParamScrollbarDrawTemplate::CParamScrollbarDrawTemplate()
{
    ClassIdx = 0xb;
    ClassName = "ScrollbarDrawTemplate";  // 0x00576190; 0x0062b9e4
}

