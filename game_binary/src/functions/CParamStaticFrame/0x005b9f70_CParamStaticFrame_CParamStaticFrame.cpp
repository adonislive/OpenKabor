// 0x005b9f70 CParamStaticFrame::CParamStaticFrame (Mac, MMOBUGS EQClasses.h:3485): CParamStaticScreenPiece's constructor (0x005b9870),
// then class index 18, the name "StaticFrame" and FrameTemplate 0. Its object also gives the dtor 0x005b9ff0
// and the deleting dtor 0x005b9fd0 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#include "CParamStaticFrame.h"
#pragma optimize("t", on)

// 0x005b9f70
CParamStaticFrame::CParamStaticFrame()
{
    ClassIdx = 0x12;
    ClassName = "StaticFrame";  // 0x00576190; 0x0062b974
    FrameTemplate = 0;
}

