#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

struct CXSize { int cx; int cy; };   // constructor-free, so GetSize returns it in EDX:EAX as eqgame does (CXSize.h's has constructors)
#include "CButtonDrawTemplate.h"
// Left on purpose (measured): Normal's size is read through Tex_570e00: CTextureAnimation.h brings CXSize.h in,
// whose constructors make GetSize return through a hidden pointer instead of EDX:EAX.
struct Tex_570e00 { char pad[0x24]; int width; int height; };   // CTextureAnimation's Size (+0x24)

// 0x00570e00 CButtonDrawTemplate::GetSize (Mac GetSize() const): the Normal animation's size, {0, 0} without one
CXSize CButtonDrawTemplate::GetSize() const
{
    CXSize result = {0, 0};
    if (Normal) {
        result.cx = ((Tex_570e00*)Normal)->width;
        result.cy = ((Tex_570e00*)Normal)->height;
    }
    return result;
}
