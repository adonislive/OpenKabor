#include "EQMisc.h"

// 0x0043c895 EQ_3DView_MouseDown
#include "EQ_Overlay.h"
#include "EQ_3DView.h"
int EQ_3DView::MouseDown(short a, short b, short c)   // 0x0043c895 (short, short, short: Mac, PPC, as MouseUp 0x0043c8af; was int, int, int)
{
    return EQ_Overlay::MouseUp(a, b, c) != 0; // 0x0046a224
}

// the second function at 0x0043c895 -- CEverQuest::LMouseDown 0x005465aa calls a distinct function here at the identical
// tail it keeps apart (one name lets c2 merge them; identical code folded at one address); the caller's stand-in name and parameters,
// the same code; fold line
struct Ov2 {
    int MouseDown(int a, short b, short c);   // 0x0043c895
};
int Ov2::MouseDown(int a, short b, short c)   // 0x0043c895
{
    return ((EQ_Overlay*)this)->MouseUp(a, b, c) != 0; // 0x0046a224
}
