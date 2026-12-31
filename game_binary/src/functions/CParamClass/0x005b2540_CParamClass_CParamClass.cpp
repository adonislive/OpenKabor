#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr 0x00402247 / copy ctor 0x0040221d take the binary's /Os forms
// 0x005b2540 CParamClass::CParamClass (Mac, MMOBUGS EQClasses.h:3105): ClassIdx 0, ClassName "Class" (the CParam base and Item built
// first). Its object also gives the dtor 0x00597850 and the deleting dtor 0x005978c0 (compiler_generated.txt; /Ot stays on to the end of
// the file for them).
#pragma optimize("t", on)
#include "CParamClass.h"

// 0x005b2540
CParamClass::CParamClass()
{
    ClassIdx = 0;
    ClassName = "Class";  // 0x00576190; 0x005fdd90
}

