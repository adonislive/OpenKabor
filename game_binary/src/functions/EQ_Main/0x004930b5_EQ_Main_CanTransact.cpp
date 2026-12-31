#include "EQ_ItemData.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EQPlayer.h"
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
// 0x004930b5 EQ_Main_CanTransact
extern "C" int g_0x007d0258;
#include "EQ_Main.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_WaitingForServerAck
int EQ_Main::CanTransact()   // 0x004930b5
{
    int zero = 0;
    int ret = 1;
    if(g_WaitingForNPC) ret = 0;
    if(g_WaitingForServerAck) ret = 0;
    if(g_pMerchant || g_pBanker || g_pCorpse || g_pGMSpawn) ret = 0;
    if(g_LeaveWorld) ret = 0;   // 0x00799777
    { int self = (int)g_pSelf;
    if(self) {
        EQPMInfo* actor = ((EQPlayer*)self)->ActorInfo;
        if((int)(actor)->DeathTimer) ret = 0;
        if((int)(actor)->AttachedEntity) ret = 0;
    } }
    if(g_pHSlider->Active ||
       g_pHSlider2->Active ||
       g_pItemData->Active) ret = 0;
    return ret;
}
