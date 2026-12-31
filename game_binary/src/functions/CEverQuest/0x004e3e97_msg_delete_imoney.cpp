#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // changeMoney, message 0x41B0 in and 0x41B3 out
#include "EQ_HSlider.h"
#include <string.h>  // strcpy, strcmp (the real C runtime header)
#include "EQ_PC.h"
extern "C" unsigned char g_0x008092d8;
#include "EQ_Main.h"
#include "EQMisc.h"   // g_bNewUI
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void  __cdecl send_message(void*, int, char*, int, int);   // 0x0054e51a
extern "C" void __cdecl msg_delete_imoney(changeMoney* msg)   // 0x004e3e97; message 0x41B0
{
    changeMoney reply;
    unsigned int currencyType;
    unsigned int amountToRemove;
    int current;
    int *currencySlotPtr;
    if (g_pCharInfo != 0 &&
        strcmp(g_pCharInfo->Name, msg->name) == 0) {  // 0x005c6940
        if (g_bNewUI == 0) {
            if (g_pHSlider2 == 0) {
                if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                    g_pHSlider->Cancelled = 1;
                    g_pHSlider->Deactivate();
                }
            } else if (g_pHSlider2->Active == 0) {
                if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                    g_pHSlider->Cancelled = 1;
                    g_pHSlider->Deactivate();
                }
            } else {
                g_pHSlider2->Deactivate();
                if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                    g_pHSlider->Cancelled = 1;
                    g_pHSlider->Deactivate();
                }
            }
        }
        strcpy(reply.name, msg->name);  // 0x005c63c0
        amountToRemove = msg->qty;
        currencyType = msg->type;
        reply.type = currencyType;
        reply.qty = amountToRemove;
        switch (currencyType) {
        case 1: current = g_pCharInfo->Platinum; currencySlotPtr = &g_pCharInfo->Platinum; break;
        case 2: current = g_pCharInfo->Gold; currencySlotPtr = &g_pCharInfo->Gold; break;
        case 3: current = g_pCharInfo->Silver; currencySlotPtr = &g_pCharInfo->Silver; break;
        case 4: current = g_pCharInfo->Copper; currencySlotPtr = &g_pCharInfo->Copper; break;
        default:
            return;
        }
        if ((int)amountToRemove > current) {
            reply.qty = current;
            *currencySlotPtr = 0;
        } else {
            *currencySlotPtr = current - amountToRemove;
        }
        if (g_pEQMain != 0)
            g_pEQMain->NeedsRedraw = 1;
        send_message(&g_world, OP_DeleteMoneyReply, (char*)&reply, 0x48, 1);   // 0x0054e51a
    }
}
