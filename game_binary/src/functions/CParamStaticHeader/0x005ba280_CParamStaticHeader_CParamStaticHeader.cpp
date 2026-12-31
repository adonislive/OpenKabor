// 0x005ba280 CParamStaticHeader::CParamStaticHeader (Mac, MMOBUGS EQClasses.h:3501): CParamStaticScreenPiece's constructor
// (0x005b9870) and TextColor's (CParamRGB 0x005b2670), then class index 19, the name "StaticHeader" and FrameTemplate 0. Its object also gives
// the deleting dtor 0x005ba350 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#include "CParamStaticHeader.h"
#pragma optimize("t", on)

// 0x005ba280
CParamStaticHeader::CParamStaticHeader()
{
    ClassIdx = 0x13;
    ClassName = "StaticHeader";  // 0x00576190; 0x0062b964
    FrameTemplate = 0;
}

