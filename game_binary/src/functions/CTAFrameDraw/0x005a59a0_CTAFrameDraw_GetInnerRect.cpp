// 0x005a59a0 CTAFrameDraw::GetInnerRect (Mac, MMOBUGS): the frame's inner rect

#include "CTAFrameDraw.h"        // the real class (was local copies of CXRect, CXSize, CTextureAnimation and CTAFrameDraw,
                                 // with their own names for the pieces and the overlaps)
#include "CTextureAnimation.h"   // Size (+0x24)
#include "CXSize.h"

#pragma optimize("t", on)
CXRect* CTAFrameDraw::GetInnerRect(CXRect* out, CXRect r) const
{
    CXSize sz;
    int topH = 0, leftW = 0, rightW = 0, botH = 0;
    CTextureAnimation* p;

    p = Pieces[0]; if (p) { sz = p->Size; if (topH <= sz.cy) { sz = p->Size; topH = sz.cy; } }
    p = Pieces[2]; if (p) { sz = p->Size; if (topH <= sz.cy) { sz = p->Size; topH = sz.cy; } }
    p = Pieces[1]; if (p) { sz = p->Size; if (topH <= sz.cy) { sz = p->Size; topH = sz.cy; } }

    p = Pieces[8]; if (p) { sz = p->Size; if (botH <= sz.cy) { sz = p->Size; botH = sz.cy; } }
    p = Pieces[6]; if (p) { sz = p->Size; if (botH <= sz.cy) { sz = p->Size; botH = sz.cy; } }
    p = Pieces[7]; if (p) { sz = p->Size; if (botH <= sz.cy) { sz = p->Size; botH = sz.cy; } }

    p = Pieces[9];  if (p) { sz = p->Size; if (leftW <= sz.cx) { sz = p->Size; leftW = sz.cx; } }
    p = Pieces[11]; if (p) { sz = p->Size; if (leftW <= sz.cx) { sz = p->Size; leftW = sz.cx; } }
    p = Pieces[10]; if (p) { sz = p->Size; if (leftW <= sz.cx) { sz = p->Size; leftW = sz.cx; } }

    p = Pieces[3]; if (p) { sz = p->Size; if (rightW <= sz.cx) { sz = p->Size; rightW = sz.cx; } }
    p = Pieces[5]; if (p) { sz = p->Size; if (rightW <= sz.cx) { sz = p->Size; rightW = sz.cx; } }
    p = Pieces[4]; if (p) { sz = p->Size; if (rightW <= sz.cx) { sz = p->Size; rightW = sz.cx; } }

    r.left   = r.left   + (leftW  - OverlapLeft);
    r.top    = r.top    + (topH   - OverlapTop);
    r.right  = r.right  + (OverlapRight - rightW);
    r.bottom = r.bottom + (OverlapBottom - botH);
    *out = r;
    return out;
}

CXRect CTAFrameDraw::GetInnerRect(CXRect r) const   // 0x005a59a0 by-value: CTAFrameDraw.h's form (GetPieceRect 0x005a5170 passes its result pointer through), the same code -- fold line
{
    CXSize sz;
    int topH = 0, leftW = 0, rightW = 0, botH = 0;
    CTextureAnimation* p;

    p = Pieces[0]; if (p) { sz = p->Size; if (topH <= sz.cy) { sz = p->Size; topH = sz.cy; } }
    p = Pieces[2]; if (p) { sz = p->Size; if (topH <= sz.cy) { sz = p->Size; topH = sz.cy; } }
    p = Pieces[1]; if (p) { sz = p->Size; if (topH <= sz.cy) { sz = p->Size; topH = sz.cy; } }

    p = Pieces[8]; if (p) { sz = p->Size; if (botH <= sz.cy) { sz = p->Size; botH = sz.cy; } }
    p = Pieces[6]; if (p) { sz = p->Size; if (botH <= sz.cy) { sz = p->Size; botH = sz.cy; } }
    p = Pieces[7]; if (p) { sz = p->Size; if (botH <= sz.cy) { sz = p->Size; botH = sz.cy; } }

    p = Pieces[9];  if (p) { sz = p->Size; if (leftW <= sz.cx) { sz = p->Size; leftW = sz.cx; } }
    p = Pieces[11]; if (p) { sz = p->Size; if (leftW <= sz.cx) { sz = p->Size; leftW = sz.cx; } }
    p = Pieces[10]; if (p) { sz = p->Size; if (leftW <= sz.cx) { sz = p->Size; leftW = sz.cx; } }

    p = Pieces[3]; if (p) { sz = p->Size; if (rightW <= sz.cx) { sz = p->Size; rightW = sz.cx; } }
    p = Pieces[5]; if (p) { sz = p->Size; if (rightW <= sz.cx) { sz = p->Size; rightW = sz.cx; } }
    p = Pieces[4]; if (p) { sz = p->Size; if (rightW <= sz.cx) { sz = p->Size; rightW = sz.cx; } }

    r.left   = r.left   + (leftW  - OverlapLeft);
    r.top    = r.top    + (topH   - OverlapTop);
    r.right  = r.right  + (OverlapRight - rightW);
    r.bottom = r.bottom + (OverlapBottom - botH);
    return r;
}
#pragma optimize("", on)
