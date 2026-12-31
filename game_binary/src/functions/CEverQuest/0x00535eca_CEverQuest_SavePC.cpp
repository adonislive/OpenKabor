#include "EQ_Equipment.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
// CharInfo pass: the character's fields are read by name. Three places keep the int arithmetic, their offsets spelled
// EQ_OFFSET(cls, field), because the named form changes this function's bytes (each measured): the bank-bag walk over InventoryBankItem
// by byte offset (off), the bank-bag slot index's start (slot), and the EquipmentMaterialColor copy loop (value).
extern "C" unsigned char g_0x007ce44c[];   // container of the data around 0x007ce44c
extern "C" unsigned char g_0x007cd844[];   // container of the data around 0x007cd844
#include <string.h>  // strncpy, strlen, strcpy (the real C runtime header)
typedef void (__cdecl* memcpy_int3_t)(int, int, int);   // the library memcpy (0x005c6c50) called with the int arguments this file passes
#include <stdlib.h>  // atoi (the real C runtime header)
extern int g_0x00798690; // g_movementSpeedModifier
extern int g_0x00799730; // weather_received
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
extern int g_0x007f9480; // g_bCallingRenderWorldSpecial
// 0x00535eca CEverQuest::SavePC

#include "EQMisc.h"
extern "C" {
    extern char g_0x00798560;   // passed_solo (EQMisc.h)
    extern unsigned char g_0x008092d8;   // is_new_ui (defined in CEverQuest_data.cpp)
    extern int g_0x007d0258;   // g_characterStatusEffect (defined in CEverQuest_data.cpp)
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (defined in CEverQuest_data.cpp)

    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE  __cdecl (variadic) -- own pick-any copy
    class EQPlayer* GetPlayerFromPartialName(char*);   // 0x0050820e; __cdecl
    void send_message(int, int, int, int, int); // 0x0054e51a; send_message __cdecl
}
void __cdecl vehicle_premove(EQPlayer* vehicle);   // vehicle_premove -- the definer's C++ declaration (was void (int) in the extern "C" block above) // 0x0054d664
void __cdecl vehicle_postmove(EQPlayer* mount);   // vehicle_postmove -- the definer's C++ declaration (was void (int) in the extern "C" block above) // 0x0054d7a9
unsigned int __cdecl crc32mem(char* buffer, long length);   // crc32mem -- the definer's C++ declaration (was int (int, int) in the extern "C" block above) // 0x0054ce78

#include "EQPlayer.h"
// Packets.h's pcSave (message 0x402E) with the character as bytes: a pcSave local does not compile, because its pc is an EQ_PC,
// which has no default constructor (C2512, measured)
struct SavePacket {
    unsigned int crc;
    char pc[0x2104];
    unsigned char saveReason;
};

#include "CEverQuest.h"

