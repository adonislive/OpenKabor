// 0x005c1d40 CGaugeWnd::CGaugeWnd (Mac, MMOBUGS EQClasses.h:1954): builds the CXWnd part (CXWnd::CXWnd 0x00570e20), stores the six
// gauge textures in GaugeTemplate, EQType, the two tints, DrawLinesFill and the text and gauge offsets; LastValue 0, GaugeText and
// PrevGaugeText empty, LastUpdateTime now (GetTickCount, import 0x005e3118), GaugeValue -1, PrevGaugeValue -2; sets style bit 0x800

extern "C" {
    char g_0x0062ffe0[];                                       // EmptyStringValue
    __declspec(dllimport) unsigned long __stdcall GetTickCount();  // CALL [IAT]
}

#include "CXWnd.h"   // the real base, includes CXStr.h
class CTextureAnimation;   // the ctor's 4th-9th parameters (Mac)

#include "CGaugeWnd.h"

// 0x005c1d40
#pragma optimize("t", on)
// Link-steering item, NOT recovered source: an unreferenced ctor overload before the real ctor, so VC6
// emits the vtable and ??_G / ??_E right after it, ahead of the real ctor, as eqgame has them; /OPT:REF drops it.
CGaugeWnd::CGaugeWnd(int) : CXWnd(0, 0, CXRect()) {}
CGaugeWnd::CGaugeWnd(CXWnd* parent, unsigned int wnd, CXRect rect, CTextureAnimation* property1, CTextureAnimation* property2, CTextureAnimation* property3, CTextureAnimation* property4, CTextureAnimation* property5, CTextureAnimation* property6, int styleFlag1, unsigned long styleFlag2, unsigned long styleFlag3, bool buttonState, int styleFlag4, int styleFlag5, int styleFlag6, int styleFlag7)
    : CXWnd(parent, wnd, rect)   // 0x00570e20
{
    GaugeTemplate.Background = property1;
    GaugeTemplate.Fill = property2;
    GaugeTemplate.Lines = property3;
    GaugeTemplate.LinesFill = property4;
    GaugeTemplate.EndCapLeft = property5;
    GaugeTemplate.EndCapRight = property6;
    EQType = styleFlag1;
    FillTint = styleFlag2;
    LinesFillTint = styleFlag3;
    DrawLinesFill = buttonState;
    TextOffsetX = styleFlag4;
    TextOffsetY = styleFlag5;
    GaugeOffsetX = styleFlag6;
    GaugeOffsetY = styleFlag7;
    LastValue = 0.0f;

    GaugeText = g_0x0062ffe0;
    LastUpdateTime = GetTickCount();
    GaugeValue = -1;
    PrevGaugeText = g_0x0062ffe0;
    PrevGaugeValue = -2;

    WindowStyleFlags |= 0x800;
}
#pragma optimize("", on)
