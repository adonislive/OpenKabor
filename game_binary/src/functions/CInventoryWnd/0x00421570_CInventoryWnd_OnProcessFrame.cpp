#include "CDisplay.h"
#include "EQ_PC.h"
extern int g_0x006304cc; // frame counter
#include "CInventoryWnd.h"
// 0x00421570 CInventoryWnd_OnProcessFrame

#include "CXWnd.h"
#include "CTextureAnimation.h"
#include "CStaticAnimationTemplate.h"


// 0x00421570 (was the stand-in CInventoryWnd_l::g_0x00421570 -- the real virtual, so the vtable slot reaches it)
int CInventoryWnd::OnProcessFrame()
{
    CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_OPF_stub::g_0x00573490())
    if (Activated == 1) {
        if (g_pDisplay->GameTimeMs> (unsigned)(LastUpdateTime + 0xc8)) {
            ++g_0x006304cc;
            EQ_PC* ci = g_pCharInfo;
            if (ci != 0) {
                CXWnd* w1 = (CXWnd*)(int)AltAdvLabel;
                if (w1 != 0) {
                    w1->Show((char)((unsigned)(ci)->Level >= 0x33u), 1); // 0x00572310
                    ci = g_pCharInfo;
                }
                CXWnd* w2 = (CXWnd*)(int)AltAdvGauge;
                if (w2 != 0) {
                    w2->Show((char)((unsigned)(ci)->Level >= 0x33u), 1); // 0x00572310
                }
            }
            UpdateMoneyDisplay(); // 0x004219dc
            LastUpdateTime = g_pDisplay->GameTimeMs;
        }
        if (g_0x006304cc > 0x1e) {
            if (ClassAnim != 0) {
                CTextureAnimation* childPtr = ClassAnim->Animation;   // the class animation piece's animation
                if (childPtr != 0)
                    childPtr->SetCurFrame(0); // 0x00596040
            }
            g_0x006304cc = 0;
        }
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in CXWnd_OPF_stub::g_0x00573490())
}
