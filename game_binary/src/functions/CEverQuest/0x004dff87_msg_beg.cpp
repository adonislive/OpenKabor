#include "EQ_HSlider2.h"
#include "Packets.h"   // stealMsg, message 0x4125
#include "EQ_HSlider.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x004dff87 msg_beg
// __cdecl, EBP frame, 256B buffer, EBX=zero cache, EDI=1 const cache
// switch(*(char*)(data+6)) cases 0..4, compare-chain lowering, reverse body layout

extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" int g_0x00806154;    // numbuffer



#include "CEverQuest.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


void __cdecl msg_beg(unsigned char unused_param1, unsigned char unused_param2, stealMsg* msg)   // 0x004dff87; message 0x4125
{
    if (g_WaitingForServerAck > 0)
        g_WaitingForServerAck--;
    else
        g_WaitingForServerAck = 0;

    if (g_bNewUI == 0) {
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
    }

    char buffer[256];
    switch (msg->status) {
    case 0:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOUR_ATTEMPT_AT_BEGGING_WAS_UNSUCCESSFUL, 0), 0x10e, 1); // 0x007f9490; 0x00550efe
        break;
    case 1:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_BEGGED_PLATINUM), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Platinum += msg->money;
        break;
    case 2:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_BEGGED_GOLD), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Gold += msg->money;
        break;
    case 3:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_BEGGED_SILVER), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Silver += msg->money;
        break;
    case 4:
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_HAVE_BEGGED_COPPER), (char*)(_itoa(msg->money, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(buffer, 0x10e, 1); // 0x00537f99
        g_pCharInfo->Copper += msg->money;
        break;
    }
}
