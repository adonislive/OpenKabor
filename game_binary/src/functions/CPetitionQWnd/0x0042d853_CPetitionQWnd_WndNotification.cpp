#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <stdio.h>  // sprintf, sscanf (the real C runtime header)
#include <string.h>  // strcpy, strlen, memset (the real C runtime header)
#include "CPetitionQWnd.h"
#include "CSidlScreenWnd.h"
#include "CListWnd.h"
#include "CXWnd.h"
#include "CEditWnd.h"
#include "CStmlWnd.h"
#include "CButtonWnd.h"
// 0x0042d853 CPetitionQWnd_WndNotification (monster, 484 instr)
// __thiscall, this=ESI, sender=EDI, msg=EAX, RET 0xC, plain EBP frame (no SEH)

class CEverQuest;
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void  send_message(void*, int, void*, int, int);  // 0x0054e51a; send_message/OpCode
extern "C" void  do_inquire(EQPlayer*, char*);   // 0x004fa64b

struct CXStr_t_42d853 { int rep; int GetLength() { return rep ? *(int*)(rep + 8) : 0; } };   // this file's inline length accessor
#include "CXStr.h"



#include "StringTable.h"


#include "CEverQuest.h"
#include "Packets.h"   // ItemViewRequest_Struct, message 0x4264 out



int CPetitionQWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0042d853
{
    char buf_big[0x400];
    char buf_mid[0x100];
    ItemViewRequest_Struct pkt;   // message 0x4264: the item link clicked in the petition text

    if (0) {
L_m150:
        AddGMText(); // 0x0042e021
        return 0;
L_m198:
        {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_DELETING_THIS_PETITION, 0), 0x12, 1); // 0x007f9490; 0x00550efe
            send_message(&g_world, OP_PetitionDelete, &Petition, 4, 1);   // 0x0054e51a
            SetButtonsForPetition(1, 0); // 0x0042e5a4
            ClearCurrentPetition();   // 0x0042e2a0
        }
        return 0;
