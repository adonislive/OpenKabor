// CXRect.h -- shared type (source).
// Fields + inline constructor: as the CTimeLeftWnd ctor (0x00437c5b) uses them (its CXRect_t).
// `struct`: the CLabel ctor file defines ??0CLabel@@QAE@HHUCXRect@@H@Z (U = struct).
#ifndef CXRECT_H
#define CXRECT_H

struct CXPoint;

struct CXRect {
    int left, top, right, bottom;
    CXRect() { left = top = right = bottom = 0; }   // default ctor for local `CXRect r;` declarations (X4)
    CXRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
    // The intersection of a and r, built in place: (-1, -1, -1, -1) when they do not overlap. GetClientClipRect and
    // GetScreenClipRect return it: eqgame stores their result per path straight into the returned rect, which only a
    // constructor run on that rect reproduces (measured). The out-of-line intersection 0x00437651 is the
    // plain operator& form.
    CXRect(const CXRect& a, CXRect r);
    CXPoint CenterPoint() const;   // 0x00404d76
    int Width() const;             // 0x004187e6 (MMOBUGS's list's name; ours: GetRectWidth, on the stand-in stub_0x004187e6)
};

inline CXRect::CXRect(const CXRect& a, CXRect r)   // the intersection of a and r, built in place
{
    CXRect res(-1, -1, -1, -1);
    do {
        if (a.right >= r.left && a.left <= r.right && a.top <= r.bottom && a.bottom >= r.top) {
            res.left = a.left;
            if (a.left <= r.left) res.left = r.left;
            res.top = a.top > r.top ? a.top : r.top;
            res.right = a.right;
            if (a.right >= r.right) res.right = r.right;
            res.bottom = a.bottom < r.bottom ? a.bottom : r.bottom;
            *this = res;
            break;
        }
        *this = res;
    } while (0);
}

#endif // CXRECT_H
