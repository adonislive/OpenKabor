// CGaugeWnd.h -- shared class header.
// Base CXWnd (the ctor 0x005c1d40 calls the CXWnd ctor); `new 0x150`; vtable 0x005ebc20.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). The ctor, the dtor and the overrides are declared;
// the dtor's file keeps a local CGaugeWnd on purpose (it says why: measured).
#ifndef CGAUGEWND_H
#define CGAUGEWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CGaugeDrawTemplate.h"

class CTextureAnimation;
class CParamScreenPiece;   // SetAttributesFromSidl's parameter
class CGaugeWnd : public CXWnd {   // vtable 0x005ebc20
public:
    CGaugeWnd(CXWnd* parent, unsigned int wnd, CXRect rect, CTextureAnimation* property1, CTextureAnimation* property2,
              CTextureAnimation* property3, CTextureAnimation* property4, CTextureAnimation* property5, CTextureAnimation* property6,
              int styleFlag1, unsigned long styleFlag2, unsigned long styleFlag3, bool buttonState,
              int styleFlag4, int styleFlag5, int styleFlag6, int styleFlag7);   // 0x005c1d40 (Mac parameters)
    explicit CGaugeWnd(int);   // link-steering only, see its definition in 0x005c1d40
    virtual ~CGaugeWnd();      // 0x005c1ec0
    void SpecialToolTip();   // 0x005c2d80
    int* CalcLinesFillRect(int* destRect, int* sourceRect, int arg3);   // 0x005c1ff0 (MMOBUGS's CXRect (CXRect*, int) const: 0 of 4, its file's note)
    int* CalcFillRect(int* destRect, int* sourceRect, int percentage);   // 0x005c1f70 (MMOBUGS's CXRect (CXRect*, int) const: 0 of 4, its file's note)
    virtual int Draw();                                                       // 0x005c2080 (override of CXWnd::Draw)
    virtual void SetAttributesFromSidl(CParamScreenPiece*);                                // 0x005c2c10 (override of CXWnd::SetAttributesFromSidl)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005c2cd0 (override of CXWnd::HandleLButtonUp)
    virtual int OnProcessFrame();                                             // 0x005c2d60 (override of CXWnd::OnProcessFrame; vtable +0xac)

    int                EQType;           // +0x0FC  ctor parameter 1; Draw passes it to the value lookup; CalcFillRect tests it; SIDL Gauge EQType
    unsigned long      FillTint;         // +0x100  ctor parameter 2; SIDL Gauge FillTint
    unsigned long      LinesFillTint;    // +0x104  ctor parameter 3; SIDL Gauge LinesFillTint
    unsigned char      DrawLinesFill;    // +0x108  the one bool in the ctor; Draw tests it; SIDL Gauge DrawLinesFill
    char               Unknown109[0x3];  // +0x109  no access found
    int                TextOffsetX;      // +0x10C  Draw: the text rect left = this + client left
    int                TextOffsetY;      // +0x110  Draw: the text rect top = this + client top
    int                GaugeOffsetX;     // +0x114  Draw: the gauge rect left = this + client left; our local drawOffsetX
    int                GaugeOffsetY;     // +0x118  Draw: the gauge rect top; our local drawOffsetY
    float              LastValue;        // +0x11C  our local name lastValue; 3 reads, 2 writes: Draw 0x005c2080, the ctor 0x005c1d40
    CXStr              GaugeText;        // +0x120  SpecialToolTip 0x005c2d80's current text
    unsigned long      LastUpdateTime;   // +0x124  ctor GetTickCount; Draw
    int                GaugeValue;       // +0x128  SpecialToolTip 0x005c2d80's current value; ctor -1
    CXStr              PrevGaugeText;    // +0x12C  SpecialToolTip 0x005c2d80's last shown text
    int                PrevGaugeValue;   // +0x130  SpecialToolTip 0x005c2d80's last shown value; ctor -2
    CGaugeDrawTemplate GaugeTemplate;    // +0x134  the ctor's six textures; the dtor frees its Name

};                                                                // 0x150 bytes

#endif // CGAUGEWND_H
