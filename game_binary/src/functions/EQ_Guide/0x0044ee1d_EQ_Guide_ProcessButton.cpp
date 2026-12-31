#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // memcpy, strcpy, strlen (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0044ee1d EQ_Guide_ProcessButton  member function, ECX=this=ESI, RET 8 (2 stack args)


#include "StringTable.h"


#include "CEverQuest.h"

extern "C" {
    extern unsigned char g_0x0079856c;  // byte flag (defined in CEverQuest_data.cpp)
    char g_0x007952fc[];   // g_world (rdplib.h; its globals block says why the type stays); World (address taken)

    void send_message(void*, int, void*, int, int);           // 0x0054e51a; send_message
}
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c

#include "EQ_Guide.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void EQ_Guide::ProcessButton(short buttonGroup, short button)   // 0x0044ee1d
{
    soulMarkList buf_msg;        // -0x1fa4; message 0x41D1: our name and the soulmarks
    char buf_who[0x200];         // -0xa04
    char buf_tok[0x800];         // -0x804
    int  cnt;
    int  len;
    CEverQuest* pEQ;

    EQ_Guide* T = this;

    if (T->Active == 0) return;
    if (buttonGroup != 0) return;
    if (T->WaitingForPetition != 0) return;

    int state = T->Page;
    if (state == 0 && button == 0) {
        Deactivate();
        T->Page = 1;
        goto L_vf1;
    }

    pEQ = g_pEverQuest;
    if (state == 1) {
        if (T->ListUpdating != 0) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PROCESSING_UPDATE_AND_SORT_ON_LIST, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            return;
        }
        if (button < 0x200) {
            if (pEQ->Petitions[button].Id > -1) {
                T->WaitingForPetition = 1;
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_RETRIEVING_PETITION_PLEASE_WAIT, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                send_message(g_world, OP_PetitionCheckout, &g_pEverQuest->Petitions[button].Id, 4, 1);   // 0x0054e51a
                sprintf(buf_who, "all %s", g_pEverQuest->Petitions[button].UserName);  // 0x005c5f6c; 0x005fece4
                g_pEverQuest->Who(buf_who); // 0x0052f614
                return;
            }
        }
        if (button != 0x63) { if (state != 2) goto L_f4a6; goto L_sw; }
        Deactivate();
        T->Page = 0;
        goto L_vf1b;
    }
    else { if (state != 2) goto L_f4a6; goto L_sw; }

L_vf1:
    Activate();
    return;

L_vf1b:
    Activate();
    return;

