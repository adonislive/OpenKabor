// 0x005a5170 CTAFrameDraw::GetPieceRect (Mac, MMOBUGS): the rect of one of the 13 pieces inside rect; 12 is the inner rect (GetInnerRect 0x005a59a0)
#pragma optimize("t", on)

// Left on purpose (measured): CXRect, CXSize, CTextureAnimation and CTAFrameDraw are local copies with the
// headers' names. CXRect.h's default ctor zeroes the rect, and this function's scratch array T[8] must stay uninitialized:
// on CTAFrameDraw.h / CTextureAnimation.h / CXSize.h the function is 1776 bytes instead of eqgame's 1712.
struct CXRect {   // CXRect.h without the zeroing default ctor
    int left, top, right, bottom;
    CXRect() {}
    CXRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};

struct CXSize {   // CXSize.h
    int cx;
    int cy;
};

// Left on purpose: CTextureAnimation -- see the note above.
struct CTextureAnimation {   // CTextureAnimation.h, the part read here
    char pad[0x24];
    CXSize Size;   // +0x24 (cx), +0x28 (cy)
};

// Left on purpose: CTAFrameDraw -- see the note above.
struct CTAFrameDraw {   // CTAFrameDraw.h's layout and names
    int NameRep;                    // +0x00  Name
    CTextureAnimation* Pieces[13];  // +0x04 .. +0x34
    int OverlapTop;                 // +0x38
    int OverlapLeft;                // +0x3C
    int OverlapBottom;              // +0x40
    int OverlapRight;               // +0x44

    CXRect GetPieceRect(CXRect rect, int piece) const;
    CXRect GetInnerRect(CXRect rect) const;   // 0x005a59a0 (CTAFrameDraw.h's by-value form, defined by 0x005a59a0's file)
};
typedef CXRect* (CTAFrameDraw::*GetPieceRect_sret)(CXRect*, CXRect, int) const;   // the self-calls below: this function in its hidden-result-pointer form (0x005a5170)

