#include "CEverQuest.h"
#include "CDisplay.h"
#include "CXPoint.h"
#include "EQ_PC.h"
#include "CXWndManager.h"

// 0x00419396 CCursorAttachment_OnProcessFrame


#include "CCursorAttachment.h"
int CCursorAttachment::OnProcessFrame()   // 0x00419396
{
    CXWnd::OnProcessFrame();   // 0x00573490 (was the stand-in ((CCursor_opf_v*)this)->OnProcessFrame_g_0x00573490())
    if (Activated) {
        int type = AttachType;
        CDisplay* pDisplay = g_pDisplay;
        if ((type == 3 && !pDisplay->CursorMoneyType) ||
            (type == 2 && !pDisplay->CursorHasItem)) {
            Deactivate();   // slot 34
        } else {
            CXPoint pt = g_pCXWndManager->AbsMouse;   // 0x00809db4
            pt.x++;
            pt.y++;
            Move(*(CXPoint*)&pt); // 0x00573560
        }
    } else {
        if (g_pEverQuest->GameState != 5)
            goto done;
        {
            CDisplay* pDisplay = g_pDisplay;
            if (pDisplay->CursorMoneyType) {
                Activate(0, 3, -1, -1);   // 0x00418abb
            } else {
                if (!pDisplay->CursorHasItem) {
                    EQ_PC* pChar = g_pCharInfo;
                    if (!pChar)
                        goto done;
                    if (!pChar->Inventory[0])
                        goto done;
                }
                Activate(0, 2, -1, -1);   // 0x00418abb
                g_pDisplay->CursorHasItem = 1;
            }
        }
    }
done:
    return 0;
}
