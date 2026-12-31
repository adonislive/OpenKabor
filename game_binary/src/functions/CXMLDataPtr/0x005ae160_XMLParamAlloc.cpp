// 0x005ae160 XMLParamAlloc (Mac XMLParamAlloc(int, const CParam*), a free function): makes the CParam... of the type (0 to 0x23),
// a copy of source when one is given (its fields, inline), and sets its ClassIdx and class name
// ("Class", "RGB", ...; CXStr::operator= 0x00576190); 0 for another type or when new fails
// Source shape: the result kept as a typed CParam* (res[0]), so the new's cleanup keeps its EH frame

#include "CXStr.h"
// Left on purpose: the definer's declaration -- 0x0059cee0 (ArrayClass2/0x0059cee0_ArrayClass2_int_operator=.cpp) is still defined on ArrayClass2_b under that link name (name_va.txt), so the call goes through it.
struct ArrayClass2_b {   // definer's declaration (?copyArrayClassData@ArrayClass2_b@@QAEPAXPAU1@@Z)
    void* copyArrayClassData(ArrayClass2_b* src);   // 0x0059cee0
};
class CParamListboxColumn;   // ArrayClass2<CParamListboxColumn>::operator= 0x005c15c0

// the 36 classes (each derives from CParam, so `res[0] = new CParam...` is an implicit upcast)
#include "CParamClass.h"
#include "CParamRGB.h"
#include "CParamPoint.h"
#include "CParamSize.h"
#include "CParamTextureInfo.h"
#include "CParamFrame.h"
#include "CParamUi2DAnimation.h"
#include "CParamButtonDrawTemplate.h"
#include "CParamGaugeDrawTemplate.h"
#include "CParamSpellGemDrawTemplate.h"
#include "CParamFrameTemplate.h"
#include "CParamScrollbarDrawTemplate.h"
#include "CParamWindowDrawTemplate.h"
#include "CParamSliderDrawTemplate.h"
#include "CParamScreenPiece.h"
#include "CParamStaticScreenPiece.h"
#include "CParamStaticAnimation.h"
#include "CParamStaticText.h"
#include "CParamStaticFrame.h"
#include "CParamStaticHeader.h"
#include "CParamControl.h"
#include "CParamListboxColumn.h"
#include "CParamListbox.h"
#include "CParamButton.h"
#include "CParamGauge.h"
#include "CParamSpellGem.h"
#include "CParamInvSlot.h"
#include "CParamEditbox.h"
#include "CParamSlider.h"
#include "CParamLabel.h"
#include "CParamSTMLbox.h"
#include "CParamCombobox.h"
#include "CParamPage.h"
#include "CParamTabBox.h"
#include "CParamScreen.h"
#include "CParamSuiteDefaults.h"


extern "C" int g_ctx_pad_XMLParamAlloc(int a, int b) { return a * b + 1; }   // 0x005ae160; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#include "CXMLData.h"
#include "ArrayClass2.h"   // ArrayClass2<T>::operator= (declared only: 0x00592040 / 0x005924b0)
#pragma optimize("t", on)

// Source shape: the pad g_ctx_pad_XMLParamAlloc above, first in the file; without it the 36 case tails are duplicated, not shared

