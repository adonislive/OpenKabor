
// 0x0044fc41 EQ_Image_EQ_Image
// The class's constructor (Mac __ZN8EQ_ImageC1EP10EQ_Istruct, PPC __ct__8EQ_ImageFP10EQ_Istruct); the label was our old
// OverlayElement_InitializeOverlayElement.
// thiscall, 1 stack param, returns this, callee-saved ESI
// Copies RECT via CopyRect API + extra field at src+0x10

extern "C" __declspec(dllimport) int __stdcall CopyRect(void*, const void*);

#include "EQ_Image.h"
struct SrcData {
    int rect[4];     // 0x00 - RECT
    int extraField;  // 0x10
};

struct OverlayElement_v {
    int field_0;
    int rect[4];     // 0x04
};

EQ_Image::EQ_Image(EQ_Istruct* src)   // 0x0044fc41
{
    ((OverlayElement_v*)this)->field_0 = ((SrcData*)src)->extraField;
    CopyRect(&((OverlayElement_v*)this)->rect, ((SrcData*)src));
}
