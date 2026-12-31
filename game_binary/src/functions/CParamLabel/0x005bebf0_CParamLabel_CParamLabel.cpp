// 0x005bebf0 CParamLabel::CParamLabel (Mac, MMOBUGS EQClasses.h:3247): CParamControl's constructor (0x005bab20), then class index 29,
// the name "Label", EQType 0 and NoWrap, AlignCenter, AlignRight false. Its object also gives ~CParamLabel 0x005bec80 and the deleting
// dtor 0x005bec60 (compiler_generated.txt)
#include "CParamLabel.h"
#pragma optimize("t", on)

// 0x005bebf0
CParamLabel::CParamLabel()
{
    ClassIdx = 0x1d;
    ClassName = "Label";  // 0x0062b908
    EQType = 0;
    NoWrap = false;
    AlignCenter = false;
    AlignRight = false;
}

