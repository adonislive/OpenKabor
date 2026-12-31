// 0x0040a2a4 -- V31. DrawTooltipAtPoint likely takes CXPoint BY VALUE (Ghidra shows
// two int params = how an 8-byte struct decompiles). Build the point via operator+
// (rect corner + CXPoint(2,2)); the componentwise add commits right/top -> add reg,2,
// and c2 lowers the returned 8-byte struct to the two direct pushes byte-free.

#include "CXWnd.h"
#include "CXPoint.h"
inline CXPoint operator+(CXPoint a, CXPoint b) { CXPoint r; r.x = a.x + b.x; r.y = a.y + b.y; return r; }


#include "CXWndManager.h"

#include "CCastSpellWnd.h"
#include "CSpellGemWnd.h"

// 0x0040a2a4 (the real virtual, so the vtable slot reaches it)
int CCastSpellWnd::PostDraw()   // 0x0040a2a4
{
    if ((unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 2) & 1) {   // 0x00809db4
        CXPoint pt;
        int walkIdx = 0;
        int n = 8;
        do {
            if (Spell[walkIdx]) {
                CXRect* r = &(Spell[walkIdx])->GetScreenRect(); // 0x005751c0
                pt.y = r->top;
                pt.x = r->right;
                CXPoint q = pt + CXPoint(2, 2);
                pt.y = q.y;
                pt.x = q.x;
                (Spell[walkIdx])->DrawTooltipAtPoint(pt); // 0x00574800
            }
            walkIdx++;
        } while (--n);
    }
    return 0;
}
