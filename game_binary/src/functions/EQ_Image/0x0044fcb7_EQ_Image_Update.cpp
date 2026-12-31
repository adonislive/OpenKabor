
// 0x0044fcb7 EQ_Image_Update
// Mac (__ZN8EQ_Image6UpdateEP10EQ_Istruct) and PPC (Update__8EQ_ImageFP10EQ_Istruct) name it as our code does; the label
// was our old OverlayElement_UpdateOverlayElementPosition.
// thiscall, 1 stack param, void return, no callee-saved

extern "C" __declspec(dllimport) int __stdcall CopyRect(void*, const void*);

#include "EQ_Image.h"
struct SrcData2 {
    int rect[4];     // 0x00
    int extraField;  // 0x10
};

struct OverlayElem2_v {
    int field_0;
    int rect[4];     // 0x04
};

// 0x0044fcb7
void EQ_Image::Update(EQ_Istruct* src)   // 0x0044fcb7 (was UpdateOverlayElementPosition(void*))
{
    ((OverlayElem2_v*)this)->field_0 = ((SrcData2*)src)->extraField;
    CopyRect(&((OverlayElem2_v*)this)->rect, ((SrcData2*)src));
}
