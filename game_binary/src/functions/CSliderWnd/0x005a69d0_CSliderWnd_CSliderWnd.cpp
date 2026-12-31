#include "CXWnd.h"   // the real base
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0

#pragma optimize("t", on)

class CSliderTemplate;   // the ctor's 4th parameter (Mac)
#include "CXSize.h"   // CXSize, which a call here returns
struct CXSize_sl { int cx, cy; };

#include "CXStr.h"
#include "CSliderWnd.h"
#include "CSliderTemplate.h"       // SliderArt
#include "CSliderDrawTemplate.h"   // its Thumb / Background / EndCapRight / EndCapLeft

struct CButtonDrawTemplate_sl {   // CTextureAnimation's Size (+0x24) by value on purpose (measured): EndCapRight->Size.cx changes the code
    char pad00[0x24];
    CXSize_sl Size;      // 0x24
    CXSize_sl GetSize() { return Size; }
};




// 0x005a69d0 CSliderWnd::CSliderWnd (Mac, MMOBUGS EQClasses.h:4060 CSliderWnd(CXWnd*, unsigned int, CXRect, CSliderTemplate*)): with a template that
// has slider art, marks the window a slider (runtime type 0xF, style 0x400), copies the art's thumb button, background and end caps,
// keeps how much wider the thumb is than the right end cap (ThumbHeight), then sets 10 ticks (SetNumTicks 0x005a6cc0) and the value 0
// (SetValue 0x005a6c70)
CSliderWnd::CSliderWnd(CXWnd* parent, unsigned int u, CXRect rect, CSliderTemplate* tmpl)
    : CXWnd(parent, u, rect), Thumb(0)   // 0x00570e20; Thumb zeroed inline
{
    if (tmpl != 0 && tmpl->SliderArt != 0) {
        unsigned int cnt = RuntimeTypes.PageTable.Count;   // the window's runtime types (CXWnd +0xAC): a slider adds 0xF
        ArrayClass2_int* arr = &RuntimeTypes;
        if ((int)cnt >= 0) {
            ((ArrayClass2<int>*)(arr))->Assure(cnt + 1);   // 0x005706f0
            if (arr->Valid != 0) {
                arr->PageTable.Count = cnt + 1;
            }
            if (arr->Valid != 0) {
                arr->PageTable.Pages[(int)cnt >> arr->PageShift][arr->PageMask & cnt] = 0xF;
            }
        }

        unsigned int f58 = WindowStyleFlags;
        f58 |= 0x400;
        WindowStyleFlags = f58;
        CButtonDrawTemplate* info = &tmpl->SliderArt->Thumb;
        CButtonDrawTemplate* p = &Thumb;
        p->Name = info->Name;
        p->Normal = info->Normal;
        p->Pressed = info->Pressed;
        p->Flyby = info->Flyby;
        p->Disabled = info->Disabled;
        p->PressedFlyby = info->PressedFlyby;
        p->NormalDecal = info->NormalDecal;
        p->PressedDecal = info->PressedDecal;
        p->FlybyDecal = info->FlybyDecal;
        p->DisabledDecal = info->DisabledDecal;
        CTextureAnimation* d9 = info->PressedFlybyDecal;
        p->PressedFlybyDecal = d9;
        Background = tmpl->SliderArt->Background;
        EndCapRight = tmpl->SliderArt->EndCapRight;
        EndCapLeft = tmpl->SliderArt->EndCapLeft;

        if (p->GetSize().cx > ((CButtonDrawTemplate_sl*)EndCapRight)->GetSize().cx) {
            ThumbHeight = p->GetSize().cx - ((CButtonDrawTemplate_sl*)EndCapRight)->GetSize().cx;
        } else {
            ThumbHeight = 0;
        }
        CenterOffset = 0;

        Held = 0;
        Clicked = 0;

        SetNumTicks(10); // 0x005a6cc0
        SetValue(0); // 0x005a6c70
    }
}

#pragma optimize("", on)

