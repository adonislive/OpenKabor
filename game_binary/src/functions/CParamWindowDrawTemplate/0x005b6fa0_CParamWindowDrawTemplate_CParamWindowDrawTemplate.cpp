#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005b6fa0 CParamWindowDrawTemplate::CParamWindowDrawTemplate (Mac, MMOBUGS EQClasses.h:3625): CParamClass's constructor (0x005b2540),
// then class index 12, the name "WindowDrawTemplate" and Background 0; the member templates are built by their own constructors.
// Its object also gives the dtor 0x00597f70 and
// the deleting dtor 0x005981b0 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "CParamWindowDrawTemplate.h"

// 0x005b6fa0
CParamWindowDrawTemplate::CParamWindowDrawTemplate()
{
    ClassIdx = 0xc;
    ClassName = "WindowDrawTemplate";  // 0x00576190; 0x0062b9d0
    Background = 0;
}

