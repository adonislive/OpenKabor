// 0x005b5bd0 CParamFrameTemplate::CParamFrameTemplate (Mac, MMOBUGS EQClasses.h:3183): CParamClass's constructor (0x005b2540), then
// class index 10, the name "FrameTemplate", and the thirteen piece ids and the four overlaps 0. Its object also gives the dtor 0x00597d00 and
// the deleting dtor 0x00597d70 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "CParamFrameTemplate.h"

// 0x005b5bd0
CParamFrameTemplate::CParamFrameTemplate()
{
    ClassIdx = 0xa;
    ClassName = "FrameTemplate";  // 0x00576190; 0x0062b9fc
    TopLeft = 0;
    Top = 0;
    TopRight = 0;
    RightTop = 0;
    Right = 0;
    RightBottom = 0;
    BottomRight = 0;
    Bottom = 0;
    BottomLeft = 0;
    LeftTop = 0;
    Left = 0;
    LeftBottom = 0;
    Middle = 0;
    OverlapLeft = 0;
    OverlapTop = 0;
    OverlapRight = 0;
    OverlapBottom = 0;
}

