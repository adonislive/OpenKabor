
// 0x0057a810 CRect_0x0057a810::CRect_0x0057a810, the stand-in for the CXRect(int, int, int, int) constructor the file names: stores the
// four sides
#pragma optimize("t", on)
struct CRect_0x0057a810 { int left, top, right, bottom; CRect_0x0057a810(int, int, int, int); };
CRect_0x0057a810::CRect_0x0057a810(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
// The same constructor under ParseSTML 0x00584540's name CRect -- fold line
struct CRect {
    int left, top, right, bottom;
    CRect(int, int, int, int);
};
CRect::CRect(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
#pragma optimize("", on)
