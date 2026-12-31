// 0x005b42c0 CParamUi2DAnimation::CParamUi2DAnimation (Mac, MMOBUGS EQClasses.h:3610): CParamClass's constructor (0x005b2540), then
// class index 6, the name "Ui2DAnimation", and Cycle, Grid, Vertical, CellWidth, CellHeight 0; its two arrays (Frames, SavedCursors)
// are constructed too

#pragma optimize("t", on)

#include "CXStr.h"


#include "CParamUi2DAnimation.h"   // the real class; CParamFrame.h through it
#include "CXMLSOMCursor.h"

// 0x005b42c0
CParamUi2DAnimation::CParamUi2DAnimation()
{
    ClassIdx = 6;   // CXMLData's +0x08
    ClassName = "Ui2DAnimation";   // CXMLData's +0x14; 0x0062ba4c
    Cycle = 0;
    Grid = 0;
    Vertical = 0;
    CellWidth = 0;
    CellHeight = 0;
}
