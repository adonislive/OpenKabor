#include "EQ_Bag.h"
#include "Packets.h"   // chestLock, message 0x40D7
#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQPlayer.h"
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "CContainerMgr.h"
// 0x004e38da msg_chest_lock
// __cdecl, EH-prolog, two new EQ_Container() sites (states 0/1), new-ui vs classic UI paths.
// Twin: 0x004df3ab msg_send_corpse_con (same class, new EQ_Container + EH + EQ_Main slots).

extern "C" unsigned char g_0x008092d8;   // is_new_ui
class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "EQ_Main.h"
#include "CEverQuest.h"
extern "C" int g_0x007d0258;   // g_characterStatusEffect


#include "StringTable.h"
#include "EQMisc.h"   // g_bNewUI





void msg_chest_lock(chestLock* msg)   // 0x004e38da; message 0x40D7
{
    if (g_WaitingForServerAck > 0)
        g_WaitingForServerAck = g_WaitingForServerAck - 1;
    else
        g_WaitingForServerAck = 0;

    if (g_pSelf != 0 && (short)g_pSelf->SpawnId == (short)msg->id) {
        if (msg->status != 0) {
            if (g_bNewUI != 0) {
                if (g_pContainerMgr->WorldContainer == 0) {   // 0x0063d6b8
                    EQ_Container* container = new EQ_Container();
                    if (container == 0)
                        goto done;
                    container->Capacity = (char)msg->capacity;
                    container->IconID = (short)msg->image_nbr;
                    container->Combine = (char)msg->type;
                    container->isOpen = 1;
                    container->SizeCapacity = 10;
                    container->WeightReduction = 0;
                    EQ_Item** dp = &container->items[0];
                    for (int n = 10; n != 0; n--) *dp++ = 0;
                    g_pContainerMgr->OpenWorldContainer(container, msg->sernbr); // 0x0063d6b8; 0x00416549
                    goto clear_status;
                }
            } else {
                if (g_pEQMain == 0)
                    goto clear_status;
                if (g_pEQMain->WorldContainer == 0) {
                    g_pEQMain->WorldContainer = new EQ_Container();
                    if (g_pEQMain->WorldContainer == 0)
                        goto done;
                    g_pEQMain->WorldContainer->Capacity = (char)msg->capacity;
                    g_pEQMain->WorldContainer->IconID = (short)msg->image_nbr;
                    g_pEQMain->WorldContainer->Combine = (char)msg->type;
                    g_pEQMain->WorldContainer->isOpen = 1;
                    g_pEQMain->WorldContainer->SizeCapacity = 10;
                    g_pEQMain->WorldContainer->WeightReduction = 0;
                    g_pEQMain->WorldContainerId = msg->sernbr;
                    for (int i = 0; i < 10; i++)
                        g_pEQMain->WorldContainer->items[i] = 0;
                    if (g_pBag1->Active != 0) {
                        (g_pBag1->Container)->isOpen = 0;
                        g_pBag1->Deactivate();
                        g_pBag1->Container = 0;
                    }
                    g_pBag1->Container = (EQ_Container*)g_pEQMain->WorldContainer;
                    g_pBag1->Activate(-1);   // 0x0043d728
                    goto done;
                }
            }
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_ERROR_TRIED_TO_LOCK_A_CHEST, 0)); // 0x007f9490; 0x00550efe
            goto clear_status;
        }
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_IN_USE, 0)); // 0x007f9490; 0x00550efe
    }

clear_status:
    g_WaitingForNPC = 0;
done:
    ;
}