CParam* XMLParamAlloc(int type, const CParam* source)   // 0x005ae160 (Mac: XMLParamAlloc(int, const CParam*))
{
    int zero = 0;
    CParam* res[1]; res[0] = (CParam*)zero;
    const CParam* src = source;

    switch (type) {
    case 0:
        res[0] = new CParamClass;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamClass*)res[0])->RefCount = ((CParamClass*)src)->RefCount; ((CParamClass*)res[0])->ClassIdx = ((CParamClass*)src)->ClassIdx; ((CParamClass*)res[0])->ItemIdx = ((CParamClass*)src)->ItemIdx; ((CParamClass*)res[0])->Unknown10 = ((CParamClass*)src)->Unknown10; ((CParamClass*)res[0])->ClassName = ((CParamClass*)src)->ClassName; ((CParamClass*)res[0])->ItemName = ((CParamClass*)src)->ItemName; ((CParamClass*)res[0])->Item = ((CParamClass*)src)->Item; }
        ((CParamClass*)res[0])->ClassIdx = (0);
        ((CParamClass*)res[0])->ClassName = "Class";  // 0x005fdd90
        break;
    case 1:
        res[0] = new CParamRGB;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamRGB*)res[0])->RefCount = ((CParamRGB*)src)->RefCount; ((CParamRGB*)res[0])->ClassIdx = ((CParamRGB*)src)->ClassIdx; ((CParamRGB*)res[0])->ItemIdx = ((CParamRGB*)src)->ItemIdx; ((CParamRGB*)res[0])->Unknown10 = ((CParamRGB*)src)->Unknown10; ((CParamRGB*)res[0])->ClassName = ((CParamRGB*)src)->ClassName; ((CParamRGB*)res[0])->ItemName = ((CParamRGB*)src)->ItemName; ((CParamRGB*)res[0])->Item = ((CParamRGB*)src)->Item; ((CParamRGB*)res[0])->Alpha = ((CParamRGB*)src)->Alpha; ((CParamRGB*)res[0])->R = ((CParamRGB*)src)->R; ((CParamRGB*)res[0])->G = ((CParamRGB*)src)->G; ((CParamRGB*)res[0])->B = ((CParamRGB*)src)->B; }
        ((CParamRGB*)res[0])->ClassIdx = (1);
        ((CParamRGB*)res[0])->ClassName = "RGB";  // 0x0062ba80
        break;
    case 2:
        res[0] = new CParamPoint;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamPoint*)res[0])->RefCount = ((CParamPoint*)src)->RefCount; ((CParamPoint*)res[0])->ClassIdx = ((CParamPoint*)src)->ClassIdx; ((CParamPoint*)res[0])->ItemIdx = ((CParamPoint*)src)->ItemIdx; ((CParamPoint*)res[0])->Unknown10 = ((CParamPoint*)src)->Unknown10; ((CParamPoint*)res[0])->ClassName = ((CParamPoint*)src)->ClassName; ((CParamPoint*)res[0])->ItemName = ((CParamPoint*)src)->ItemName; ((CParamPoint*)res[0])->X = ((CParamPoint*)src)->X; ((CParamPoint*)res[0])->Y = ((CParamPoint*)src)->Y; }
        ((CParamPoint*)res[0])->ClassIdx = (2);
        ((CParamPoint*)res[0])->ClassName = "Point";  // 0x0062ba78
        break;
    case 3:
        res[0] = new CParamSize;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamSize*)res[0])->RefCount = ((CParamSize*)src)->RefCount; ((CParamSize*)res[0])->ClassIdx = ((CParamSize*)src)->ClassIdx; ((CParamSize*)res[0])->ItemIdx = ((CParamSize*)src)->ItemIdx; ((CParamSize*)res[0])->Unknown10 = ((CParamSize*)src)->Unknown10; ((CParamSize*)res[0])->ClassName = ((CParamSize*)src)->ClassName; ((CParamSize*)res[0])->ItemName = ((CParamSize*)src)->ItemName; ((CParamSize*)res[0])->CX = ((CParamSize*)src)->CX; ((CParamSize*)res[0])->CY = ((CParamSize*)src)->CY; }
        ((CParamSize*)res[0])->ClassIdx = (3);
        ((CParamSize*)res[0])->ClassName = "Size";  // 0x0062ba70
        break;
    case 4:
        res[0] = new CParamTextureInfo;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamTextureInfo*)res[0])->CXMLData::operator=(*((CParamTextureInfo*)src)); ((CParamTextureInfo*)res[0])->Item = ((CParamTextureInfo*)src)->Item; { CParamSize* s_ = &((CParamTextureInfo*)src)->Size; CParamSize* d_ = &((CParamTextureInfo*)res[0])->Size; d_->CXMLData::operator=(*s_); d_->CX = s_->CX; d_->CY = s_->CY; } ((CParamTextureInfo*)res[0])->SavedCursors = ((CParamTextureInfo*)src)->SavedCursors; }
        ((CParamTextureInfo*)res[0])->ClassIdx = (4);
        ((CParamTextureInfo*)res[0])->ClassName = "TextureInfo";   // 0x0062ba64
        break;
    case 5:
        res[0] = new CParamFrame;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamFrame*)res[0])->CXMLData::operator=(*((CParamFrame*)src)); ((CParamFrame*)res[0])->Item = ((CParamFrame*)src)->Item; ((CParamFrame*)res[0])->Texture = ((CParamFrame*)src)->Texture; { CParamPoint* s_ = &((CParamFrame*)src)->Location; CParamPoint* d_ = &((CParamFrame*)res[0])->Location; d_->CXMLData::operator=(*s_); d_->X = s_->X; d_->Y = s_->Y; } { CParamSize* s_ = &((CParamFrame*)src)->Size; CParamSize* d_ = &((CParamFrame*)res[0])->Size; d_->CXMLData::operator=(*s_); d_->CX = s_->CX; d_->CY = s_->CY; } ((CParamFrame*)res[0])->Hotspot = ((CParamFrame*)src)->Hotspot; ((CParamFrame*)res[0])->Duration = ((CParamFrame*)src)->Duration; ((CParamFrame*)res[0])->Shading = ((CParamFrame*)src)->Shading; ((CParamFrame*)res[0])->Specular = ((CParamFrame*)src)->Specular; ((CParamFrame*)res[0])->SavedCursors = ((CParamFrame*)src)->SavedCursors; }
        ((CParamFrame*)res[0])->ClassIdx = (5);
        ((CParamFrame*)res[0])->ClassName = "Frame";  // 0x0062ba5c
        break;
    case 6:
        res[0] = new CParamUi2DAnimation;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamUi2DAnimation*)res[0])->CXMLData::operator=(*((CParamUi2DAnimation*)src)); ((CParamUi2DAnimation*)res[0])->Item = ((CParamUi2DAnimation*)src)->Item; ((CParamUi2DAnimation*)res[0])->Cycle = ((CParamUi2DAnimation*)src)->Cycle; ((CParamUi2DAnimation*)res[0])->Grid = ((CParamUi2DAnimation*)src)->Grid; ((CParamUi2DAnimation*)res[0])->Vertical = ((CParamUi2DAnimation*)src)->Vertical; ((CParamUi2DAnimation*)res[0])->CellWidth = ((CParamUi2DAnimation*)src)->CellWidth; ((CParamUi2DAnimation*)res[0])->CellHeight = ((CParamUi2DAnimation*)src)->CellHeight; ((CParamUi2DAnimation*)res[0])->Frames = ((CParamUi2DAnimation*)src)->Frames; ((CParamUi2DAnimation*)res[0])->SavedCursors = ((CParamUi2DAnimation*)src)->SavedCursors; }
        ((CParamUi2DAnimation*)res[0])->ClassIdx = (6);
        ((CParamUi2DAnimation*)res[0])->ClassName = "Ui2DAnimation";   // 0x0062ba4c
        break;
    case 7:
        res[0] = new CParamButtonDrawTemplate;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamButtonDrawTemplate*)res[0])->RefCount = ((CParamButtonDrawTemplate*)src)->RefCount; ((CParamButtonDrawTemplate*)res[0])->ClassIdx = ((CParamButtonDrawTemplate*)src)->ClassIdx; ((CParamButtonDrawTemplate*)res[0])->ItemIdx = ((CParamButtonDrawTemplate*)src)->ItemIdx; ((CParamButtonDrawTemplate*)res[0])->Unknown10 = ((CParamButtonDrawTemplate*)src)->Unknown10; ((CParamButtonDrawTemplate*)res[0])->ClassName = ((CParamButtonDrawTemplate*)src)->ClassName; ((CParamButtonDrawTemplate*)res[0])->ItemName = ((CParamButtonDrawTemplate*)src)->ItemName; ((CParamButtonDrawTemplate*)res[0])->Item = ((CParamButtonDrawTemplate*)src)->Item; ((CParamButtonDrawTemplate*)res[0])->Normal = ((CParamButtonDrawTemplate*)src)->Normal; ((CParamButtonDrawTemplate*)res[0])->Pressed = ((CParamButtonDrawTemplate*)src)->Pressed; ((CParamButtonDrawTemplate*)res[0])->Flyby = ((CParamButtonDrawTemplate*)src)->Flyby; ((CParamButtonDrawTemplate*)res[0])->Disabled = ((CParamButtonDrawTemplate*)src)->Disabled; ((CParamButtonDrawTemplate*)res[0])->PressedFlyby = ((CParamButtonDrawTemplate*)src)->PressedFlyby; ((CParamButtonDrawTemplate*)res[0])->NormalDecal = ((CParamButtonDrawTemplate*)src)->NormalDecal; ((CParamButtonDrawTemplate*)res[0])->PressedDecal = ((CParamButtonDrawTemplate*)src)->PressedDecal; ((CParamButtonDrawTemplate*)res[0])->FlybyDecal = ((CParamButtonDrawTemplate*)src)->FlybyDecal; ((CParamButtonDrawTemplate*)res[0])->DisabledDecal = ((CParamButtonDrawTemplate*)src)->DisabledDecal; ((CParamButtonDrawTemplate*)res[0])->PressedFlybyDecal = ((CParamButtonDrawTemplate*)src)->PressedFlybyDecal; }
        ((CParamButtonDrawTemplate*)res[0])->ClassIdx = (7);
        ((CParamButtonDrawTemplate*)res[0])->ClassName = "ButtonDrawTemplate";  // 0x0062ba38
        break;
    case 8:
        res[0] = new CParamGaugeDrawTemplate;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamGaugeDrawTemplate*)res[0])->RefCount = ((CParamGaugeDrawTemplate*)src)->RefCount; ((CParamGaugeDrawTemplate*)res[0])->ClassIdx = ((CParamGaugeDrawTemplate*)src)->ClassIdx; ((CParamGaugeDrawTemplate*)res[0])->ItemIdx = ((CParamGaugeDrawTemplate*)src)->ItemIdx; ((CParamGaugeDrawTemplate*)res[0])->Unknown10 = ((CParamGaugeDrawTemplate*)src)->Unknown10; ((CParamGaugeDrawTemplate*)res[0])->ClassName = ((CParamGaugeDrawTemplate*)src)->ClassName; ((CParamGaugeDrawTemplate*)res[0])->ItemName = ((CParamGaugeDrawTemplate*)src)->ItemName; ((CParamGaugeDrawTemplate*)res[0])->Item = ((CParamGaugeDrawTemplate*)src)->Item; ((CParamGaugeDrawTemplate*)res[0])->Background = ((CParamGaugeDrawTemplate*)src)->Background; ((CParamGaugeDrawTemplate*)res[0])->Fill = ((CParamGaugeDrawTemplate*)src)->Fill; ((CParamGaugeDrawTemplate*)res[0])->Lines = ((CParamGaugeDrawTemplate*)src)->Lines; ((CParamGaugeDrawTemplate*)res[0])->LinesFill = ((CParamGaugeDrawTemplate*)src)->LinesFill; ((CParamGaugeDrawTemplate*)res[0])->EndCapRight = ((CParamGaugeDrawTemplate*)src)->EndCapRight; ((CParamGaugeDrawTemplate*)res[0])->EndCapLeft = ((CParamGaugeDrawTemplate*)src)->EndCapLeft; }
        ((CParamGaugeDrawTemplate*)res[0])->ClassIdx = (8);
        ((CParamGaugeDrawTemplate*)res[0])->ClassName = "GaugeDrawTemplate";   // 0x0062ba24
        break;
    case 9:
        res[0] = new CParamSpellGemDrawTemplate;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamSpellGemDrawTemplate*)res[0])->RefCount = ((CParamSpellGemDrawTemplate*)src)->RefCount; ((CParamSpellGemDrawTemplate*)res[0])->ClassIdx = ((CParamSpellGemDrawTemplate*)src)->ClassIdx; ((CParamSpellGemDrawTemplate*)res[0])->ItemIdx = ((CParamSpellGemDrawTemplate*)src)->ItemIdx; ((CParamSpellGemDrawTemplate*)res[0])->Unknown10 = ((CParamSpellGemDrawTemplate*)src)->Unknown10; ((CParamSpellGemDrawTemplate*)res[0])->ClassName = ((CParamSpellGemDrawTemplate*)src)->ClassName; ((CParamSpellGemDrawTemplate*)res[0])->ItemName = ((CParamSpellGemDrawTemplate*)src)->ItemName; ((CParamSpellGemDrawTemplate*)res[0])->Item = ((CParamSpellGemDrawTemplate*)src)->Item; ((CParamSpellGemDrawTemplate*)res[0])->Holder = ((CParamSpellGemDrawTemplate*)src)->Holder; ((CParamSpellGemDrawTemplate*)res[0])->Background = ((CParamSpellGemDrawTemplate*)src)->Background; ((CParamSpellGemDrawTemplate*)res[0])->Highlight = ((CParamSpellGemDrawTemplate*)src)->Highlight; }
        ((CParamSpellGemDrawTemplate*)res[0])->ClassIdx = (9);
        ((CParamSpellGemDrawTemplate*)res[0])->ClassName = "SpellGemDrawTemplate";   // 0x0062ba0c
        break;
    case 0xa:
        res[0] = new CParamFrameTemplate;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamFrameTemplate*)res[0])->CXMLData::operator=(*((CParamFrameTemplate*)src)); ((CParamFrameTemplate*)res[0])->Item = ((CParamFrameTemplate*)src)->Item; ((CParamFrameTemplate*)res[0])->TopLeft = ((CParamFrameTemplate*)src)->TopLeft; ((CParamFrameTemplate*)res[0])->Top = ((CParamFrameTemplate*)src)->Top; ((CParamFrameTemplate*)res[0])->TopRight = ((CParamFrameTemplate*)src)->TopRight; ((CParamFrameTemplate*)res[0])->RightTop = ((CParamFrameTemplate*)src)->RightTop; ((CParamFrameTemplate*)res[0])->Right = ((CParamFrameTemplate*)src)->Right; ((CParamFrameTemplate*)res[0])->RightBottom = ((CParamFrameTemplate*)src)->RightBottom; ((CParamFrameTemplate*)res[0])->BottomRight = ((CParamFrameTemplate*)src)->BottomRight; ((CParamFrameTemplate*)res[0])->Bottom = ((CParamFrameTemplate*)src)->Bottom; ((CParamFrameTemplate*)res[0])->BottomLeft = ((CParamFrameTemplate*)src)->BottomLeft; ((CParamFrameTemplate*)res[0])->LeftTop = ((CParamFrameTemplate*)src)->LeftTop; ((CParamFrameTemplate*)res[0])->Left = ((CParamFrameTemplate*)src)->Left; ((CParamFrameTemplate*)res[0])->LeftBottom = ((CParamFrameTemplate*)src)->LeftBottom; ((CParamFrameTemplate*)res[0])->Middle = ((CParamFrameTemplate*)src)->Middle; ((CParamFrameTemplate*)res[0])->OverlapLeft = ((CParamFrameTemplate*)src)->OverlapLeft; ((CParamFrameTemplate*)res[0])->OverlapTop = ((CParamFrameTemplate*)src)->OverlapTop; ((CParamFrameTemplate*)res[0])->OverlapRight = ((CParamFrameTemplate*)src)->OverlapRight; ((CParamFrameTemplate*)res[0])->OverlapBottom = ((CParamFrameTemplate*)src)->OverlapBottom; }
        ((CParamFrameTemplate*)res[0])->ClassIdx = (0xa);
        ((CParamFrameTemplate*)res[0])->ClassName = "FrameTemplate";  // 0x0062b9fc
        break;
    case 0xb:
        res[0] = new CParamScrollbarDrawTemplate;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamScrollbarDrawTemplate*)res[0])->CXMLData::operator=(*((CParamScrollbarDrawTemplate*)src)); ((CParamScrollbarDrawTemplate*)res[0])->Item = ((CParamScrollbarDrawTemplate*)src)->Item; ((CParamScrollbarDrawTemplate*)res[0])->UpButton = ((CParamScrollbarDrawTemplate*)src)->UpButton; ((CParamScrollbarDrawTemplate*)res[0])->DownButton = ((CParamScrollbarDrawTemplate*)src)->DownButton; ((CParamScrollbarDrawTemplate*)res[0])->Thumb = ((CParamScrollbarDrawTemplate*)src)->Thumb; ((CParamScrollbarDrawTemplate*)res[0])->MiddleTextureInfo = ((CParamScrollbarDrawTemplate*)src)->MiddleTextureInfo; { CParamRGB* s_ = &((CParamScrollbarDrawTemplate*)src)->MiddleTint; CParamRGB* d_ = &((CParamScrollbarDrawTemplate*)res[0])->MiddleTint; d_->CParamClass::operator=(*s_); d_->Alpha = s_->Alpha; d_->R = s_->R; d_->G = s_->G; d_->B = s_->B; } ((CParamScrollbarDrawTemplate*)res[0])->SavedCursors = ((CParamScrollbarDrawTemplate*)src)->SavedCursors; }
        ((CParamScrollbarDrawTemplate*)res[0])->ClassIdx = (0xb);
        ((CParamScrollbarDrawTemplate*)res[0])->ClassName = "ScrollbarDrawTemplate";  // 0x0062b9e4
        break;
    case 0xc:
        res[0] = new CParamWindowDrawTemplate;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamWindowDrawTemplate*)res[0])->CXMLData::operator=(*((CParamWindowDrawTemplate*)src)); ((CParamWindowDrawTemplate*)res[0])->Item = ((CParamWindowDrawTemplate*)src)->Item; ((CParamWindowDrawTemplate*)res[0])->Background = ((CParamWindowDrawTemplate*)src)->Background; ((CParamWindowDrawTemplate*)res[0])->VSBTemplate = ((CParamWindowDrawTemplate*)src)->VSBTemplate; ((CParamWindowDrawTemplate*)res[0])->HSBTemplate = ((CParamWindowDrawTemplate*)src)->HSBTemplate; ((CParamWindowDrawTemplate*)res[0])->CloseBox = ((CParamWindowDrawTemplate*)src)->CloseBox; ((CParamWindowDrawTemplate*)res[0])->MinimizeBox = ((CParamWindowDrawTemplate*)src)->MinimizeBox; ((CParamWindowDrawTemplate*)res[0])->TileBox = ((CParamWindowDrawTemplate*)src)->TileBox; ((CParamWindowDrawTemplate*)res[0])->Border = ((CParamWindowDrawTemplate*)src)->Border; ((CParamWindowDrawTemplate*)res[0])->Titlebar = ((CParamWindowDrawTemplate*)src)->Titlebar; ((CParamWindowDrawTemplate*)res[0])->SavedCursors = ((CParamWindowDrawTemplate*)src)->SavedCursors; }
        ((CParamWindowDrawTemplate*)res[0])->ClassIdx = (0xc);
        ((CParamWindowDrawTemplate*)res[0])->ClassName = "WindowDrawTemplate";  // 0x0062b9d0
        break;
    case 0xd:
        res[0] = new CParamSliderDrawTemplate;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamSliderDrawTemplate*)res[0])->CXMLData::operator=(*((CParamSliderDrawTemplate*)src)); ((CParamSliderDrawTemplate*)res[0])->Item = ((CParamSliderDrawTemplate*)src)->Item; ((CParamSliderDrawTemplate*)res[0])->Thumb = ((CParamSliderDrawTemplate*)src)->Thumb; ((CParamSliderDrawTemplate*)res[0])->Background = ((CParamSliderDrawTemplate*)src)->Background; ((CParamSliderDrawTemplate*)res[0])->EndCapRight = ((CParamSliderDrawTemplate*)src)->EndCapRight; ((CParamSliderDrawTemplate*)res[0])->EndCapLeft = ((CParamSliderDrawTemplate*)src)->EndCapLeft; ((CParamSliderDrawTemplate*)res[0])->SavedCursors = ((CParamSliderDrawTemplate*)src)->SavedCursors; }
        ((CParamSliderDrawTemplate*)res[0])->ClassIdx = (0xd);
        ((CParamSliderDrawTemplate*)res[0])->ClassName = "SliderDrawTemplate";   // 0x0062b9bc
        break;
    case 0xe:
        res[0] = new CParamScreenPiece;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamScreenPiece*)res[0])->CXMLData::operator=(*((CParamScreenPiece*)src)); ((CParamScreenPiece*)res[0])->Item = ((CParamScreenPiece*)src)->Item; ((CParamScreenPiece*)res[0])->ScreenID = ((CParamScreenPiece*)src)->ScreenID; ((CParamScreenPiece*)res[0])->Font = ((CParamScreenPiece*)src)->Font; ((CParamScreenPiece*)res[0])->RelativePosition = ((CParamScreenPiece*)src)->RelativePosition; { CParamPoint* s_ = &((CParamScreenPiece*)src)->Location; CParamPoint* d_ = &((CParamScreenPiece*)res[0])->Location; d_->CXMLData::operator=(*s_); d_->X = s_->X; d_->Y = s_->Y; } ((CParamScreenPiece*)res[0])->Size = ((CParamScreenPiece*)src)->Size; ((CParamScreenPiece*)res[0])->AutoStretch = ((CParamScreenPiece*)src)->AutoStretch; ((CParamScreenPiece*)res[0])->TopAnchorToTop = ((CParamScreenPiece*)src)->TopAnchorToTop; ((CParamScreenPiece*)res[0])->LeftAnchorToLeft = ((CParamScreenPiece*)src)->LeftAnchorToLeft; ((CParamScreenPiece*)res[0])->BottomAnchorToTop = ((CParamScreenPiece*)src)->BottomAnchorToTop; ((CParamScreenPiece*)res[0])->RightAnchorToLeft = ((CParamScreenPiece*)src)->RightAnchorToLeft; ((CParamScreenPiece*)res[0])->TopAnchorOffset = ((CParamScreenPiece*)src)->TopAnchorOffset; ((CParamScreenPiece*)res[0])->BottomAnchorOffset = ((CParamScreenPiece*)src)->BottomAnchorOffset; ((CParamScreenPiece*)res[0])->LeftAnchorOffset = ((CParamScreenPiece*)src)->LeftAnchorOffset; ((CParamScreenPiece*)res[0])->RightAnchorOffset = ((CParamScreenPiece*)src)->RightAnchorOffset; ((CParamScreenPiece*)res[0])->Text = ((CParamScreenPiece*)src)->Text; ((CParamScreenPiece*)res[0])->TextColor = ((CParamScreenPiece*)src)->TextColor; ((CParamScreenPiece*)res[0])->SavedCursors = ((CParamScreenPiece*)src)->SavedCursors; }
        ((CParamScreenPiece*)res[0])->ClassIdx = (0xe);
        ((CParamScreenPiece*)res[0])->ClassName = "ScreenPiece";   // 0x0062b9b0
        break;
    case 0xf:
        res[0] = new CParamStaticScreenPiece;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamStaticScreenPiece*)res[0])->CParamScreenPiece::operator=(*((CParamStaticScreenPiece*)src)); ((CParamStaticScreenPiece*)res[0])->AutoDraw = ((CParamStaticScreenPiece*)src)->AutoDraw; }
        ((CParamStaticScreenPiece*)res[0])->ClassIdx = (0xf);
        ((CParamStaticScreenPiece*)res[0])->ClassName = "StaticScreenPiece";  // 0x0062b99c
        break;
    case 0x10:
        res[0] = new CParamStaticAnimation;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamStaticAnimation*)res[0])->CParamScreenPiece::operator=(*((CParamStaticAnimation*)src)); ((CParamStaticAnimation*)res[0])->AutoDraw = ((CParamStaticAnimation*)src)->AutoDraw; ((CParamStaticAnimation*)res[0])->Animation = ((CParamStaticAnimation*)src)->Animation; }
        ((CParamStaticAnimation*)res[0])->ClassIdx = (0x10);
        ((CParamStaticAnimation*)res[0])->ClassName = "StaticAnimation";  // 0x0062b98c
        break;
    case 0x11:
        res[0] = new CParamStaticText;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamStaticText*)res[0])->CParamScreenPiece::operator=(*((CParamStaticText*)src)); ((CParamStaticText*)res[0])->AutoDraw = ((CParamStaticText*)src)->AutoDraw; ((CParamStaticText*)res[0])->NoWrap = ((CParamStaticText*)src)->NoWrap; ((CParamStaticText*)res[0])->AlignCenter = ((CParamStaticText*)src)->AlignCenter; ((CParamStaticText*)res[0])->AlignRight = ((CParamStaticText*)src)->AlignRight; }
        ((CParamStaticText*)res[0])->ClassIdx = (0x11);
        ((CParamStaticText*)res[0])->ClassName = "StaticText";   // 0x0062b980
        break;
    case 0x12:
        res[0] = new CParamStaticFrame;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamStaticFrame*)res[0])->CParamScreenPiece::operator=(*((CParamStaticFrame*)src)); ((CParamStaticFrame*)res[0])->AutoDraw = ((CParamStaticFrame*)src)->AutoDraw; ((CParamStaticFrame*)res[0])->FrameTemplate = ((CParamStaticFrame*)src)->FrameTemplate; }
        ((CParamStaticFrame*)res[0])->ClassIdx = (0x12);
        ((CParamStaticFrame*)res[0])->ClassName = "StaticFrame";  // 0x0062b974
        break;
    case 0x13:
        res[0] = new CParamStaticHeader;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamStaticHeader*)res[0])->CParamScreenPiece::operator=(*((CParamStaticHeader*)src)); ((CParamStaticHeader*)res[0])->AutoDraw = ((CParamStaticHeader*)src)->AutoDraw; ((CParamStaticHeader*)res[0])->FrameTemplate = ((CParamStaticHeader*)src)->FrameTemplate; ((CParamStaticHeader*)res[0])->TextReference = ((CParamStaticHeader*)src)->TextReference; { CParamRGB* s_ = &((CParamStaticHeader*)src)->TextColor; CParamRGB* d_ = &((CParamStaticHeader*)res[0])->TextColor; d_->CParamClass::operator=(*s_); d_->Alpha = s_->Alpha; d_->R = s_->R; d_->G = s_->G; d_->B = s_->B; } ((CParamStaticHeader*)res[0])->SavedCursors = ((CParamStaticHeader*)src)->SavedCursors; }
        ((CParamStaticHeader*)res[0])->ClassIdx = (0x13);
        ((CParamStaticHeader*)res[0])->ClassName = "StaticHeader";  // 0x0062b964
        break;
    case 0x14:
        res[0] = new CParamControl;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamControl*)res[0])->CParamScreenPiece::operator=(*((CParamControl*)src)); ((CParamControl*)res[0])->Style_VScroll = ((CParamControl*)src)->Style_VScroll; ((CParamControl*)res[0])->Style_HScroll = ((CParamControl*)src)->Style_HScroll; ((CParamControl*)res[0])->Style_Transparent = ((CParamControl*)src)->Style_Transparent; ((CParamControl*)res[0])->Style_Border = ((CParamControl*)src)->Style_Border; ((CParamControl*)res[0])->TooltipReference = ((CParamControl*)src)->TooltipReference; ((CParamControl*)res[0])->DrawTemplate = ((CParamControl*)src)->DrawTemplate; }
        ((CParamControl*)res[0])->ClassIdx = (0x14);
        ((CParamControl*)res[0])->ClassName = "Control";   // 0x0062b95c
        break;
    case 0x15:
        res[0] = new CParamListboxColumn;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamListboxColumn*)res[0])->CXMLData::operator=(*((CParamListboxColumn*)src)); ((CParamListboxColumn*)res[0])->Item = ((CParamListboxColumn*)src)->Item; ((CParamListboxColumn*)res[0])->Header = ((CParamListboxColumn*)src)->Header; ((CParamListboxColumn*)res[0])->Heading = ((CParamListboxColumn*)src)->Heading; ((CParamListboxColumn*)res[0])->Width = ((CParamListboxColumn*)src)->Width; ((CParamListboxColumn*)res[0])->Sortable = ((CParamListboxColumn*)src)->Sortable; ((CParamListboxColumn*)res[0])->DataType = ((CParamListboxColumn*)src)->DataType; }
        ((CParamListboxColumn*)res[0])->ClassIdx = (0x15);
        ((CParamListboxColumn*)res[0])->ClassName = "ListboxColumn";  // 0x0062b94c
        break;
    case 0x16:
        res[0] = new CParamListbox;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamListbox*)res[0])->CParamScreenPiece::operator=(*((CParamListbox*)src)); ((CParamListbox*)res[0])->Style_VScroll = ((CParamListbox*)src)->Style_VScroll; ((CParamListbox*)res[0])->Style_HScroll = ((CParamListbox*)src)->Style_HScroll; ((CParamListbox*)res[0])->Style_Transparent = ((CParamListbox*)src)->Style_Transparent; ((CParamListbox*)res[0])->Style_Border = ((CParamListbox*)src)->Style_Border; ((CParamListbox*)res[0])->TooltipReference = ((CParamListbox*)src)->TooltipReference; ((CParamListbox*)res[0])->DrawTemplate = ((CParamListbox*)src)->DrawTemplate; ((CParamListbox*)res[0])->Columns = ((CParamListbox*)src)->Columns; ((CParamListbox*)res[0])->OwnerDraw = ((CParamListbox*)src)->OwnerDraw; ((CParamListbox*)res[0])->SavedCursors = ((CParamListbox*)src)->SavedCursors; }
        ((CParamListbox*)res[0])->ClassIdx = (0x16);
        ((CParamListbox*)res[0])->ClassName = "Listbox";   // 0x0062b944
        break;
    case 0x17:
        res[0] = new CParamButton;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamButton*)res[0])->CParamScreenPiece::operator=(*((CParamButton*)src)); ((CParamButton*)res[0])->Style_VScroll = ((CParamButton*)src)->Style_VScroll; ((CParamButton*)res[0])->Style_HScroll = ((CParamButton*)src)->Style_HScroll; ((CParamButton*)res[0])->Style_Transparent = ((CParamButton*)src)->Style_Transparent; ((CParamButton*)res[0])->Style_Border = ((CParamButton*)src)->Style_Border; ((CParamButton*)res[0])->TooltipReference = ((CParamButton*)src)->TooltipReference; ((CParamButton*)res[0])->DrawTemplate = ((CParamButton*)src)->DrawTemplate; ((CParamButton*)res[0])->Style_Checkbox = ((CParamButton*)src)->Style_Checkbox; ((CParamButton*)res[0])->RadioGroup = ((CParamButton*)src)->RadioGroup; ((CParamButton*)res[0])->Text = ((CParamButton*)src)->Text; ((CParamButton*)res[0])->ButtonDrawTemplate = ((CParamButton*)src)->ButtonDrawTemplate; ((CParamButton*)res[0])->SoundPressed = ((CParamButton*)src)->SoundPressed; ((CParamButton*)res[0])->SoundUp = ((CParamButton*)src)->SoundUp; ((CParamButton*)res[0])->SoundFlyby = ((CParamButton*)src)->SoundFlyby; { CParamPoint* s_ = &((CParamButton*)src)->DecalOffset; CParamPoint* d_ = &((CParamButton*)res[0])->DecalOffset; d_->CXMLData::operator=(*s_); d_->X = s_->X; d_->Y = s_->Y; } ((CParamButton*)res[0])->DecalSize = ((CParamButton*)src)->DecalSize; ((CParamButton*)res[0])->SavedCursors = ((CParamButton*)src)->SavedCursors; }
        ((CParamButton*)res[0])->ClassIdx = (0x17);
        ((CParamButton*)res[0])->ClassName = "Button";  // 0x0062b93c
        break;
    case 0x18:
        res[0] = new CParamGauge;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamGauge*)res[0])->CParamScreenPiece::operator=(*((CParamGauge*)src)); ((CParamGauge*)res[0])->Style_VScroll = ((CParamGauge*)src)->Style_VScroll; ((CParamGauge*)res[0])->Style_HScroll = ((CParamGauge*)src)->Style_HScroll; ((CParamGauge*)res[0])->Style_Transparent = ((CParamGauge*)src)->Style_Transparent; ((CParamGauge*)res[0])->Style_Border = ((CParamGauge*)src)->Style_Border; ((CParamGauge*)res[0])->TooltipReference = ((CParamGauge*)src)->TooltipReference; ((CParamGauge*)res[0])->DrawTemplate = ((CParamGauge*)src)->DrawTemplate; ((CParamGauge*)res[0])->GaugeDrawTemplate = ((CParamGauge*)src)->GaugeDrawTemplate; ((CParamGauge*)res[0])->EQType = ((CParamGauge*)src)->EQType; ((CParamGauge*)res[0])->FillTint = ((CParamGauge*)src)->FillTint; ((CParamGauge*)res[0])->DrawLinesFill = ((CParamGauge*)src)->DrawLinesFill; ((CParamGauge*)res[0])->LinesFillTint = ((CParamGauge*)src)->LinesFillTint; ((CParamGauge*)res[0])->TextOffsetX = ((CParamGauge*)src)->TextOffsetX; ((CParamGauge*)res[0])->TextOffsetY = ((CParamGauge*)src)->TextOffsetY; ((CParamGauge*)res[0])->GaugeOffsetX = ((CParamGauge*)src)->GaugeOffsetX; ((CParamGauge*)res[0])->GaugeOffsetY = ((CParamGauge*)src)->GaugeOffsetY; ((CParamGauge*)res[0])->SavedCursors = ((CParamGauge*)src)->SavedCursors; }
        ((CParamGauge*)res[0])->ClassIdx = (0x18);
        ((CParamGauge*)res[0])->ClassName = "Gauge";  // 0x0062b934
        break;
    case 0x19:
        res[0] = new CParamSpellGem;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamSpellGem*)res[0])->CParamScreenPiece::operator=(*((CParamSpellGem*)src)); ((CParamSpellGem*)res[0])->Style_VScroll = ((CParamSpellGem*)src)->Style_VScroll; ((CParamSpellGem*)res[0])->Style_HScroll = ((CParamSpellGem*)src)->Style_HScroll; ((CParamSpellGem*)res[0])->Style_Transparent = ((CParamSpellGem*)src)->Style_Transparent; ((CParamSpellGem*)res[0])->Style_Border = ((CParamSpellGem*)src)->Style_Border; ((CParamSpellGem*)res[0])->TooltipReference = ((CParamSpellGem*)src)->TooltipReference; ((CParamSpellGem*)res[0])->DrawTemplate = ((CParamSpellGem*)src)->DrawTemplate; ((CParamSpellGem*)res[0])->SpellGemDrawTemplate = ((CParamSpellGem*)src)->SpellGemDrawTemplate; ((CParamSpellGem*)res[0])->SpellIconOffsetX = ((CParamSpellGem*)src)->SpellIconOffsetX; ((CParamSpellGem*)res[0])->SpellIconOffsetY = ((CParamSpellGem*)src)->SpellIconOffsetY; ((CParamSpellGem*)res[0])->SavedCursors = ((CParamSpellGem*)src)->SavedCursors; }
        ((CParamSpellGem*)res[0])->ClassIdx = (0x19);
        ((CParamSpellGem*)res[0])->ClassName = "SpellGem";  // 0x0062b928
        break;
    case 0x1a:
        res[0] = new CParamInvSlot;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamInvSlot*)res[0])->CParamScreenPiece::operator=(*((CParamInvSlot*)src)); ((CParamInvSlot*)res[0])->Style_VScroll = ((CParamInvSlot*)src)->Style_VScroll; ((CParamInvSlot*)res[0])->Style_HScroll = ((CParamInvSlot*)src)->Style_HScroll; ((CParamInvSlot*)res[0])->Style_Transparent = ((CParamInvSlot*)src)->Style_Transparent; ((CParamInvSlot*)res[0])->Style_Border = ((CParamInvSlot*)src)->Style_Border; ((CParamInvSlot*)res[0])->TooltipReference = ((CParamInvSlot*)src)->TooltipReference; ((CParamInvSlot*)res[0])->DrawTemplate = ((CParamInvSlot*)src)->DrawTemplate; ((CParamInvSlot*)res[0])->EQType = ((CParamInvSlot*)src)->EQType; ((CParamInvSlot*)res[0])->Background = ((CParamInvSlot*)src)->Background; ((CParamInvSlot*)res[0])->ItemOffsetX = ((CParamInvSlot*)src)->ItemOffsetX; ((CParamInvSlot*)res[0])->ItemOffsetY = ((CParamInvSlot*)src)->ItemOffsetY; }
        ((CParamInvSlot*)res[0])->ClassIdx = (0x1a);
        ((CParamInvSlot*)res[0])->ClassName = "InvSlot";  // 0x0062b920
        break;
    case 0x1b:
        res[0] = new CParamEditbox;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamEditbox*)res[0])->CParamScreenPiece::operator=(*((CParamEditbox*)src)); ((CParamEditbox*)res[0])->Style_VScroll = ((CParamEditbox*)src)->Style_VScroll; ((CParamEditbox*)res[0])->Style_HScroll = ((CParamEditbox*)src)->Style_HScroll; ((CParamEditbox*)res[0])->Style_Transparent = ((CParamEditbox*)src)->Style_Transparent; ((CParamEditbox*)res[0])->Style_Border = ((CParamEditbox*)src)->Style_Border; ((CParamEditbox*)res[0])->TooltipReference = ((CParamEditbox*)src)->TooltipReference; ((CParamEditbox*)res[0])->DrawTemplate = ((CParamEditbox*)src)->DrawTemplate; ((CParamEditbox*)res[0])->Style_Multiline = ((CParamEditbox*)src)->Style_Multiline; }
        ((CParamEditbox*)res[0])->ClassIdx = (0x1b);
        ((CParamEditbox*)res[0])->ClassName = "Editbox";  // 0x0062b918
        break;
    case 0x1c:
        res[0] = new CParamSlider;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamSlider*)res[0])->CParamScreenPiece::operator=(*((CParamSlider*)src)); ((CParamSlider*)res[0])->Style_VScroll = ((CParamSlider*)src)->Style_VScroll; ((CParamSlider*)res[0])->Style_HScroll = ((CParamSlider*)src)->Style_HScroll; ((CParamSlider*)res[0])->Style_Transparent = ((CParamSlider*)src)->Style_Transparent; ((CParamSlider*)res[0])->Style_Border = ((CParamSlider*)src)->Style_Border; ((CParamSlider*)res[0])->TooltipReference = ((CParamSlider*)src)->TooltipReference; ((CParamSlider*)res[0])->DrawTemplate = ((CParamSlider*)src)->DrawTemplate; ((CParamSlider*)res[0])->SliderArt = ((CParamSlider*)src)->SliderArt; }
        ((CParamSlider*)res[0])->ClassIdx = (0x1c);
        ((CParamSlider*)res[0])->ClassName = "Slider";  // 0x0062b910
        break;
    case 0x1d:
        res[0] = new CParamLabel;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamLabel*)res[0])->CParamScreenPiece::operator=(*((CParamLabel*)src)); ((CParamLabel*)res[0])->Style_VScroll = ((CParamLabel*)src)->Style_VScroll; ((CParamLabel*)res[0])->Style_HScroll = ((CParamLabel*)src)->Style_HScroll; ((CParamLabel*)res[0])->Style_Transparent = ((CParamLabel*)src)->Style_Transparent; ((CParamLabel*)res[0])->Style_Border = ((CParamLabel*)src)->Style_Border; ((CParamLabel*)res[0])->TooltipReference = ((CParamLabel*)src)->TooltipReference; ((CParamLabel*)res[0])->DrawTemplate = ((CParamLabel*)src)->DrawTemplate; ((CParamLabel*)res[0])->EQType = ((CParamLabel*)src)->EQType; ((CParamLabel*)res[0])->NoWrap = ((CParamLabel*)src)->NoWrap; ((CParamLabel*)res[0])->AlignCenter = ((CParamLabel*)src)->AlignCenter; ((CParamLabel*)res[0])->AlignRight = ((CParamLabel*)src)->AlignRight; }
        ((CParamLabel*)res[0])->ClassIdx = (0x1d);
        ((CParamLabel*)res[0])->ClassName = "Label";  // 0x0062b908
        break;
    case 0x1e:
        res[0] = new CParamSTMLbox;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamSTMLbox*)res[0])->CParamScreenPiece::operator=(*((CParamSTMLbox*)src)); ((CParamSTMLbox*)res[0])->Style_VScroll = ((CParamSTMLbox*)src)->Style_VScroll; ((CParamSTMLbox*)res[0])->Style_HScroll = ((CParamSTMLbox*)src)->Style_HScroll; ((CParamSTMLbox*)res[0])->Style_Transparent = ((CParamSTMLbox*)src)->Style_Transparent; ((CParamSTMLbox*)res[0])->Style_Border = ((CParamSTMLbox*)src)->Style_Border; ((CParamSTMLbox*)res[0])->TooltipReference = ((CParamSTMLbox*)src)->TooltipReference; ((CParamSTMLbox*)res[0])->DrawTemplate = ((CParamSTMLbox*)src)->DrawTemplate; }
        ((CParamSTMLbox*)res[0])->ClassIdx = (0x1e);
        ((CParamSTMLbox*)res[0])->ClassName = "STMLbox";  // 0x0062b900
        break;
    case 0x1f:
        res[0] = new CParamCombobox;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamCombobox*)res[0])->CParamScreenPiece::operator=(*((CParamCombobox*)src)); ((CParamCombobox*)res[0])->Style_VScroll = ((CParamCombobox*)src)->Style_VScroll; ((CParamCombobox*)res[0])->Style_HScroll = ((CParamCombobox*)src)->Style_HScroll; ((CParamCombobox*)res[0])->Style_Transparent = ((CParamCombobox*)src)->Style_Transparent; ((CParamCombobox*)res[0])->Style_Border = ((CParamCombobox*)src)->Style_Border; ((CParamCombobox*)res[0])->TooltipReference = ((CParamCombobox*)src)->TooltipReference; ((CParamCombobox*)res[0])->DrawTemplate = ((CParamCombobox*)src)->DrawTemplate; ((CParamCombobox*)res[0])->Button = ((CParamCombobox*)src)->Button; ((CParamCombobox*)res[0])->ListHeight = ((CParamCombobox*)src)->ListHeight; ((CParamCombobox*)res[0])->Choices = ((CParamCombobox*)src)->Choices; }
        ((CParamCombobox*)res[0])->ClassIdx = (0x1f);
        ((CParamCombobox*)res[0])->ClassName = "Combobox";  // 0x0062b8f4
        break;
    case 0x20:
        res[0] = new CParamPage;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamPage*)res[0])->CParamScreenPiece::operator=(*((CParamPage*)src)); ((CParamPage*)res[0])->Style_VScroll = ((CParamPage*)src)->Style_VScroll; ((CParamPage*)res[0])->Style_HScroll = ((CParamPage*)src)->Style_HScroll; ((CParamPage*)res[0])->Style_Transparent = ((CParamPage*)src)->Style_Transparent; ((CParamPage*)res[0])->Style_Border = ((CParamPage*)src)->Style_Border; ((CParamPage*)res[0])->TooltipReference = ((CParamPage*)src)->TooltipReference; ((CParamPage*)res[0])->DrawTemplate = ((CParamPage*)src)->DrawTemplate; ((CParamPage*)res[0])->TabText = ((CParamPage*)src)->TabText; ((CParamPage*)res[0])->TabTextColor = ((CParamPage*)src)->TabTextColor; ((CParamPage*)res[0])->TabTextActiveColor = ((CParamPage*)src)->TabTextActiveColor; ((CParamPage*)res[0])->TabIcon = ((CParamPage*)src)->TabIcon; ((CParamPage*)res[0])->TabIconActive = ((CParamPage*)src)->TabIconActive; ((ArrayClass2_b*)&((CParamPage*)res[0])->Pieces)->copyArrayClassData((ArrayClass2_b*)&((CParamPage*)src)->Pieces); ((CParamPage*)res[0])->SavedCursors = ((CParamPage*)src)->SavedCursors; }   // 0x0059cee0
        ((CParamPage*)res[0])->ClassIdx = (0x20);
        ((CParamPage*)res[0])->ClassName = "Page";   // 0x0062b8ec
        break;
    case 0x21:
        res[0] = new CParamTabBox;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamTabBox*)res[0])->CParamControl::operator=(*((CParamTabBox*)src)); ((CParamTabBox*)res[0])->TabBorderTemplate = ((CParamTabBox*)src)->TabBorderTemplate; ((CParamTabBox*)res[0])->PageBorderTemplate = ((CParamTabBox*)src)->PageBorderTemplate; ((ArrayClass2_b*)&((CParamTabBox*)res[0])->Pages)->copyArrayClassData((ArrayClass2_b*)&((CParamTabBox*)src)->Pages); }   // 0x0059cee0
        ((CParamTabBox*)res[0])->ClassIdx = (0x21);
        ((CParamTabBox*)res[0])->ClassName = "TabBox";  // 0x0062b8e4
        break;
    case 0x22:
        res[0] = new CParamScreen;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamScreen*)res[0])->CParamControl::operator=(*((CParamScreen*)src)); ((CParamScreen*)res[0])->Style_Titlebar = ((CParamScreen*)src)->Style_Titlebar; ((CParamScreen*)res[0])->Style_Closebox = ((CParamScreen*)src)->Style_Closebox; ((CParamScreen*)res[0])->Style_Minimizebox = ((CParamScreen*)src)->Style_Minimizebox; ((CParamScreen*)res[0])->Style_Sizable = ((CParamScreen*)src)->Style_Sizable; ((ArrayClass2_b*)&((CParamScreen*)res[0])->Pieces)->copyArrayClassData((ArrayClass2_b*)&((CParamScreen*)src)->Pieces); }   // 0x0059cee0
        ((CParamScreen*)res[0])->ClassIdx = (0x22);
        ((CParamScreen*)res[0])->ClassName = "Screen";  // 0x0062b8dc
        break;
    case 0x23:
        res[0] = new CParamSuiteDefaults;
        if ((int)res[0] == zero) goto done;
        if ((int)source != zero) { ((CParamSuiteDefaults*)res[0])->CXMLData::operator=(*((CParamSuiteDefaults*)src)); ((CParamSuiteDefaults*)res[0])->Item = ((CParamSuiteDefaults*)src)->Item; ((CParamSuiteDefaults*)res[0])->DefaultWindowDrawTemplate = ((CParamSuiteDefaults*)src)->DefaultWindowDrawTemplate; ((CParamSuiteDefaults*)res[0])->CursorDefault = ((CParamSuiteDefaults*)src)->CursorDefault; ((CParamSuiteDefaults*)res[0])->CursorResizeNS = ((CParamSuiteDefaults*)src)->CursorResizeNS; ((CParamSuiteDefaults*)res[0])->CursorResizeEW = ((CParamSuiteDefaults*)src)->CursorResizeEW; ((CParamSuiteDefaults*)res[0])->CursorResizeNESW = ((CParamSuiteDefaults*)src)->CursorResizeNESW; ((CParamSuiteDefaults*)res[0])->CursorResizeNWSE = ((CParamSuiteDefaults*)src)->CursorResizeNWSE; ((CParamSuiteDefaults*)res[0])->CursorDrag = ((CParamSuiteDefaults*)src)->CursorDrag; }
        ((CParamSuiteDefaults*)res[0])->ClassIdx = (0x23);
        ((CParamSuiteDefaults*)res[0])->ClassName = "SuiteDefaults";   // 0x0062b8cc
        break;
    default:
        goto done;
    }

    done:
    return res[0];
}
