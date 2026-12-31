#include "CParamSuiteDefaults.h"
#include "CParamStaticFrame.h"
#include "CParamStaticAnimation.h"
#include "CParamFrameTemplate.h"
#include "CParamScrollbarDrawTemplate.h"
#include "CParamListbox.h"
#include "CParamButton.h"
#include "CParamSpellGem.h"
#include "CParamStaticHeader.h"
#include "CParamScreen.h"
#include "CParamTabBox.h"
#include "CParamPage.h"
#include "CParamCombobox.h"
#include "CParamStaticText.h"
#include "CParamLabel.h"
#include "CParamSlider.h"
#include "CParamEditbox.h"
#include "CParamInvSlot.h"
#include "CParamListboxColumn.h"
#include "CParamGauge.h"
#include "CParamSize.h"
#include "CParamScreenPiece.h"
#include "CParamRGB.h"
#include "CParamControl.h"
#include "CParamClass.h"
#include "CParamButtonDrawTemplate.h"
#include "CParamSliderDrawTemplate.h"
#include "CParamPoint.h"
#include "CParamTextureInfo.h"
#include "CParamFrame.h"
#include "CParamUi2DAnimation.h"
#include "CParamGaugeDrawTemplate.h"
#include "CParamSpellGemDrawTemplate.h"
#include "CParamWindowDrawTemplate.h"
#include "CParamStaticScreenPiece.h"
#include "CParamSTMLbox.h"
#include "CXMLData.h"
// 0x005b0160 XMLParamCopy (Mac XMLParamCopy(CParam*, CParam*), a free function): when both are given and of the same type (ClassIdx),
// copies src into dest through the type's assignment (its CParam... operator= or its fields); true then (also for an unknown type),
// false otherwise

#include "CXStr.h"
class CParamFrame;   // ArrayClass2<CParamFrame>::operator= 0x005c13e0

