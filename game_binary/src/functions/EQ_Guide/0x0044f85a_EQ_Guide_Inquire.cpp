#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x0044f85a EQ_Guide_Inquire
// Same family as Praise/Warn but: 1 GrabFirstWord, 3 error paths, smaller msg (0xc0)
// __thiscall (ECX=this, RET 4, 1 stack param)

#include <string.h>  // strcpy, strlen (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void   __cdecl send_message(void*, int, void*, int, int); // 0x0054e51a

#include "CEverQuest.h"


#include "StringTable.h"





#include "EQ_Guide.h"
void EQ_Guide::Inquire(char* args)   // 0x0044f85a (char*: Mac, PPC; was unsigned char*)
{
    int zero = 0;
    char buf64[64];
    soulMarkReqMsg msg;   // message 0x41D0: ask for this player's soulmarks

    if (Active != zero) {
        int page = Page;
        if (page == 2 || page == 3) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_EXIT_CURRENT_PETITION_OR, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            return;
        }
    }
    if (Active != zero && Page == 4) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_EXIT_CURRENT_SOULMARK_INQUIRY_BY_HITTING_THE_DONE_BUTTON, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    unsigned char* p = (unsigned char*)g_pEverQuest // 0x00545aae
        ->GrabFirstWord(args, buf64);   // 0x00545aae
    buf64[63] = (char)zero;
    if (buf64[0] == zero || *p == zero) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_IS_INQUIRE_TARGET_NAME_TARGET, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }

    int len = strlen((char*)p);  // 0x005c69d0
    if (len > 0x1f) p[0x1f] = (unsigned char)zero;
    strcpy(msg.gmName, g_pSelf->Name);  // 0x005c63c0
    msg.gmstationNum[0] = (unsigned char)zero;
    strcpy(msg.name, buf64);  // 0x005c63c0
    strcpy(msg.stationNum, (char*)p);  // 0x005c63c0
    send_message(&g_world, OP_SoulMarkUpdate, &msg, sizeof(msg), 1);   // 0x0054e51a
}
