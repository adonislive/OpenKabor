#include "EQ_HSlider2.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQ_PC.h"
extern int g_0x00798ab4; // g_resource[0] count
extern int g_0x00798ab8; // g_resource[1] capacity
extern int g_0x00798abc; // g_resource[2] flags
extern int g_0x00798ac0; // g_resource[3] lastID
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x005473c3 ProcessLimboBuffer
// Mac __Z18ProcessLimboBufferv, PPC ProcessLimboBuffer__Fv (Zeal hooks it as MainLoop, its own name for the call); the old
// label and file name were ProcessLimboBuffer_fn_main_loop.

extern "C" unsigned char g_0x008092d8;  // is_new_ui
#include "EQ_Main.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (address taken)
#include "CEverQuest.h"
class EQ_Item;

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

extern "C" int send_message(int world, int opcode, char* data, int len, bool flag);   // 0x0054e51a
void __cdecl BuildMoneyText(long plat, long gold, long silver, long copper, char* out);   // definer's C++ declaration; 0x004f8ee3

#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // msgLimboMoney 0x419A, moveItem 0x412C (out)




void __cdecl ProcessLimboBuffer()   // 0x005473c3
{
    char messageBuffer[512];
    char moneyText[128];
    msgLimboMoney limboMoney;   // message 0x419A: the limbo coins just added to the character
    moveItem moveItemData;   // message 0x412C: the limbo item onto the cursor
    int bagSlotIndex;
    int* foundSlot;
    EQ_Item** handleIterator;
    short itemId;
    short itemId2;

    int item;
    int limboIndex;
    char* itemPtr;
    EQ_Item** limboSlot;
    int hasResources = 0;
    EQ_PC* charInfoPtr;
    if (g_WaitingForServerAck <= 0 && (charInfoPtr = g_pCharInfo) != 0) {
        int* resourcePtr = &g_LimboPlat;   // 0x00798ab4
        do {
            if (*resourcePtr > 0)
                hasResources = 1;
            resourcePtr++;
        } while ((int)resourcePtr < (int)(&g_LimboPlat + 4));   // 0x00798ac4

        if (hasResources) {
            if (g_bNewUI == 0) {
                if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
                    g_pHSlider2->Deactivate();
                if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                    g_pHSlider->Cancelled = 1;
                    g_pHSlider->Deactivate();
                }
                g_pEQMain->NeedsRedraw = 1;
                charInfoPtr = g_pCharInfo;
            }
            int resourceIndex = 0;
            do {
                switch (resourceIndex) {
                case 0:
                    charInfoPtr->Platinum += g_LimboPlat;   // 0x00798ab4
                    limboMoney.plat = g_LimboPlat;   // 0x00798ab4
                    charInfoPtr = g_pCharInfo;
                    break;
                case 1:
                    charInfoPtr->Gold += g_LimboGold;   // 0x00798ab8
                    limboMoney.gold = g_LimboGold;   // 0x00798ab8
                    charInfoPtr = g_pCharInfo;
                    break;
                case 2:
                    charInfoPtr->Silver += g_LimboSilver;   // 0x00798abc
                    limboMoney.silver = g_LimboSilver;   // 0x00798abc
                    charInfoPtr = g_pCharInfo;
                    break;
                case 3:
                    charInfoPtr->Copper += g_LimboCopper;   // 0x00798ac0
                    limboMoney.copper = g_LimboCopper;   // 0x00798ac0
                    charInfoPtr = g_pCharInfo;
                    break;
                }
                resourceIndex++;
            } while (resourceIndex < 4);

            send_message((int)&g_world, OP_LimboMoney, (char*)&limboMoney, sizeof(limboMoney), 1);   // 0x0054e51a
            g_pEqSoundManager->WavePlay(0x8a, 0); // 0x004d518b
            moneyText[0] = 0;
            BuildMoneyText(g_LimboPlat, g_LimboGold, g_LimboSilver, g_LimboCopper, moneyText);   // 0x004f8ee3; 0x00798ab4; 0x00798ab8; 0x00798abc; 0x00798ac0
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_RECEIVE_AS_SPLIT), (char*)(moneyText), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(messageBuffer, 2, 1); // 0x00537f99
            memset(&g_LimboPlat, 0, 16);   // 0x00798ab4
            charInfoPtr = g_pCharInfo;
        }

        char isNewUi;
        if (charInfoPtr->Inventory[0] == 0
            && ((isNewUi = g_bNewUI) != 0 || g_pEQMain->CursorObject == 0)
            && g_pDisplay->CursorMoneyType== 0
            && g_pDisplay->CursorHasHotButton== 0) {
            limboIndex = 0;
            limboSlot = g_LimboItems;
            while ((int)limboSlot < (int)&g_LimboPlat) {   // 0x00798ab4
                if (*limboSlot != 0 && (*limboSlot)->EquipSlot < 30000) {
                    if (isNewUi == 0) {
                        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
                            g_pHSlider2->Deactivate();
                        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
                            g_pHSlider->Cancelled = 1;
                            g_pHSlider->Deactivate();
                        }
                        g_pEQMain->NeedsRedraw = 1;
                        charInfoPtr = g_pCharInfo;
                    }
                    charInfoPtr->Inventory[0] = g_LimboItems[limboIndex];
                    g_pDisplay->CursorHasItem= 1;
                    moveItemData.from = (int)g_LimboItems[limboIndex]->EquipSlot;
                    moveItemData.to = 0;
                    moveItemData.qty = 0;
                    send_message((int)&g_world, OP_MoveItem, (char*)&moveItemData, sizeof(moveItemData), 1);   // 0x0054e51a
                    EQ_Container* container = (EQ_Container*)(g_pCharInfo->Inventory[0]);
                    if (container->Type == 1) {
                        itemId = container->EquipSlot;
                        int itemKey = (int)itemId - 10000;
                        int itemHandle = 0;
                        while (itemHandle < container->Capacity) {
                            container->items[itemHandle] = 0;
                            itemHandle++;
                        }
                        handleIterator = g_LimboItems;
                        do {
                            item = (int)*handleIterator;
                            if (item != 0 && (itemId2 = ((EQ_Item*)item)->EquipSlot) >= 30000) {
                                if (itemKey == (itemId2 - 30000) % 100) {
                                int bagSlot = (itemId2 - 30000) / 100;
                                if (bagSlot < (int)container->Capacity) {
                                    container->items[bagSlot] = (EQ_Item*)item;
                                    ((EQ_Item*)item)->EquipSlot = (short)(bagSlot + 0x14a);
                                    g_pCharInfo->BagItemId[bagSlot] = container->items[bagSlot]->ID;
                                }
                                *handleIterator = 0;
                                }
                            }
                            handleIterator++;
                        } while ((int)handleIterator < (int)&g_LimboPlat);   // 0x00798ab4
                    }
                    g_LimboItems[limboIndex] = 0;
                    return;
                }
                limboSlot++;
                limboIndex++;
            }
        }
    }
    return;
}