L_sw:
    ;
    switch (button) {
        if (0) {
        L_case8:
            if (T->LogGuideLogChecked == 0) {
                T->LogGuideLogChecked = 1;
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_LOGGING_THIS_PETITION_TO_GUIDE_LOG, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                len = strlen(T->Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
                send_message(g_world, 0x41a3, &T->Petition, len, 1);   // 0x0054e51a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            }
            break;
        }
    case 0:
        build_token_string_PARAM((char*)(buf_tok), (int)(STR_USER_TEXT_GUIDE), T->Petition.user_text, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf_tok, 0x12, 1); // 0x00537f99
        break;
    case 1:
        build_token_string_PARAM((char*)(buf_tok), (int)(STR_GM_TEXT_GUIDE), T->GmTextEdit, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf_tok, 0xf, 1); // 0x00537f99
        break;
    case 2:
        goto L_case2;
    case 3: {
        int* sel = (int*)&T->Petition.urgency;
        if (*sel != 0) {
            *sel = *sel - 1;
            if (*sel < 0) *sel = 0;
            strcpy(buf_tok, g_pStringTable->getString(STR_STATUS_DOWNGRADED_TO_NORMAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            if (*sel == 1) strcpy(buf_tok, g_pStringTable->getString(STR_STATUS_DOWNGRADED_TO_URGENT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            if (*sel == 2) strcpy(buf_tok, g_pStringTable->getString(STR_STATUS_DOWNGRADED_TO_EMERGENCY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            g_pEverQuest->dsp_chat(buf_tok, 0x12, 1); // 0x00537f99
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THIS_PETITION_IS_ALREADY_AT_LOWEST, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        }
        break;
    }
    case 4: {
        int* sel = (int*)&T->Petition.urgency;
        if (*sel < 2) {
            *sel = *sel + 1;
            if (*sel > 2) *sel = 2;
            strcpy(buf_tok, g_pStringTable->getString(STR_STATUS_UPGRADED_TO_NORMAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            if (*sel == 1) strcpy(buf_tok, g_pStringTable->getString(STR_STATUS_UPGRADED_TO_URGENT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            if (*sel == 2) strcpy(buf_tok, g_pStringTable->getString(STR_STATUS_UPGRADED_TO_EMERGENCY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            g_pEverQuest->dsp_chat(buf_tok, 0x12, 1); // 0x00537f99
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THIS_PETITION_IS_ALREADY_AT_HIGHEST, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        }
        break;
    }
    case 5:
        if (T->UnavailableChecked == 0) {
            (T->Petition.unavailable)++;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_CANT_FIND_PETITIONER_UPPING_USER_UNAVAILABLE, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            T->UnavailableChecked = 1;
        } else {
            int* p = (int*)&T->Petition.unavailable;
            if (*p != 0) (*p)--;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FOUND_PETITIONER_DECREMENTING_USER_UNAVAILABLE_COUNT, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            T->UnavailableChecked = 0;
        }
        break;
    case 6:
        if (T->LogBugChecked == 0) {
            T->LogBugChecked = 1;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_LOGGING_THIS_PETITION_TO_BUG_FILE, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            len = strlen(T->Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
            send_message(g_world, 0x41a1, &T->Petition, len, 1);   // 0x0054e51a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        }
        break;
    case 7:
        if (T->LogFeedbackChecked == 0) {
            T->LogFeedbackChecked = 1;
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_LOGGING_THIS_PETITION_TO_FEEDBACK_FILE, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            len = strlen(T->Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
            send_message(g_world, 0x41a2, &T->Petition, len, 1);   // 0x0054e51a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        }
        break;
    case 8:
        goto L_case8;
    case 9:
        strcpy(T->Petition.GmText, T->GmTextEdit);  // 0x005c63c0
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_CHECKING_IN, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        len = strlen(T->Petition.GmText) + 0x4b0;  // 0x005c69d0; the message runs to GmText's end (0x4B0 = GmText's offset 0x4AC + 4)
        send_message(g_world, OP_PetitionCheckIn, &T->Petition, len, 1);   // 0x0054e51a
        goto L_ready;
    case 10:
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_UNDOING_CHECK_OUT, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        send_message(g_world, OP_PetitionUndoCheckout, &T->Petition, 4, 1);   // 0x0054e51a
        goto L_ready;
    case 11:
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_DELETING_THIS_PETITION, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        send_message(g_world, OP_PetitionDelete, &T->Petition, 4, 1);   // 0x0054e51a
L_ready:
        Deactivate();
        T->Page = 1;
        Activate();
        break;
    case 0x62:
        ExecuteCmd(0xd, 1, 0);   // 0x0054050c
        break;
        if (0) {
        L_case2:
            if (g_0x0079856c == 0 && g_pEverQuest->TypingMode() == 2) {   // 0x0054042d
                if (strlen(g_pEverQuest->InputBuffer) > 0) {  // 0x005c69d0
                    if (strlen(T->Petition.GmText) > 0) {  // 0x005c69d0
                        sprintf(T->GmTextEdit, "%s  %s: %s", T->Petition.GmText, (int)g_pCharInfo->Name, g_pEverQuest->InputBuffer);  // 0x005c5f6c; 0x005fecd8
                    } else {
                        sprintf(T->GmTextEdit, "%s: %s", (int)g_pCharInfo->Name, g_pEverQuest->InputBuffer);  // 0x005c5f6c; 0x005fecd0
                    }
                    T->GmTextEdit[1023] = 0;
                    g_pEverQuest->InputBuffer[0] = 0;
                    g_0x0079856c = 1;
                    g_pEverQuest->TextIORedrawPending = 1;
                    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GUIDE_TEXT_APPENDED_FROM_CHATLINE, 0), 0x12, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                } else {
                    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_NEED_TO_TYPE_THE_TEXT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                }
            } else {
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_BE_IN_CHAT_MODE, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            }
            break;
        }
    }

L_f4a6:
    // state 3
    if (T->Page == 3) {
        switch (button) {
        case 0:
            T->ApprovalTime = 0;
            T->Unknown116 = 1;
            break;
        case 1:
            T->Unknown116 = 0;
            T->ApprovalTime = 0;
            break;
        default:
            goto L_s4;
        }
        send_message(g_world, OP_Approve, T->ApprovalHandle, 0x64, 1);   // 0x0054e51a
        Deactivate();
        {
            int v = T->PreviousPage;
            if (v != -1) {
                T->Page = v;
                Activate();
                T->PreviousPage = -1;
            }
        }
    }
L_s4:

    // state 4
    if (T->Page == 4) {
        switch (button) {
        case 5: {
            int* e = &T->Entries[T->EntryIndex].category;
            if (*e == 3) {
                *e = 0;
                g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_NOTE_SWITCHING_SOULMARK_TO_CATEGORY_NULL, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            } else {
                *e = *e + 1;
            }
            break;
        }
        case 7: {
            int v = T->PrevEntry;
            if (v > -1) {
                T->EntryIndex = v;
                Deactivate();
                goto L_vf1;
            }
            break;
        }
        case 8: {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SAVING_SOULMARK_INFORMATION_TO_SERVER, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
            strcpy(buf_msg.name, g_pSelf->Name);  // 0x005c63c0
            for (cnt = 0; cnt < 0xc; cnt++) {
                memcpy(&buf_msg.marks[cnt], &T->Entries[cnt], sizeof(sMark));  // 0x005c6c50
            }
            send_message(g_world, OP_SoulMarkList, (char*)&buf_msg, sizeof(buf_msg), 1);   // 0x0054e51a
            Deactivate();
            break;
        }
        case 9: {
            int v = T->NextEntry;
            if (v > -1) {
                T->EntryIndex = v;
                Deactivate();
                goto L_vf1;
            }
            break;
        }
        }
    }
    return;
}
