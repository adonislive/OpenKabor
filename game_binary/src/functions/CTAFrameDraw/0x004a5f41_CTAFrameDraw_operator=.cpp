// 0x004a5f41 CTAFrameDraw::operator=, on the stand-in Props2_impl (see the note below)
#include "CTAFrameDraw.h"

// Left on purpose (measured): this is CTAFrameDraw's assignment, called out of line by CXWndDrawTemplate's 0x004a5db8
// and CScrollbarTemplate's 0x004a5eba assignments and by CSidlManager 0x0059a5a0. Defined as CTAFrameDraw::operator=, it has to
// be declared in CTAFrameDraw.h, and declared there out of line it changes the files that copy a CTAFrameDraw inline
// (CButtonTemplate 0x0057eed0, CComboWnd 0x005a1420, CSidlManager 0x00599eb0 / 0x0059a330 / 0x0059a5a0) -- the measurement
// noted in 0x004a5db8. So it stays on Props2_impl, a CTAFrameDraw that adds only this link name
// (?CopyFrom@Props2_impl@@QAEPAU1@PAU1@@Z, name_va.txt); the field names are CTAFrameDraw's (same bytes, measured).
struct Props2_impl : CTAFrameDraw {
    Props2_impl* CopyFrom(Props2_impl* src);   // 0x004a5f41
};
Props2_impl* Props2_impl::CopyFrom(Props2_impl* src) {   // 0x004a5f41
    Name = src->Name;   // 0x00576140
    int remaining = 13;
    do {
        Pieces[13 - remaining] = src->Pieces[13 - remaining];
    } while (--remaining);
    OverlapTop = src->OverlapTop;
    OverlapLeft = src->OverlapLeft;
    OverlapBottom = src->OverlapBottom;
    OverlapRight = src->OverlapRight;
    return this;
}