L_m16c:
        {
            if (Petition.urgency < 2) {
                Petition.urgency = Petition.urgency + 1;
                if (Petition.urgency > 2) Petition.urgency = 2;
                strcpy(buf_big, g_pStringTable->getString(STR_STATUS_UPGRADED_TO_NORMAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                if (Petition.urgency == 1)
                    strcpy(buf_big, g_pStringTable->getString(STR_STATUS_UPGRADED_TO_URGENT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                if (Petition.urgency == 2)
                    strcpy(buf_big, g_pStringTable->getString(STR_STATUS_UPGRADED_TO_EMERGENCY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                g_pEverQuest->dsp_chat(buf_big, 0x12, 1); // 0x00537f99
            } else {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_THIS_PETITION_IS_ALREADY_AT_HIGHEST, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            }
            SetPriorityDisplay(); // 0x0042df16
        }
        return 0;
L_m15c:
        {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_LOGGING_THIS_PETITION_TO_FEEDBACK_FILE, 0), 0x12, 1); // 0x007f9490; 0x00550efe
            int len = strlen(Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
            send_message(&g_world, 0x41a2, &Petition, len, 1);   // 0x0054e51a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            ((CXWnd*)LogFeedbackButton)->IsEnabled = 0;
        }
        return 0;
L_m160:
        {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_LOGGING_THIS_PETITION_TO_GUIDE_LOG, 0), 0x12, 1); // 0x007f9490; 0x00550efe
            int len = strlen(Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
            send_message(&g_world, 0x41a3, &Petition, len, 1);   // 0x0054e51a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            ((CXWnd*)LogGuideButton)->IsEnabled = 0;
        }
        return 0;
    }

    if (msg == 9) {
        UndoCheckout(); // 0x0042e24a
    }
    else if (msg == 6) {
        if (sender == GMInput) { AddGMText(); return 0; } // 0x0042e021
    }
    else if (msg == 0x1a) {
        int itemId;
        if (sender == UserText &&
            sscanf((char*)data, "%6d%[^\0]", &itemId, buf_mid) == 2) {  // 0x005c6729; 0x005fc6e4
            memset(&pkt, 0, sizeof(pkt));  // 0x005c6810
            pkt.item_id = (short)itemId;
            strcpy(pkt.item_name, buf_mid);  // 0x005c63c0
            send_message(&g_world, OP_ItemLinkResponse, &pkt, sizeof(pkt), 1);   // 0x0054e51a
        }
    }
    else if (msg == 0xd) {
        if (sender == GMInput) {
            AddGMTextButton->IsEnabled = (char)(((CXStr_t_42d853*)&GMInput->GetWindowTextA())->GetLength() != 0);
            return 0;
        }
    }
    else if (msg == 1) {
        if (sender == PetitionList && Petition.id_num == -1) {
            CheckOutButton->IsEnabled = 1;
            int sel = PetitionList->GetCurSel(); // 0x00578e40
            int itemData = PetitionList->GetItemData(sel); // 0x00578e80
            strcpy(SelectedNumber, g_pEverQuest->Petitions[itemData].UserName);  // 0x005c63c0
            return 0;
        }
        else if (sender == AddGMTextButton) {
            goto L_m150;
        }
        else if (sender == DecreasePriorityButton) {
            if (Petition.urgency != 0) {
                Petition.urgency = Petition.urgency - 1;
                if (Petition.urgency < 0) Petition.urgency = 0;
                strcpy(buf_big, g_pStringTable->getString(STR_STATUS_DOWNGRADED_TO_NORMAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                if (Petition.urgency == 1)
                    strcpy(buf_big, g_pStringTable->getString(STR_STATUS_DOWNGRADED_TO_URGENT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                if (Petition.urgency == 2)
                    strcpy(buf_big, g_pStringTable->getString(STR_STATUS_DOWNGRADED_TO_EMERGENCY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                g_pEverQuest->dsp_chat(buf_big, 0x12, 1); // 0x00537f99
            } else {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_THIS_PETITION_IS_ALREADY_AT_LOWEST, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            }
            SetPriorityDisplay(); // 0x0042df16
            return 0;
        }
        else if (sender == IncreasePriorityButton) {
            goto L_m16c;
        }
        else if (sender == LogBugButton) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_LOGGING_THIS_PETITION_TO_BUG_FILE, 0), 0x12, 1); // 0x007f9490; 0x00550efe
            int len = strlen(Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
            send_message(&g_world, 0x41a1, &Petition, len, 1);   // 0x0054e51a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            LogBugButton->IsEnabled = 0;
            return 0;
        }
        else if (sender == LogFeedbackButton) {
            goto L_m15c;
        }
        else if (sender == LogGuideButton) {
            goto L_m160;
        }
        else if (sender == CheckOutButton) {
            int sel = PetitionList->GetCurSel(); // 0x00578e40
            int itemData = PetitionList->GetItemData(sel); // 0x00578e80
            if (sel == -1) return 0;
            SetButtonsForPetition(0, 0); // 0x0042e5a4
            PetitionList->SetCurSel(-1); // 0x00579af0
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_RETRIEVING_PETITION_PLEASE_WAIT, 0), 0x12, 1); // 0x007f9490; 0x00550efe
            send_message(&g_world, OP_PetitionCheckout,   // 0x0054e51a
                (char*)&g_pEverQuest->Petitions[itemData].Id, 4, 1);
            sprintf(buf_big, "%s %s",  // 0x005c5f6c; 0x005fc4c4
                g_pStringTable->getString(STR_ALL, 0), // 0x007f9490; 0x00550efe
                g_pEverQuest->Petitions[itemData].UserName);
            g_pEverQuest->Who(buf_big); // 0x0052f614
            return 0;
        }
        else if (sender == UndoCheckButton) {
            UndoCheckout(); // 0x0042e24a
            return 0;
        }
        else if (sender == CheckInButton) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_CHECKING_IN, 0), 0x12, 1); // 0x007f9490; 0x00550efe
            int len = strlen(Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
            send_message(&g_world, OP_PetitionCheckIn, &Petition, len, 1);   // 0x0054e51a
            SetButtonsForPetition(1, 0); // 0x0042e5a4
            ClearCurrentPetition();   // 0x0042e2a0
            return 0;
        }
        else if (sender == DeleteButton) {
            goto L_m198;
        }
        else {
            CXWnd* w19c = UnavailableButton;
            if (sender == w19c) {
                w19c->Show(0, 1); // 0x00572310
                AvailableButton->Show(1, 1); // 0x00572310
                Petition.unavailable = Petition.unavailable + 1;
                sprintf(buf_big, "%d", Petition.unavailable);  // 0x005c5f6c; 0x005fb348
                UnavailableCount->SetWindowTextA((const char*)buf_big);
                return 0;
            }
            if (sender == AvailableButton) {
                w19c->Show(1, 1); // 0x00572310
                AvailableButton->Show(0, 1); // 0x00572310
                Petition.unavailable = Petition.unavailable - 1;
                sprintf(buf_big, "%d", Petition.unavailable);  // 0x005c5f6c; 0x005fb348
                UnavailableCount->SetWindowTextA((const char*)buf_big);
                return 0;
            }
            if (sender == InquireButton) {
                sprintf(buf_mid, "%s %s", Petition.char_name, Petition.user_handle);  // 0x005c5f6c; 0x005fc4c4
                do_inquire(g_pSelf, buf_mid);   // 0x004fa64b
            }
        }
    }
    return CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
L_end:
    return 0;
}
