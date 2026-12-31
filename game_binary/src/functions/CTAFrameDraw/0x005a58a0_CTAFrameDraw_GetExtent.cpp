// 0x005a58a0 CTAFrameDraw::GetExtent (Mac, MMOBUGS): the widest piece of a vertical frame, or the tallest of a horizontal one; 0 otherwise
// (on the real class -- was the stand-in stub_0x005a58a0 with its own TBElement / CXSize copies of the pieces)
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"   // Size (+0x24)
#include "CXSize.h"

#pragma optimize("t", on)


// Left on purpose (measured): IsVertical and IsHorizontal return int (CTAFrameDraw.h; mov eax, 1 / xor eax, eax),
// but eqgame's callers test only al, so both calls below go through a char member pointer. Called plainly, GetExtent stays
// 0x90 bytes but tests eax (85 C0) where eqgame tests al (84 C0), twice.
// 0x005a58a0
int CTAFrameDraw::GetExtent() const
{
    CXSize sz;
    int maxVal = 0;

    if ((this->*(char (CTAFrameDraw::*)() const)&CTAFrameDraw::IsVertical)()) {   // IsVertical 0x005a5860, tested as char (see the note above GetExtent)
        CTextureAnimation* const* pp = &Pieces[0];
        int count = 13;
        do {
            CTextureAnimation* e = *pp;
            if (e) {
                sz = e->Size;
                if (sz.cx > maxVal) {
                    sz = e->Size;
                    maxVal = sz.cx;
                }
            }
            pp++;
        } while (--count);
        return maxVal;
    }

    if ((this->*(char (CTAFrameDraw::*)() const)&CTAFrameDraw::IsHorizontal)()) {   // IsHorizontal 0x005a5820, tested as char (see the note above GetExtent)
        CTextureAnimation* const* pp = &Pieces[0];
        int count = 13;
        do {
            CTextureAnimation* e = *pp;
            if (e) {
                sz = e->Size;
                if (sz.cy > maxVal) {
                    sz = e->Size;
                    maxVal = sz.cy;
                }
            }
            pp++;
        } while (--count);
    }

    return maxVal;
}
#pragma optimize("", on)
