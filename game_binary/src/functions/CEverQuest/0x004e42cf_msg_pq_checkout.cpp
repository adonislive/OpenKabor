#include "EQ_Guide.h"
#include "Packets.h"   // petitionQtype, message 0x418E
#include <string.h>  // memcpy, strcpy (the real C runtime header)
#include "CPetitionQWnd.h"
// 0x004e42cf msg_pq_checkout
// Mac and PPC name it, msg_pq_checkout(const petitionQtype*, int), the same record; ours was msg_petition_checkout (file
// handlePetitionRequest). Message 0x418E (PetitionCheckout).
// __cdecl free function, EBX zero cache (17 uses)
// AND-positive condition + goto so getString block lays out BEFORE bigblock

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)



#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

void __cdecl msg_pq_checkout(const petitionQtype* msg, int dataSize)   // 0x004e42cf; message 0x418E
{
    char messageBuffer[512];
    int zero = 0;

    if (g_bNewUI != zero && (int)g_pPetitionQWnd != zero &&
        g_pPetitionQWnd->Activated != zero) {
        if (msg->id_num != -1) {
            g_pPetitionQWnd->CheckedOut(msg, dataSize); // 0x0042e20c
            return;
        }
        goto getstr;
    }
    g_pGuide->WaitingForPetition = zero;          // O_Guide[0x27] = 0
    if (msg->id_num == -1) {
getstr:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_FAILED_TO_CHECKOUT_PETITION_IT_IS, (bool*)(zero)), 0x12, 1); // 0x007f9490; 0x00550efe
        return;
    }
    // bigblock (notNewUI && msg->id_num != -1)
    memcpy(&g_pGuide->Petition, msg, dataSize);  // 0x005c6c50; on purpose: the server's petition record (dataSize bytes) lands whole on Petition (petitionQtype, GmText included; EQ_Guide.h +0x118..+0x9C3); the new-UI path above hands the same record to CPetitionQWnd::CheckedOut, which copies it the same way
    g_pGuide->UnavailableChecked = zero;          // O_Guide[0x28] = 0
    strcpy(g_pGuide->GmTextEdit, g_pGuide->Petition.GmText);  // 0x005c63c0; strcpy
    g_pGuide->LogBugChecked = zero;          // O_Guide[0x29] = 0
    g_pGuide->LogFeedbackChecked = zero;          // O_Guide[0x2a] = 0
    g_pGuide->LogGuideLogChecked = zero;          // O_Guide[0x2b] = 0
    g_pGuide->Deactivate();           // (**(O_Guide+8))()
    g_pGuide->Page = 2;             // O_Guide[0x23] = 2
    g_pGuide->Activate();           // (**(O_Guide+4))()
    build_token_string_PARAM((char*)messageBuffer, (int)(STR_USER_TEXT_PETITIONQWND), g_pGuide->Petition.user_text, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat((char*)messageBuffer, 0x12, 1); // 0x00537f99
}