// 0x005a5170
CXRect CTAFrameDraw::GetPieceRect(CXRect rect0, int piece) const
{
    CXRect rect = rect0;
    CTextureAnimation* t;
    int adj;
    int ll, tt, rr, bb;
    CXRect T[8];

    switch (piece) {
    case 0:
        t = Pieces[0];
        if (t) {
            CXSize sz;
            sz = t->Size;
            rect.left = rect0.left;
            rect.right = rect.left + sz.cx;
            rect.bottom = rect.top + sz.cy;
            return rect;
        }
        rect.right = rect.left;
        rect.bottom = rect.top;
        return rect;
    case 9:
        t = Pieces[9];
        if (t) {
            CXSize sz;
            sz = t->Size;
            rect.right = rect.left + sz.cx;
            if (Pieces[0]) { CXSize s0; s0 = Pieces[0]->Size; if (t) goto L9a; L9a: rect.top += s0.cy; }
            sz = t->Size;
            rect.bottom = rect.top + sz.cy;
            return rect;
        }
        goto nullLT;
    case 2:
        t = Pieces[2];
        if (t) {
            CXSize sz;
            sz = t->Size;
            int l2 = rect.right - sz.cx;
            sz = t->Size;
            rect.bottom = rect.top + sz.cy;
            rect.left = l2;
            return rect;
        }
        rect.left = rect.right;
        rect.bottom = rect.top;
        return rect;
    case 3:
        t = Pieces[3];
        if (t) {
            CXSize sz;
            sz = t->Size;
            rect.left = rect.right - sz.cx;
            if (Pieces[2]) { CXSize s2; s2 = Pieces[2]->Size; if (t) goto L3a; L3a: rect.top += s2.cy; }
            sz = t->Size;
            rect.bottom = rect.top + sz.cy;
            return rect;
        }
    nullLT:
        rect.right = rect.left;
        rect.bottom = rect.top;
        return rect;
    case 8:
        t = Pieces[8];
        if (t) {
            CXSize sz;
            sz = t->Size;
            rect.right = rect.left + sz.cx;
            sz = t->Size;
            rect.top = rect.bottom - sz.cy;
            return rect;
        }
        rect.right = rect.left;
        rect.top = rect.bottom;
        return rect;
    case 11:
        t = Pieces[11];
        if (t) {
            CXSize sz;
            sz = t->Size;
            rect.right = rect.left + sz.cx;
            if (Pieces[8]) {
                sz = Pieces[8]->Size;
                adj = sz.cy;
                sz = t->Size;
                rect.top = rect.bottom - sz.cy - adj;
            } else {
                sz = t->Size;
                rect.top = rect.bottom - sz.cy;
            }
            sz = t->Size;
            rect.bottom = rect.top + sz.cy;
            return rect;
        }
        rect.right = rect.left;
        rect.top = rect.bottom;
        return rect;
    case 6:
        t = Pieces[6];
        if (t) {
            CXSize sz;
            sz = t->Size;
            rect.left = rect.right - sz.cx;
            sz = t->Size;
            rect.top = rect.bottom - sz.cy;
            return rect;
        }
        rect.left = rect.right;
        rect.top = rect.bottom;
        return rect;
    case 5:
        t = Pieces[5];
        if (t) {
            CXSize sz;
            sz = t->Size;
            rect.left = rect.right - sz.cx;
            if (Pieces[6]) {
                sz = Pieces[6]->Size;
                adj = sz.cy;
                sz = t->Size;
                rect.top = rect.bottom - sz.cy - adj;
            } else {
                sz = t->Size;
                rect.top = rect.bottom - sz.cy;
            }
            sz = t->Size;
            rect.bottom = rect.top + sz.cy;
            return rect;
        }
        rect.left = rect.right;
        rect.top = rect.bottom;
        return rect;
    case 1:
        {
            CXSize v;
            const CXRect* p1 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[6], rect, 0);   // 0x005a5170 (self)
            v.cx = p1->right;
            v.cy = p1->top;
            const CXRect* q1 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[2], rect, 2);   // 0x005a5170 (self)
            int qr = q1->left;
            adj = q1->top;
            if (Pieces[1]) { CXSize sz; sz = Pieces[1]->Size; adj = rect.top + sz.cy; }
            rect.left = v.cx;
            rect.top = v.cy;
            rect.right = qr;
            rect.bottom = adj;
        }
        return rect;
    case 10:
        {
            CXSize v;
            const CXRect* p10 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[0], rect, 9);   // 0x005a5170 (self)
            v.cx = p10->left;
            v.cy = p10->bottom;
            const CXRect* q10 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[4], rect, 11);   // 0x005a5170 (self)
            int l10 = rect.left;
            rect.right = q10->right;
            int q10t = q10->top;
            rect.top = v.cy;
            rect.left = v.cx; rect.bottom = q10t;
            if (rect.top > q10t) { rect.left = 0; rect.top = 0; rect.right = 0; rect.bottom = 0; }
            if (Pieces[10]) { CXSize sz; sz = Pieces[10]->Size; rect.right = sz.cx; rect.right += l10; }
        }
        return rect;
    case 4:
        {
            CXSize v;
            const CXRect* p4 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[1], rect, 3);   // 0x005a5170 (self)
            v.cx = p4->left;
            v.cy = p4->bottom;
            const CXRect* q4 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[3], rect, 5);   // 0x005a5170 (self)
            int r4 = rect.right;
            CXSize u; u.cx = q4->right; u.cy = q4->top;
            rect.right = u.cx;
            int q4t = u.cy;
            tt = v.cy;
            ll = v.cx;
            bb = q4t;
            if (tt > q4t) { ll = 0; tt = 0; rect.right = 0; bb = 0; }
            if (Pieces[4]) { CXSize sz; sz = Pieces[4]->Size; ll = r4 - sz.cx; }
            rect.left = ll; rect.top = tt; rect.bottom = bb;
        }
        return rect;
    case 7:
        {
            CXSize v;
            const CXRect* p7 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[5], rect, 8);   // 0x005a5170 (self)
            v.cx = p7->right;
            v.cy = p7->bottom;
            const CXRect* q7 = (this->*(GetPieceRect_sret)&CTAFrameDraw::GetPieceRect)(&T[7], rect, 6);   // 0x005a5170 (self)
            int q7l = q7->left;
            int q7b = q7->bottom;
            adj = v.cy;
            if (Pieces[7]) { CXSize sz; sz = Pieces[7]->Size; adj = rect.bottom - sz.cy; }
            rect.left = v.cx;
            rect.top = adj;
            rect.right = q7l;
            rect.bottom = q7b;
        }
        return rect;
    case 12:
        return GetInnerRect(rect);   // 0x005a59a0
    default:
        return CXRect(0, 0, 0, 0);
    }
}
#pragma optimize("", on)
