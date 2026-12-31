
// 0x005a5930 CTAFrameDraw::GetMinLength (Mac, MMOBUGS; our earlier name: GetTitleBarHeight)
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"   // Size (+0x24)

#pragma optimize("t", on)


// Left on purpose (measured): IsVertical and IsHorizontal return int (CTAFrameDraw.h; mov eax, 1 / xor eax, eax),
// but eqgame's callers test only al, so both calls below go through a char member pointer. Called plainly, GetMinLength stays
// 0x70 bytes but tests eax (85 C0) where eqgame tests al (84 C0), twice.
int CTAFrameDraw::GetMinLength() const {   // 0x005a5930
    volatile __int64 localSlot;
    int total = 0;
    if ((this->*(char (CTAFrameDraw::*)() const)&CTAFrameDraw::IsVertical)()) {   // 0x005a5860, tested as char (see the note above GetMinLength)
        CTextureAnimation* const* pp = &Pieces[0];
        int count = 13;
        do {
            CTextureAnimation* e = *pp;
            if (e) {
                *(volatile int*)&localSlot = e->Size.cx;
                total += e->Size.cy;
            }
            pp++;
        } while (--count);
        return total;
    }
    if ((this->*(char (CTAFrameDraw::*)() const)&CTAFrameDraw::IsHorizontal)()) {   // 0x005a5820, tested as char (see the note above GetMinLength)
        CTextureAnimation* const* pp = &Pieces[0];
        int count = 13;
        do {
            CTextureAnimation* e = *pp;
            if (e) {
                *(volatile int*)&localSlot = e->Size.cx;
                total += e->Size.cy;
            }
            pp++;
        } while (--count);
    }
    return total;
}
#pragma optimize("", on)
