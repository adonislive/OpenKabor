// 0x005b2670 CParamRGB::CParamRGB (Mac, MMOBUGS EQClasses.h:3326): ClassIdx 1, ClassName "RGB", Alpha 0xFF, R, G and B 0 (the CParamClass
// base built first). Its object also gives the dtor 0x00597c00 and the deleting dtor 0x0059d890 (compiler_generated.txt; /Ot stays on to
// the end of the file for them).
#pragma optimize("t", on)
#include "CParamRGB.h"

// 0x005b2670
CParamRGB::CParamRGB()
{
    ClassIdx = 1;
    ClassName = "RGB";  // 0x00576190; 0x0062ba80
    Alpha = 0xFF;
    R = 0;
    G = 0;
    B = 0;
}

