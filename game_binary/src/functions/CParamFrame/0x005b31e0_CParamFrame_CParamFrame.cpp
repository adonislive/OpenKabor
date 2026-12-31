// 0x005b31e0 CParamFrame::CParamFrame (Mac, MMOBUGS EQClasses.h:3169): ClassIdx 5, ClassName "Frame", Duration 1000; first the
// CParamClass base (CParamClass::CParamClass 0x005b2540), Texture, Location and Hotspot (CParamPoint::CParamPoint 0x005b28d0), Size
// (CParamSize::CParamSize 0x005b2a30), Shading, Specular and SavedCursors are built (an EH frame for them)

#pragma optimize("t", on)

#include "CXStr.h"

#include "CParamFrame.h"   // the real class
#include "CXMLSOMCursor.h"

// 0x005b31e0
CParamFrame::CParamFrame()
{
    ClassIdx = 5;   // CXMLData's +0x08
    ClassName = "Frame";  // 0x00576190; 0x0062ba5c (CXMLData's +0x14)
    Duration = 1000;
}
