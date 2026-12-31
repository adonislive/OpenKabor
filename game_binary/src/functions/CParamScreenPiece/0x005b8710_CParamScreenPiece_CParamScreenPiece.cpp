#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005b8710 CParamScreenPiece::CParamScreenPiece (Mac, MMOBUGS EQClasses.h:3357): CParamClass's constructor (0x005b2540), Location's
// (CParamPoint 0x005b28d0), Size's (CParamSize 0x005b2a30) and TextColor's (CParamRGB 0x005b2670); then class index 14, the name
// "ScreenPiece", Font 3, RelativePosition and the four anchor flags true, AutoStretch false, the four anchor offsets 0. Its object
// also gives ~CParamScreenPiece 0x005987d0 and the deleting dtor 0x005987b0
// (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "CParamScreenPiece.h"


// 0x005b8710
CParamScreenPiece::CParamScreenPiece()
{
    ClassIdx = 0xe;
    ClassName = "ScreenPiece";   // 0x0062b9b0
    Font = 3;
    RelativePosition = true;
    AutoStretch = false;
    TopAnchorToTop = true;
    LeftAnchorToLeft = true;
    BottomAnchorToTop = true;
    RightAnchorToLeft = true;
    TopAnchorOffset = 0;
    BottomAnchorOffset = 0;
    LeftAnchorOffset = 0;
    RightAnchorOffset = 0;
}