#include "CDisplay.h"
#include "CChatManager.h"
#include "Packets.h"   // eq_exception, message 0x4148 out
void CEverQuest::SavePC(int showSaveMessage, int savePlayerPosition, unsigned char saveReason)   // 0x00535eca
{
    int zero = 0;
    SavePacket pkt;   // message 0x402E: the character image, its crc and why it was saved
    char shipNameBuffer[256];
    eq_exception errorPacket;   // message 0x4148, sent with oldNum / newNum -1 and savePlayerPosition before the save
    char messageBuffer[128];
    int off;

    off = EQ_OFFSET(EQ_PC, InventoryBankItem);
    if (g_pCharInfo == (EQ_PC*)zero) { EQTRACE((int)"LocalPC is NULL in SavePC()\n"); return; }   // 0x00402314; 0x006128dc
    if (g_pSelf == (EQPlayer*)zero) return;
    if (g_pSelf->Type != 0) return;
    if (g_pDisplay == (CDisplay*)zero) return;
    if (g_pDisplay->is_3dON() == 0) return; // 0x004a3ca8
    if (g_0x007f9480 == 1) return;
    if (passed_solo != 0) return;
    if (passed_tutorial != zero) return;
    if ((char)g_pCharInfo->StunnedState >= 4) return;
    if (g_pCharInfo->CurHPWithoutItems < 1) return;
    if (g_pEverQuest->GameState != 5) return;
    if (in_game == zero) return;
    if (g_0x00799730 == zero) return;
    if (g_bNewUI != 0) {
        if ((int)g_pChatManager == zero) return;   // 0x0063d5d0
        if (g_pChatManager->GetActiveChatWindow() == 0) return; // 0x0063d5d0; 0x0041114a
    }
    if (g_WaitingForNPC != zero || g_WaitingForServerAck != zero) {
        g_AutoSaveTicks = (char)0xb5;   // 0x007cd847
        return;
    }
    this->saveOptions(); // 0x0053698a
    this->saveCustom(); // 0x00548348
    if (g_OnVehicle == 0) {   // 0x007ce44d
        if (savePlayerPosition != zero && g_pSelf->Type == 0) {
            g_pCharInfo->ZoneEnterY = g_pSelf->Y;
            g_pCharInfo->ZoneEnterX = g_pSelf->X;
            g_pCharInfo->ZoneEnterZ = g_pSelf->Z;
            g_pCharInfo->ZoneEnterHeading = g_pSelf->Heading;
        }
        if (0u < (unsigned)((int)strlen(g_pCharInfo->VehicleName))) {  // 0x005c69d0
            if (this->IHaveTicket(this->StripShipName(g_pCharInfo->VehicleName, (char*)((int)shipNameBuffer))) >= 0) { // 0x00535ec3 ; 0x00537acf
                EQPlayer* vehicle = GetPlayerFromPartialName(this->StripShipName(g_pCharInfo->VehicleName, (char*)((int)shipNameBuffer))); // 0x0050820e; 0x00537acf
                if (vehicle != (EQPlayer*)zero) {
                    ((void (__cdecl*)(int))vehicle_premove)((int)vehicle);   // 0x0054d664 (called in this file's own int form)
                    g_pCharInfo->ZoneEnterY = g_pSelf->Y;
                    g_pCharInfo->ZoneEnterX = g_pSelf->X;
                    g_pCharInfo->ZoneEnterZ = g_pSelf->Z;
                    g_pCharInfo->ZoneEnterHeading = g_pSelf->Heading;
                    ((void (__cdecl*)(int))vehicle_postmove)((int)vehicle);   // 0x0054d7a9 (called in this file's own int form)
                    goto LAB_148;
                }
                EQTRACE((int)"Unable to find EQPlayer for vehicle called %s (in SavePC())\n",(int)g_pCharInfo->VehicleName);   // 0x00402314; 0x006124f4
            } else {
                EQTRACE((int)"No ticket found for the %s\n",(int)g_pCharInfo->VehicleName);   // 0x00402314; 0x006124d8
            }
            g_pCharInfo->VehicleName[0] = 0;
        }
    }
LAB_148:
    g_pCharInfo->Inventory13IDFileNumber = zero;
    g_pCharInfo->Inventory14IDFileNumber = zero;
    {
        EQ_Item* p = g_pCharInfo->Inventory[13];
        if ((int)p != zero) {
            ((int)strcpy((char*)((int)messageBuffer), p->IDFile));  // 0x005c63c0
            ((int)strcpy((char*)((int)messageBuffer), (const char*)((int)(messageBuffer + 2))));  // 0x005c63c0
            if (is_number((char*)((int)messageBuffer)) != 0) {
                g_pCharInfo->Inventory13IDFileNumber = atoi((const char *)((int)messageBuffer));  // 0x005c67f6
            }
        }
    }
    {
        EQ_Item* p = g_pCharInfo->Inventory[14];
        if ((int)p != zero) {
            ((int)strncpy((char*)((int)messageBuffer), p->IDFile, (unsigned int)(0xf)));  // 0x005c6f90
            ((int)strcpy((char*)((int)messageBuffer), (const char*)((int)(messageBuffer + 2))));  // 0x005c63c0
            if (is_number((char*)((int)messageBuffer)) != 0) {
                g_pCharInfo->Inventory14IDFileNumber = atoi((const char *)((int)messageBuffer));  // 0x005c67f6
            }
        }
    }
    {
        int k = 0;
        do {
            g_pCharInfo->InventoryItemId[k] = (short)0xffff;
            g_pCharInfo->InventoryItemState[k].BuffType = 0;
            g_pCharInfo->InventoryItemState[k].Modifier = 0;
            k++;
        } while (k <= 0x1d);
    }
    {
        int k = 0;
        do {
            int item = (int)g_pCharInfo->Inventory[k];
            if (item != 0) {
                short id = ((EQ_Item*)item)->ID;
                if (id >= 0x3e8) {
                    g_pCharInfo->InventoryItemId[k] = id;
                    if ((char)g_pCharInfo->Inventory[k]->Type == 0) {
                        ((memcpy_int3_t)memcpy)((int)&g_pCharInfo->InventoryItemState[k],  // 0x005c6c50
                                     (int)&((EQ_Equipment*)g_pCharInfo->Inventory[k])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)
                    }
                }
            }
            k++;
        } while (k <= 0x1d);
    }
    {
        int j = 0;
        do {
            int remaining = 10;
            do {
                int k = j * 10 + (10 - remaining);
                EQ_PC* pb = g_pCharInfo;
                pb->BagItemId[k] = (short)0xffff;
                pb = g_pCharInfo;
                pb->BagItemState[k].BuffType = 0;
                pb = g_pCharInfo;
                pb->BagItemState[k].Modifier = 0;
                remaining--;
            } while (remaining != 0);
            j++;
        } while (j < 9);
    }
    {
        EQ_Container* container = (EQ_Container*)(g_pCharInfo->Inventory[0]);
        if (container != 0 && container->Type == 1) {
            int dCnt = 0;
            if (0u < container->Capacity) {
                do {
                    int item = (int)container->items[dCnt];
                    if (item != 0) {
                        short id = ((EQ_Item*)item)->ID;
                        if (id >= 0x3e8) {
                            EQ_PC* pb = g_pCharInfo;
                            pb->BagItemId[80 + dCnt] = id;   // bag 8 = the cursor bag
                            if ((char)container->items[dCnt]->Type == 0) {
                                pb = g_pCharInfo;
                                ((memcpy_int3_t)memcpy)((int)&pb->BagItemState[80 + dCnt],  // 0x005c6c50
                                             (int)&((EQ_Equipment*)container->items[dCnt])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)
                            }
                        }
                    }
                    dCnt++;
                } while (dCnt < (int)container->Capacity);
            }
        }
    }
    {
        int bag = 0;
        do {
            int value = (int)g_pCharInfo->Inventory[22 + bag];
            int slotIndex;
            if (value != 0 && ((EQ_Item*)value)->Type == 1) {
              value = (int)g_pCharInfo->Inventory[22 + bag];
              if (value != 0 && (slotIndex = 0, 0u < ((EQ_Container*)value)->Capacity)) {
                EQ_Item** itemSlot = &((EQ_Container*)value)->items[0];
                do {
                    if (*itemSlot != 0) {
                        unsigned short id = (unsigned short)(*itemSlot)->ID;
                        if ((short)id >= 0x3e8) {
                            g_pCharInfo->BagItemId[(bag * 10 + slotIndex)] = id;
                            if ((char)(*itemSlot)->Type == 0) {
                                ((memcpy_int3_t)memcpy)((int)&g_pCharInfo->BagItemState[bag * 10 + slotIndex],  // 0x005c6c50
                                             (int)&((EQ_Equipment*)*itemSlot)->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)
                            }
                        }
                    }
                    slotIndex++;
                    itemSlot++;
                } while (slotIndex < (int)((EQ_Container*)value)->Capacity);
              }
            }
            bag++;
        } while (bag <= 7);
    }
    {
        int slotIndex = 0;
        int j = 0;
        do {
            int c3 = 10;
            g_pCharInfo->BankItemId[j] = (short)0xffff;
            g_pCharInfo->BankItemState[j].BuffType = 0;
            g_pCharInfo->BankItemState[j].Modifier = 0;
            do {
                int k = j * 10 + (10 - c3);
                g_pCharInfo->BankBagItemId[k] = (short)0xffff;
                g_pCharInfo->BankBagItemState[k].BuffType = 0;
                g_pCharInfo->BankBagItemState[k].Modifier = 0;
                c3--;
            } while (c3 != 0);
            j++;
        } while (j < 8);
    }
    {
        int b = 0;
        do {
            int item = (int)g_pCharInfo->InventoryBankItem[b];
            if (item != 0) {
                short id = ((EQ_Item*)item)->ID;
                if (id >= 0x3e8) {
                    g_pCharInfo->BankItemId[b] = id;
                    if (g_pCharInfo->InventoryBankItem[b]->Type == 0) {
                        ((memcpy_int3_t)memcpy)((int)&g_pCharInfo->BankItemState[b],  // 0x005c6c50
                                     (int)&((EQ_Equipment*)g_pCharInfo->InventoryBankItem[b])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)
                    }
                }
            }
            b++;
        } while (b < 8);
    }
    {
        int slot;
        slot = EQ_OFFSET(EQ_PC, BankBagItemState) / 10 + (int)((char*)&slot - (char*)&slot);   // starts at BankBagItemState's offset / 10 (0x18c) on purpose (measured): starting it at 0 changes the code; BankBagItemId / BankBagItemState are indexed by slot minus that start plus the item
        off = EQ_OFFSET(EQ_PC, InventoryBankItem);   // InventoryBankItem walked by byte offset on purpose (measured): a bag index (InventoryBankItem[bag]) changes the code
        while (off < EQ_OFFSET(EQ_PC, InventoryBankItem) + 8 * 4) {
            int slotIndex;
            if (*(int*)((char*)g_pCharInfo + off) != 0
                && ((EQ_Item*)*(int*)((char*)g_pCharInfo + off))->Type == 1) {
              int value = *(int*)((char*)g_pCharInfo + off);   // InventoryBankItem[] by byte offset on purpose (measured, see off above; the two reads above it too)
              if (value != 0 && (slotIndex = 0, 0u < ((EQ_Container*)value)->Capacity)) {
                do {
                    if ((int)((EQ_Container*)value)->items[slotIndex] != 0) {
                        short id = ((EQ_Container*)value)->items[slotIndex]->ID;
                        if (id >= 0x3e8) {
                            g_pCharInfo->BankBagItemId[slot - EQ_OFFSET(EQ_PC, BankBagItemState) / 10 + slotIndex] = id;
                            if ((char)((EQ_Container*)value)->items[slotIndex]->Type == 0) {
                                ((memcpy_int3_t)memcpy)((int)&g_pCharInfo->BankBagItemState[slot - EQ_OFFSET(EQ_PC, BankBagItemState) / 10 + slotIndex],  // 0x005c6c50
                                             (int)&((EQ_Equipment*)((EQ_Container*)value)->items[slotIndex])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)
                            }
                        }
                    }
                    slotIndex++;
                } while (slotIndex < (int)((EQ_Container*)value)->Capacity);
              }
            }
            off += 4;
            slot += 10;
        }
    }
    if (g_pSelf != 0) {
        int slotIndex = 0;
        int value = EQ_OFFSET(EQ_Character, EquipmentMaterialColor);
        do {
            int t = g_pSelf->GetArmorType(slotIndex); // 0x00520020
            g_pCharInfo->SetArmorType(slotIndex, t); // 0x004d0c5d
            slotIndex++;
            int av = *(int*)((char*)g_pSelf->EquipmentMaterialColor - EQ_OFFSET(EQ_Character, EquipmentMaterialColor) + value);   // EquipmentMaterialColor[(value - 0xb8) / 4]; left on purpose (measured): written as that index the loop's code differs (as in SavePCForce)
            *(int*)((char*)g_pCharInfo + value) = av;   // EquipmentMaterialColor[(value - 0xb8) / 4] on purpose (measured): the indexed store changes the code
            value += 4;
        } while (value < EQ_OFFSET(EQ_Character, EquipmentMaterialColor) + 9 * 4);
    }
    if (savePlayerPosition == 0) {
        g_pCharInfo->RefitNewbieEQ(); // 0x004d020f
    }
    savePlayerPosition = 0;
    {
        int value = 0x1e;
        short* idPtr = g_pCharInfo->InventoryItemId;
        do {
            if (*idPtr >= 0 && *idPtr < 1000) savePlayerPosition = 1;
            idPtr++;
            value--;
        } while (value != 0);
        idPtr = g_pCharInfo->BagItemId;
        value = 9;
        do {
            int slotIndex = 10;
            do {
                if (*idPtr >= 0 && *idPtr < 1000) savePlayerPosition = 2;
                idPtr++;
                slotIndex--;
            } while (slotIndex != 0);
            value--;
        } while (value != 0);
        short* shortPtr = g_pCharInfo->BankBagItemId;
        idPtr = g_pCharInfo->BankItemId;
        int cnt3 = 8;
        do {
            if (*idPtr >= 0 && *idPtr < 1000) savePlayerPosition = 3;
            short* q = shortPtr;
            int cnt4 = 10;
            do {
                if (*q >= 0 && *q < 1000) savePlayerPosition = 4;
                q++;
                cnt4--;
            } while (cnt4 != 0);
            shortPtr = q;
            idPtr++;
            cnt3--;
        } while (cnt3 != 0);
    }
    g_pCharInfo->Unknown0D24 = 0;
    if ((char)g_pSelf->IsGameMaster != 0 || g_pCharInfo->IsGameMaster != 0) {
        g_pCharInfo->Unknown0D24 = 1;
    }
    if (savePlayerPosition != 0) {
        errorPacket.oldNum = 0xffffffff;
        errorPacket.newNum = 0xffffffff;
        errorPacket.msg = savePlayerPosition;
        send_message((int)&g_world, OP_ClientError, (int)&errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
    }
    ((memcpy_int3_t)memcpy)((int)&pkt.pc, (int)g_pCharInfo, sizeof(pkt.pc));  // 0x005c6c50
    pkt.crc = ((int (__cdecl*)(int, int))crc32mem)((int)&pkt.pc, sizeof(pkt.pc));   // 0x0054ce78 (called in this file's own int form)
    pkt.saveReason = saveReason;
    g_0x00798690 = 1;
    send_message((int)&g_world, OP_Save, (int)&pkt, sizeof(pkt), 1);   // 0x0054e51a
    g_AutoSaveTicks = 0;   // 0x007cd847
    if (showSaveMessage != 0 && g_pCharInfo->Deity != DEITY_MNPC) {
        build_token_string_PARAM((char*)((int)messageBuffer), (int)(STR_PC_SAVED), g_pCharInfo->Name, 0, 0, 0, 0, 0, 0, 0, 0);
        this->dsp_chat((char*)((int)messageBuffer)); // 0x005380fd
    }
    return;
}
