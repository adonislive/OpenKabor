#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005bab20 CParamControl::CParamControl (Mac, MMOBUGS EQClasses.h:3137): CParamScreenPiece's constructor (0x005b8710), then class
// index 20, the name "Control", the four style flags false and DrawTemplate 0. Its object also gives ~CParamControl 0x00598ab0 and
// the deleting dtor 0x00598c30 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "CParamControl.h"


// 0x005bab20
CParamControl::CParamControl()
{
    ClassIdx = 0x14;
    ClassName = "Control";   // 0x0062b95c
    Style_VScroll = false;
    Style_HScroll = false;
    Style_Transparent = false;
    Style_Border = false;
    DrawTemplate = 0;
}

