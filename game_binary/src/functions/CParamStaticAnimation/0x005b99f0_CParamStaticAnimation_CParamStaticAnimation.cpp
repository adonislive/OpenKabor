// 0x005b99f0 CParamStaticAnimation::CParamStaticAnimation (Mac, MMOBUGS EQClasses.h:3469): CParamStaticScreenPiece's constructor
// (0x005b9870), then class index 16, the name "StaticAnimation" and Animation 0. Its object also gives the dtor 0x00598930
// and the deleting dtor 0x00598a90 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#include "CParamStaticAnimation.h"
#pragma optimize("t", on)

// 0x005b99f0
CParamStaticAnimation::CParamStaticAnimation()
{
    ClassIdx = 0x10;
    ClassName = "StaticAnimation";  // 0x0062b98c
    Animation = 0;
}

