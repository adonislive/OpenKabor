#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005b9870 CParamStaticScreenPiece::CParamStaticScreenPiece (Mac, MMOBUGS EQClasses.h:3517): CParamScreenPiece's constructor
// (0x005b8710), then class index 15, the name "StaticScreenPiece" and AutoDraw true. Its object also gives ~CParamStaticScreenPiece
// 0x00599160 and the deleting dtor 0x00599140 (compiler_generated.txt)
#pragma optimize("t", on)
#include "CParamStaticScreenPiece.h"

// 0x005b9870
CParamStaticScreenPiece::CParamStaticScreenPiece()
{
    ClassIdx = 0x0f;
    ClassName = "StaticScreenPiece";  // 0x0062b99c
    AutoDraw = true;
}

