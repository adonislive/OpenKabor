
// 0x00586a80 CStmlWnd::OnProcessFrame (MMOBUGS, Mac OnProcessFrame(); slot 43): lets the pending report (PendingPage) work (its slot 1)
// and, once it is done, puts its text (0x00586bc0) into the current history entry and the window (UpdateHistoryString 0x00588d10,
// SetSTMLTextWithoutHistory 0x00589010); marks the text for parsing when it was resized during a move or resize (ParseWhenIdle)
// and the window (or, with style 0x100, its parent) is no longer moving or sizing (IsWindowMovingOrSizing 0x005a0dc0); parses it if needed (CompleteParse 0x00586c00); 0
#include "Interlocked.h"
#pragma optimize("t", on)

#include "CXStr.h"
#include "CStmlWnd.h"
struct LinkedWnd_pswu;

#pragma optimize("", on)   // CXStr_pswu in the default state, so its dtor's copy is the binary's /Os form (0x00402247)
struct CXStr_pswu {
    int* rep;
    CXStr_pswu(LinkedWnd_pswu* p);
    CXStr_pswu(const CXStr_pswu& o) {
        int* r = o.rep;
        if (r) {
            int zero;
            int* volatile vp = r;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = o.rep;
    }
    ~CXStr_pswu() {
        if (rep) ((CXStr*)this)->FreeRep((int)(rep)); // 0x00575dc0
        rep = 0;
    }
};
#pragma optimize("t", on)   // back on after it

struct LinkedWnd_pswu {
    virtual void vf0();
    virtual void vf1();
    char pad04[8];
    unsigned char field_c;
};

inline CXStr_pswu::CXStr_pswu(LinkedWnd_pswu* p) {
    ((CStmlWnd*)(p))->GetSTMLText(&rep); // 0x00586bc0 -- left on purpose: the report's own method, filed on CStmlWnd (the reason is on its declaration, include/CStmlWnd.h), so the report goes in as the window
}

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


int CStmlWnd::OnProcessFrame()   // 0x00586a80
{
    LinkedWnd_pswu* p = (LinkedWnd_pswu*)PendingPage;
    if (p && p->field_c == 0) {
        p->vf1();
        if (((LinkedWnd_pswu*)PendingPage)->field_c) {
            CXStr_pswu text((LinkedWnd_pswu*)PendingPage);
            UpdateHistoryString(HistoryIndex, *(CXStr*)&(text)); // 0x00588d10
            SetSTMLTextWithoutHistory(*(CXStr*)&(text)); // 0x00589010
        }
    }

    CXWnd* lw = ParentWnd;
    char movingOrSizing;
    if (lw && (WindowStyleFlags & 0x100)) {
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        movingOrSizing = mgr->IsWindowMovingOrSizing(lw);   // 0x005a0dc0
    } else {
        movingOrSizing = (*g_ppCXWndManager)->IsWindowMovingOrSizing(this);   // 0x00809c34; 0x005a0dc0
    }
    if (ParseWhenIdle && !movingOrSizing) {
        NeedsParse = 1;
        ParseWhenIdle = 0;
    }
    if (NeedsParse) {
        CompleteParse(); // 0x00586c00
    }
    return 0;
}
