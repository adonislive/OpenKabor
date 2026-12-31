// 0x005b5300 CParamGaugeDrawTemplate::CParamGaugeDrawTemplate (Mac, MMOBUGS EQClasses.h:3215): CParamClass's constructor (0x005b2540),
// then class index 8, the name "GaugeDrawTemplate" and the six animation ids 0. Its object also gives the deleting dtor 0x005b5370
// (compiler_generated.txt)

#include "CXStr.h"
#include "CParamGaugeDrawTemplate.h"   // on the header class; fields by offset

#pragma optimize("t", on)
CParamGaugeDrawTemplate::CParamGaugeDrawTemplate()   // the compiler stores the vtable (0x005eb96c) after the base ctor 0x005b2540
{
    ClassIdx = 8;
    ClassName = "GaugeDrawTemplate";   // 0x0062ba24
    Background = 0;
    Fill = 0;
    Lines = 0;
    LinesFill = 0;
    EndCapRight = 0;
    EndCapLeft = 0;
}
#pragma optimize("", on)
