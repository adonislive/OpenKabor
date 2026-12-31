extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // strcpy, strcmp (the real C runtime header)
// 0x0053069c CEverQuest::AcceptGroupInvite (ours; Mac, PPC and Zeal call it Follow, a note: in our client /follow is
// do_follow 0x004fc259, auto-follow, so Follow would mislead here; the message name OP_GroupFollow keeps the old meaning)

extern "C" {
EQPlayer* __cdecl GetPlayerFromName(const char*);  // 0x005081db
void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);  // 0x004f7ea2; OrdStrExp
void __cdecl send_message(int, int, char*, int, int);  // 0x0054e51a; SendMsg
void __cdecl do_lfg(EQPlayer*, char*);  // 0x004f9518; LfgFn

}


#include "StringTable.h"




#pragma optimize("y", off)
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h)
#include "Packets.h"   // doPlayer, message 0x203D / 0x4042 out
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
void CEverQuest::AcceptGroupInvite()   // 0x0053069c
{
    union {
        doPlayer msg;   // message 0x203D / 0x4042: accept the invite; only target and source (0x80 bytes) are sent
        struct { char names[0x80]; char msgBuf[120]; } chat;   // the chat line shares the frame block, after the two names
    } L;
    int zero = 0;
    char* iBuf = g_EverQuestinfo.InviterName;   // 0x007f6f7d
    int player = (int)GetPlayerFromName(iBuf);   // 0x005081db
    if (player != zero && (char)((EQPlayer*)player)->Type == (char)zero) {
        char* gBuf = g_EverQuestinfo.InviteParty;   // 0x007f6fbd
        if (strcmp(gBuf, g_0x0062ffe0) == 0) {  // 0x005c6940; 0x0062ffe0
            build_token_string_PARAM((char*)(L.chat.msgBuf), (int)(STR_YOU_NOTIFY_THAT_YOU_AGREE_TO_JOIN_THE_GROUP), iBuf, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        } else {
            char* args[2];
            args[0] = iBuf;
            args[1] = gBuf;
            orderedStringExpansion(L.chat.msgBuf,   // 0x004f7ea2
                g_pStringTable->getString(STR_YOU_NOTIFY_THAT_YOU_AGREE_TO, (bool*)(zero)), // 0x007f9490; 0x00550efe
                args, -1, zero);
        }
        dsp_chat(L.chat.msgBuf);
        g_pSelf->SetInvited(zero); // 0x0050c216
        g_InvitePending = (char)zero;   // 0x007f6afa
        strcpy(g_GroupLeader, iBuf);  // 0x005c63c0
        strcpy(L.msg.target, iBuf);  // 0x005c63c0
        strcpy(L.msg.source, g_pSelf->Name);  // 0x005c63c0
        if (g_EverQuestinfo.InviteNewGroup != (char)zero) {   // 0x007f6f7c
            g_EverQuestinfo.InviteNewGroup = (char)zero;   // 0x007f6f7c
            send_message((int)&g_world, OP_GroupFollow, L.msg.target, 0x80, 1);   // 0x0054e51a
        } else {
            send_message((int)&g_world, OP_AcceptGroupInvite, L.msg.target, 0x80, 1);   // 0x0054e51a
        }
        do_lfg(g_pSelf, "off");   // 0x004f9518; 0x005fb3a0
    } else {
        build_token_string_PARAM((char*)(L.chat.msgBuf), (int)(STR_CANNOT_JOIN_GROUP), iBuf, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        dsp_chat(L.chat.msgBuf, 0xd, 1);
        g_pSelf->SetInvited(zero); // 0x0050c216
        g_InvitePending = (char)zero;   // 0x007f6afa
    }
    g_EverQuestinfo.InviterName[0] = (char)zero;   // 0x007f6f7d
    g_EverQuestinfo.InviteParty[0] = (char)zero;   // 0x007f6fbd
}
#pragma optimize("", on)
