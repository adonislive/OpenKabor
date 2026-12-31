// 0x005bca90 CParamGauge::CParamGauge (Mac, MMOBUGS EQClasses.h:3199): ClassIdx 0x18, ClassName "Gauge", EQType 0, DrawLinesFill 0,
// the text offsets 0, GaugeOffsetX 0, GaugeOffsetY 0x10 (the CParamControl base, GaugeDrawTemplate, FillTint, LinesFillTint and
// SavedCursors built first). Its object also gives the deleting dtor 0x005bcb90 (compiler_generated.txt).

#pragma optimize("t", on)


#include "CXStr.h"

#include "CParamGauge.h"   // the real class

// 0x005bca90
CParamGauge::CParamGauge()
{
    ClassIdx = 0x18;   // CXMLData's +0x08
    ClassName = "Gauge";  // 0x0062b934 (CXMLData's +0x14)

    EQType = 0;
    DrawLinesFill = 0;
    TextOffsetX = 0;
    TextOffsetY = 0;
    GaugeOffsetX = 0;
    GaugeOffsetY = 0x10;
}

#pragma optimize("", on)
