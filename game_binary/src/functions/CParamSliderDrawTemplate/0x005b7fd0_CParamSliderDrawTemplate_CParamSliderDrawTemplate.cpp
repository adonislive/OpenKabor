// 0x005b7fd0 CParamSliderDrawTemplate::CParamSliderDrawTemplate (Mac, MMOBUGS EQClasses.h:3421): CParamClass's constructor (0x005b2540),
// then class index 13, the name "SliderDrawTemplate" and the three animation ids 0; Thumb and SavedCursors are constructed too

#pragma optimize("t", on)

#include "CXStr.h"


#include "CParamSliderDrawTemplate.h"   // the real class
#include "CXMLSOMCursor.h"

// 0x005b7fd0
CParamSliderDrawTemplate::CParamSliderDrawTemplate()
{
    ClassIdx = 0xd;   // CXMLData's +0x08
    ClassName = "SliderDrawTemplate";   // CXMLData's +0x14; 0x0062b9bc
    Background = 0;
    EndCapRight = 0;
    EndCapLeft = 0;
}
