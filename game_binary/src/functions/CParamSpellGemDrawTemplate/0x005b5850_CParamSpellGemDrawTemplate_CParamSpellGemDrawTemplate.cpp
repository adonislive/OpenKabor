// 0x005b5850 CParamSpellGemDrawTemplate::CParamSpellGemDrawTemplate (Mac, MMOBUGS EQClasses.h:3453): CParamClass's constructor
// (0x005b2540), then class index 9, the name "SpellGemDrawTemplate" and the three animation ids 0. Its object also gives the deleting
// dtor 0x005b58b0 (compiler_generated.txt)

#include "CXStr.h"
#include "CParamSpellGemDrawTemplate.h"   // on the header class; fields by offset

#pragma optimize("t", on)
CParamSpellGemDrawTemplate::CParamSpellGemDrawTemplate()   // the compiler stores the vtable (0x005eb984) after the base ctor 0x005b2540
{
    ClassIdx = 9;
    ClassName = "SpellGemDrawTemplate";   // 0x0062ba0c
    Holder = 0;
    Background = 0;
    Highlight = 0;
}
#pragma optimize("", on)
