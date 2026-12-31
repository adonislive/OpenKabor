// 0x005b9b90 CParamStaticText::CParamStaticText (Mac, MMOBUGS EQClasses.h:3532): CParamStaticScreenPiece's constructor (0x005b9870),
// then class index 17, the name "StaticText", and NoWrap, AlignCenter, AlignRight false. Its object also gives the dtor 0x005b9c20
// and the deleting dtor 0x005b9c00 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#include "CParamStaticText.h"
#pragma optimize("t", on)


// 0x005b9b90
CParamStaticText::CParamStaticText()
{
    ClassIdx = 0x11;
    ClassName = "StaticText";  // 0x0062b980
    NoWrap = false;
    AlignCenter = false;
    AlignRight = false;
}

