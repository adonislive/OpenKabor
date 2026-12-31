#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "EQ_PC.h"
#include <stdlib.h>  // atol (the real C runtime header)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x00537476 CEverQuest::DoSplit(char* commandArgs)

extern "C" {
    // the 7 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World object (CEverQuest_data.cpp)
}

extern "C" void send_message(int world, int opcode, char* buf, int size, int flag);  // 0x0054e51a; send_message

#include "CEverQuest.h"

#include "StringTable.h"



#include "EQMisc.h"   // g_GroupLeader
#include "Packets.h"   // moneySplit, message 0x4131 out
void CEverQuest::DoSplit(char* commandArgs)   // 0x00537476
{
    char silverBuffer[64];
    char goldBuffer[64];
    char platinumBuffer[64];
    moneySplit split;   // message 0x4131: split these coins with the group

    char* nextWordPtr;
    char* rest;
    int platinumAmount;
    int goldAmount;
    int silverAmount;
    int copperAmount;

    if (g_GroupLeader[0] == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SPLIT_NO_GROUP, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        return;
    }
    if (g_WaitingForServerAck > 0)
        return;
    nextWordPtr = g_pEverQuest->GrabFirstWord(commandArgs, platinumBuffer); // 0x00545aae
    platinumAmount = atol(platinumBuffer);  // 0x005c676b
    rest = g_pEverQuest->GrabFirstWord(nextWordPtr, goldBuffer); // 0x00545aae
    goldAmount = atol(goldBuffer);  // 0x005c676b
    rest = g_pEverQuest->GrabFirstWord(rest, silverBuffer); // 0x00545aae
    silverAmount = atol(silverBuffer);  // 0x005c676b
    copperAmount = atol(rest);  // 0x005c676b
    if (copperAmount + silverAmount + goldAmount + platinumAmount < 1) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PLEASE_INPUT_A_VALID_NUMBER_OF, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_SPLIT_PLATINUM_GOLD_SILVER_COPPER, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_E_G_SPLIT_0_1_5, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        return;
    }
    if (platinumAmount > 0) {
        if (platinumAmount > g_pCharInfo->Platinum) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_DONT_HAVE_THAT_MUCH_PLATINUM, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            return;
        }
    }
    else
        platinumAmount = 0;
    if (goldAmount > 0) {
        if (goldAmount > g_pCharInfo->Gold) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_DONT_HAVE_THAT_MUCH_GOLD, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            return;
        }
    }
    else
        goldAmount = 0;
    if (silverAmount > 0) {
        if (silverAmount > g_pCharInfo->Silver) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_DONT_HAVE_THAT_MUCH_SILVER, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            return;
        }
    }
    else
        silverAmount = 0;
    if (copperAmount > 0) {
        if (copperAmount > g_pCharInfo->Copper) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_DONT_HAVE_THAT_MUCH_COPPER, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            return;
        }
    }
    else
        copperAmount = 0;
    {
        EQ_HSlider2* slider2 = g_pHSlider2;
        if (slider2 != 0 && slider2->Active != 0)
            slider2->Deactivate();
    }
    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }
    split.copper = copperAmount;
    g_pCharInfo->Copper -= copperAmount;
    split.silver = silverAmount;
    g_pCharInfo->Silver -= silverAmount;
    split.gold = goldAmount;
    g_pCharInfo->Gold -= goldAmount;
    split.platinum = platinumAmount;
    g_pCharInfo->Platinum -= platinumAmount;
    send_message((int)&g_world, OP_Split, (char*)&split, sizeof(split), 1);   // 0x0054e51a
}