#pragma optimize("t", on)
bool XMLParamCopy(CParam* dest, CParam* src)   // 0x005b0160 (Mac: XMLParamCopy(CParam*, CParam*))
{
    if (dest && src && dest->ClassIdx == src->ClassIdx) {
    switch (dest->ClassIdx) {
    case 0:
        ((CParamClass*)dest)->CXMLData::operator=(*((CParamClass*)src));   // 0x005985b0
        ((CParamClass*)dest)->Item = ((CParamClass*)src)->Item;   // 0x00576140
        return 1;
    case 1:
        ((CParamRGB*)dest)->CParamClass::operator=(*((CParamRGB*)src));   // 0x005984f0
        ((CParamRGB*)dest)->Alpha = ((CParamRGB*)src)->Alpha;
        ((CParamRGB*)dest)->R = ((CParamRGB*)src)->R;
        ((CParamRGB*)dest)->G = ((CParamRGB*)src)->G;
        ((CParamRGB*)dest)->B = ((CParamRGB*)src)->B;
        return 1;
    case 2:
        ((CParamPoint*)dest)->CXMLData::operator=(*((CParamPoint*)src));   // 0x005985b0
        ((CParamPoint*)dest)->X = ((CParamPoint*)src)->X;
        ((CParamPoint*)dest)->Y = ((CParamPoint*)src)->Y;
        return 1;
    case 3:
        ((CParamSize*)dest)->CXMLData::operator=(*((CParamSize*)src));   // 0x005985b0
        ((CParamSize*)dest)->CX = ((CParamSize*)src)->CX;
        ((CParamSize*)dest)->CY = ((CParamSize*)src)->CY;
        return 1;
    case 4:
        ((CParamTextureInfo*)dest)->CParamClass::operator=(*((CParamTextureInfo*)src));   // 0x005984f0
        ((CParamTextureInfo*)dest)->Size = ((CParamTextureInfo*)src)->Size;   // 0x005afce0
        ((CParamTextureInfo*)dest)->SavedCursors = ((CParamTextureInfo*)src)->SavedCursors;   // 0x00592040
        return 1;
    case 5:
        ((CParamFrame*)dest)->CParamClass::operator=(*((CParamFrame*)src));   // 0x005984f0
        ((CParamFrame*)dest)->Texture = ((CParamFrame*)src)->Texture;   // 0x00576140
        ((CParamFrame*)dest)->Location = ((CParamFrame*)src)->Location;   // 0x005afce0
        ((CParamFrame*)dest)->Size = ((CParamFrame*)src)->Size;   // 0x005afce0
        ((CParamFrame*)dest)->Hotspot = ((CParamFrame*)src)->Hotspot;   // 0x005afce0
        ((CParamFrame*)dest)->Duration = ((CParamFrame*)src)->Duration;
        ((CParamFrame*)dest)->Shading = ((CParamFrame*)src)->Shading;   // 0x0059d0e0
        ((CParamFrame*)dest)->Specular = ((CParamFrame*)src)->Specular;   // 0x0059d0e0
        ((CParamFrame*)dest)->SavedCursors = ((CParamFrame*)src)->SavedCursors;   // 0x00592040
        return 1;
    case 6:
        ((CParamUi2DAnimation*)dest)->CParamClass::operator=(*((CParamUi2DAnimation*)src));   // 0x005984f0
        ((CParamUi2DAnimation*)dest)->Cycle = ((CParamUi2DAnimation*)src)->Cycle;
        ((CParamUi2DAnimation*)dest)->Grid = ((CParamUi2DAnimation*)src)->Grid;
        ((CParamUi2DAnimation*)dest)->Vertical = ((CParamUi2DAnimation*)src)->Vertical;
        ((CParamUi2DAnimation*)dest)->CellWidth = ((CParamUi2DAnimation*)src)->CellWidth;
        ((CParamUi2DAnimation*)dest)->CellHeight = ((CParamUi2DAnimation*)src)->CellHeight;
        ((CParamUi2DAnimation*)dest)->Frames = ((CParamUi2DAnimation*)src)->Frames;   // 0x005c13e0
        ((CParamUi2DAnimation*)dest)->SavedCursors = ((CParamUi2DAnimation*)src)->SavedCursors;   // 0x00592040
        return 1;
    case 7:
        ((CParamButtonDrawTemplate*)dest)->CParamClass::operator=(*((CParamButtonDrawTemplate*)src));   // 0x005984f0
        ((CParamButtonDrawTemplate*)dest)->Normal = ((CParamButtonDrawTemplate*)src)->Normal;
        ((CParamButtonDrawTemplate*)dest)->Pressed = ((CParamButtonDrawTemplate*)src)->Pressed;
        ((CParamButtonDrawTemplate*)dest)->Flyby = ((CParamButtonDrawTemplate*)src)->Flyby;
        ((CParamButtonDrawTemplate*)dest)->Disabled = ((CParamButtonDrawTemplate*)src)->Disabled;
        ((CParamButtonDrawTemplate*)dest)->PressedFlyby = ((CParamButtonDrawTemplate*)src)->PressedFlyby;
        ((CParamButtonDrawTemplate*)dest)->NormalDecal = ((CParamButtonDrawTemplate*)src)->NormalDecal;
        ((CParamButtonDrawTemplate*)dest)->PressedDecal = ((CParamButtonDrawTemplate*)src)->PressedDecal;
        ((CParamButtonDrawTemplate*)dest)->FlybyDecal = ((CParamButtonDrawTemplate*)src)->FlybyDecal;
        ((CParamButtonDrawTemplate*)dest)->DisabledDecal = ((CParamButtonDrawTemplate*)src)->DisabledDecal;
        ((CParamButtonDrawTemplate*)dest)->PressedFlybyDecal = ((CParamButtonDrawTemplate*)src)->PressedFlybyDecal;
        return 1;
    case 8:
        ((CParamGaugeDrawTemplate*)dest)->CParamClass::operator=(*((CParamGaugeDrawTemplate*)src));   // 0x005984f0
        ((CParamGaugeDrawTemplate*)dest)->Background = ((CParamGaugeDrawTemplate*)src)->Background;
        ((CParamGaugeDrawTemplate*)dest)->Fill = ((CParamGaugeDrawTemplate*)src)->Fill;
        ((CParamGaugeDrawTemplate*)dest)->Lines = ((CParamGaugeDrawTemplate*)src)->Lines;
        ((CParamGaugeDrawTemplate*)dest)->LinesFill = ((CParamGaugeDrawTemplate*)src)->LinesFill;
        ((CParamGaugeDrawTemplate*)dest)->EndCapRight = ((CParamGaugeDrawTemplate*)src)->EndCapRight;
        ((CParamGaugeDrawTemplate*)dest)->EndCapLeft = ((CParamGaugeDrawTemplate*)src)->EndCapLeft;
        return 1;
    case 9:
        ((CParamSpellGemDrawTemplate*)dest)->CParamClass::operator=(*((CParamSpellGemDrawTemplate*)src));   // 0x005984f0
        ((CParamSpellGemDrawTemplate*)dest)->Holder = ((CParamSpellGemDrawTemplate*)src)->Holder;
        ((CParamSpellGemDrawTemplate*)dest)->Background = ((CParamSpellGemDrawTemplate*)src)->Background;
        ((CParamSpellGemDrawTemplate*)dest)->Highlight = ((CParamSpellGemDrawTemplate*)src)->Highlight;
        return 1;
    case 0xa:
        ((CParamFrameTemplate*)dest)->CParamClass::operator=(*((CParamFrameTemplate*)src));   // 0x005984f0
        ((CParamFrameTemplate*)dest)->TopLeft = ((CParamFrameTemplate*)src)->TopLeft;
        ((CParamFrameTemplate*)dest)->Top = ((CParamFrameTemplate*)src)->Top;
        ((CParamFrameTemplate*)dest)->TopRight = ((CParamFrameTemplate*)src)->TopRight;
        ((CParamFrameTemplate*)dest)->RightTop = ((CParamFrameTemplate*)src)->RightTop;
        ((CParamFrameTemplate*)dest)->Right = ((CParamFrameTemplate*)src)->Right;
        ((CParamFrameTemplate*)dest)->RightBottom = ((CParamFrameTemplate*)src)->RightBottom;
        ((CParamFrameTemplate*)dest)->BottomRight = ((CParamFrameTemplate*)src)->BottomRight;
        ((CParamFrameTemplate*)dest)->Bottom = ((CParamFrameTemplate*)src)->Bottom;
        ((CParamFrameTemplate*)dest)->BottomLeft = ((CParamFrameTemplate*)src)->BottomLeft;
        ((CParamFrameTemplate*)dest)->LeftTop = ((CParamFrameTemplate*)src)->LeftTop;
        ((CParamFrameTemplate*)dest)->Left = ((CParamFrameTemplate*)src)->Left;
        ((CParamFrameTemplate*)dest)->LeftBottom = ((CParamFrameTemplate*)src)->LeftBottom;
        ((CParamFrameTemplate*)dest)->Middle = ((CParamFrameTemplate*)src)->Middle;
        ((CParamFrameTemplate*)dest)->OverlapLeft = ((CParamFrameTemplate*)src)->OverlapLeft;
        ((CParamFrameTemplate*)dest)->OverlapTop = ((CParamFrameTemplate*)src)->OverlapTop;
        ((CParamFrameTemplate*)dest)->OverlapRight = ((CParamFrameTemplate*)src)->OverlapRight;
        ((CParamFrameTemplate*)dest)->OverlapBottom = ((CParamFrameTemplate*)src)->OverlapBottom;
        return 1;
    case 0xb:
        ((CParamScrollbarDrawTemplate*)dest)->CParamClass::operator=(*((CParamScrollbarDrawTemplate*)src));   // 0x005984f0
        ((CParamScrollbarDrawTemplate*)dest)->UpButton = ((CParamScrollbarDrawTemplate*)src)->UpButton;   // 0x00598440
        ((CParamScrollbarDrawTemplate*)dest)->DownButton = ((CParamScrollbarDrawTemplate*)src)->DownButton;   // 0x00598440
        ((CParamScrollbarDrawTemplate*)dest)->Thumb = ((CParamScrollbarDrawTemplate*)src)->Thumb;   // 0x00598380
        ((CParamScrollbarDrawTemplate*)dest)->MiddleTextureInfo = ((CParamScrollbarDrawTemplate*)src)->MiddleTextureInfo;   // 0x00576140
        ((CParamScrollbarDrawTemplate*)dest)->MiddleTint = ((CParamScrollbarDrawTemplate*)src)->MiddleTint;   // 0x00598540
        ((CParamScrollbarDrawTemplate*)dest)->SavedCursors = ((CParamScrollbarDrawTemplate*)src)->SavedCursors;   // 0x00592040
        return 1;
    case 0xc:
        ((CParamWindowDrawTemplate*)dest)->CParamClass::operator=(*((CParamWindowDrawTemplate*)src));   // 0x005984f0
        ((CParamWindowDrawTemplate*)dest)->Background = ((CParamWindowDrawTemplate*)src)->Background;
        ((CParamWindowDrawTemplate*)dest)->VSBTemplate = ((CParamWindowDrawTemplate*)src)->VSBTemplate;   // 0x005981d0
        ((CParamWindowDrawTemplate*)dest)->HSBTemplate = ((CParamWindowDrawTemplate*)src)->HSBTemplate;   // 0x005981d0
        ((CParamWindowDrawTemplate*)dest)->CloseBox = ((CParamWindowDrawTemplate*)src)->CloseBox;   // 0x00598440
        ((CParamWindowDrawTemplate*)dest)->MinimizeBox = ((CParamWindowDrawTemplate*)src)->MinimizeBox;   // 0x00598440
        ((CParamWindowDrawTemplate*)dest)->TileBox = ((CParamWindowDrawTemplate*)src)->TileBox;   // 0x00598440
        ((CParamWindowDrawTemplate*)dest)->Border = ((CParamWindowDrawTemplate*)src)->Border;   // 0x00598380
        ((CParamWindowDrawTemplate*)dest)->Titlebar = ((CParamWindowDrawTemplate*)src)->Titlebar;   // 0x00598380
        ((CParamWindowDrawTemplate*)dest)->SavedCursors = ((CParamWindowDrawTemplate*)src)->SavedCursors;   // 0x00592040
        return 1;
    case 0xd:
        ((CParamSliderDrawTemplate*)dest)->operator=(*(CParamSliderDrawTemplate*)src);   // 0x005b06d0
        return 1;
    case 0xe:
        ((CParamScreenPiece*)dest)->CParamScreenPiece::operator=(*((CParamScreenPiece*)src));   // 0x005afe00
        return 1;
    case 0xf:
        ((CParamStaticScreenPiece*)dest)->CParamScreenPiece::operator=(*((CParamStaticScreenPiece*)src));   // 0x005afe00
        ((CParamStaticScreenPiece*)dest)->AutoDraw = ((CParamStaticScreenPiece*)src)->AutoDraw;
        return 1;
    case 0x10:
        ((CParamStaticAnimation*)dest)->operator=(*(CParamStaticAnimation*)src);   // 0x005b0840
        return 1;
    case 0x11:
        ((CParamStaticText*)dest)->operator=(*(CParamStaticText*)src);   // 0x005b09d0
        return 1;
    case 0x12:
        ((CParamStaticFrame*)dest)->operator=(*(CParamStaticFrame*)src);   // 0x005b0840 (CParamStaticFrame::operator=, folded)
        return 1;
    case 0x13:
        ((CParamStaticHeader*)dest)->operator=(*(CParamStaticHeader*)src);   // 0x005b0b80
        return 1;
    case 0x15:
        ((CParamListboxColumn*)dest)->operator=(*(CParamListboxColumn*)src);   // 0x005b0db0
        return 1;
    case 0x16:
        ((CParamListbox*)dest)->operator=(*(CParamListbox*)src);   // 0x005b0e30
        return 1;
    case 0x17:
        ((CParamButton*)dest)->operator=(*(CParamButton*)src);   // 0x005b1080
        return 1;
    case 0x18:
        ((CParamGauge*)dest)->operator=(*(CParamGauge*)src);   // 0x005b12e0
        return 1;
    case 0x19:
        ((CParamSpellGem*)dest)->operator=(*(CParamSpellGem*)src);   // 0x005b14b0
        return 1;
    case 0x1a:
        ((CParamInvSlot*)dest)->operator=(*(CParamInvSlot*)src);   // 0x005b16f0
        return 1;
    case 0x1b:
        ((CParamEditbox*)dest)->operator=(*(CParamEditbox*)src);   // 0x005b1890
        return 1;
    case 0x1c:
        ((CParamSlider*)dest)->operator=(*(CParamSlider*)src);   // 0x005b1a00
        return 1;
    case 0x1d:
        ((CParamLabel*)dest)->operator=(*(CParamLabel*)src);   // 0x005b1b70
        return 1;
    case 0x14:
    case 0x1e:
        ((CParamSTMLbox*)dest)->CParamControl::operator=(*((CParamSTMLbox*)src));   // 0x005affd0
        return 1;
    case 0x1f:
        ((CParamCombobox*)dest)->operator=(*(CParamCombobox*)src);   // 0x005b1d10
        return 1;
    case 0x20:
        ((CParamPage*)dest)->operator=(*(CParamPage*)src);   // 0x005b1ee0
        return 1;
    case 0x21:
        ((CParamTabBox*)dest)->operator=(*(CParamTabBox*)src);   // 0x005b20e0
        return 1;
    case 0x22:
        ((CParamScreen*)dest)->operator=(*(CParamScreen*)src);   // 0x005b22c0
        return 1;
    case 0x23:
        ((CParamSuiteDefaults*)dest)->operator=(*(CParamSuiteDefaults*)src);   // 0x005b24c0
        return 1;
    default:
        return 1;
    }
    }
    return 0;
}
#pragma optimize("", on)
