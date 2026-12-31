#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x0044fa75 EQ_Guide_Warn
// Twin of EQ_Guide_Praise — only differences: msgId 0x4292, oneField=2
// __thiscall (ECX=this, RET 4, 1 stack param)

#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void   __cdecl send_message(void*, int, void*, int, int); // 0x0054e51a

#include "CEverQuest.h"


#include "StringTable.h"





#include "EQ_Guide.h"
void EQ_Guide::Warn(char* args)   // 0x0044fa75 (char*: Mac, PPC; was unsigned char*)
{
    int zero = 0;
    char buf32[32];
    char buf64[64];
    sMark msg;   // message 0x41D2: a soulmark (warning)

    if (Active != zero && Page == 4) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_EXIT_CURRENT_SOULMARK_INQUIRY_BY_HITTING_THE_DONE_BUTTON_BEFORE, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    unsigned char* p = (unsigned char*)g_pEverQuest // 0x00545aae
        ->GrabFirstWord(args, buf64);   // 0x00545aae
    buf64[63] = (char)zero;
    p = (unsigned char*)g_pEverQuest // 0x00545aae
        ->GrabFirstWord((char*)p, buf32);
    buf32[31] = (char)zero;
    if (buf64[0] == zero || buf32[0] == zero || *p == zero) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_IS_WARN_TARGET_NAME_TARGET, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    int len = strlen((char*)p);  // 0x005c69d0
    if (len > 0xff) p[0xff] = (unsigned char)zero;
    strcpy(msg.Name, buf64);  // 0x005c63c0
    strcpy(msg.stationNum, buf32);  // 0x005c63c0
    strcpy(msg.gmName, g_pSelf->Name);  // 0x005c63c0
    msg.gmstationNum[0] = (unsigned char)zero;
    msg.timeStamp = zero;
    msg.category = 2;
    strcpy(msg.text, (char*)p);  // 0x005c63c0
    send_message(&g_world, OP_SoulMarkAdd, &msg, sizeof(msg), 1);   // 0x0054e51a
}
