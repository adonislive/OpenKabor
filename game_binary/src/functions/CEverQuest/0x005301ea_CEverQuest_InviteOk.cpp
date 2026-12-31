#include "EQMisc.h"   // g_EverQuestinfo
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQPlayer.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8

// 0x005301ea CEverQuest::InviteOk
#include "CEverQuest.h"
void CEverQuest::InviteOk(char* unused)   // 0x005301ea
{
    g_pSelf->SetInvited(0); // 0x0050c216
    g_InvitePending = 0;   // 0x007f6afa
    g_EverQuestinfo.InviterName[0] = 0;   // 0x007f6f7d
    g_EverQuestinfo.InviteParty[0] = 0;   // 0x007f6fbd
}
