#include "EQPlayer.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8

// 0x004fd38d /invite


#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb

class EQPlayer;   // Mac / PPC parameter type of do_invite
// 0x004fd38d
void do_invite(EQPlayer*, char*)
{
    if (!allowslashcommand())
        return;
    if (g_InvitePending || g_pSelf->IsInvited()) // 0x0050c209
        g_pEverQuest->AcceptGroupInvite(); // 0x0053069c
    else
        g_pEverQuest->Invite(); // 0x005302c1
}
