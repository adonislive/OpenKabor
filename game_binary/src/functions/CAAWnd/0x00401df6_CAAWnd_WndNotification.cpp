#include "CCursorAttachment.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CXWnd.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "CListWnd.h"
#include "CButtonWnd.h"
#include "CAAWnd.h"
// 0x00401df6 CAAWnd_WndNotification
// __thiscall, this=ESI, EBP frame, EBX=const-1 cache (return value)
// branches=39, loops=6, calls=14, RET 12

struct CCursorAttachment;

extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void  __cdecl send_message(void*, int, char*, int, int); // 0x0054e51a; send





#include "CSidlScreenWnd.h"
int CAAWnd::WndNotification(CXWnd* controlId, unsigned int notificationType, void* notificationData)   // 0x00401df6
{
    char formatBuffer[1024];
    char messageBuffer[256];
    unsigned char v;
    int count;
    int i;
    int returnValue = 1;

    if (notificationType != 1)
        goto LAB_BASE;

    if ((int)controlId == (int)DoneButton)
        Deactivate();

    if ((int)controlId == (int)LessExpButton) {
        v = (unsigned char)g_pCharInfo->AlternateAdvancementShareOfExpPercent;
        if (v > 0) {
            g_pCharInfo->AlternateAdvancementShareOfExpPercent = v - 10;
            SendNewPercent();   // 0x004020d2
        }
        Update();
        return returnValue;
    }
    if ((int)controlId == (int)MoreExpButton) {
        v = (unsigned char)g_pCharInfo->AlternateAdvancementShareOfExpPercent;
        if (v < 100) {
            g_pCharInfo->AlternateAdvancementShareOfExpPercent = v + 10;
            SendNewPercent();   // 0x004020d2
        }
        Update();
        return returnValue;
    }
    if ((int)controlId == (int)TrainButton) {
        if (SelectedRow < 0) return returnValue;
        sprintf(formatBuffer, "buy %d", Abilities[SelectedTab][SelectedRow][0]);  // 0x005c5f6c; 0x005fb390
        strcpy(messageBuffer, formatBuffer);  // 0x005c63c0
        send_message(&g_world, OP_AAAction, messageBuffer, 0x100, 1);   // 0x0054e51a; message 0x4214: a 256-byte text command, here "buy <ability>"; the Server reads it as text (Handle_OP_AAAction: "on <percent>", "off", "buy <ability>"), so it has no record
        TrainButton->IsEnabled = 0;
        return returnValue;
    }
    if ((int)controlId == (int)HotButton) {
        if (SelectedRow < 0) return returnValue;
        int ability = Abilities[SelectedTab][SelectedRow][0];
        g_pCursorAttachment->Activate(0, 4, ability + 0x78, -1);
        goto LAB_BASE;
    }

    count = NumGroups;
    for (i = 0; i < count; i++) {
        if ((int)controlId == (int)Lists[i])
            goto LAB_LIST_FOUND;
    }
    if ((int)controlId == (int)Subwindows) {
        int target = *(int*)((int)notificationData + 8);
        int k;
        for (k = 0; k < count; k++) {
            if (target == (int)Pages[k]) {
                if (Lists[SelectedTab] != 0) {
                    Lists[SelectedTab]->SetCurSel(-1); // 0x00579af0
                    SelectedRow = -1;
                    SelectedTab = k;
                    UpdateSelected(); // 0x00401789
                    Update();
                }
                return 1;
            }
        }
    }

LAB_BASE:
    returnValue = ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(controlId, notificationType, notificationData); // 0x0056e920
    return returnValue;

LAB_LIST_FOUND:
    {
        int sel = Lists[i]->GetCurSel(); // 0x00578e40
        int j = 0;
        int count2 = ListCount[SelectedTab];
        for (; j < count2; j++) {
            if (Abilities[SelectedTab][j][1] == sel) {
                SelectedRow = j;
                UpdateSelected(); // 0x00401789
                return returnValue;
            }
        }
        return returnValue;
    }
}
