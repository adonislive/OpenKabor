#include "EQ_Equipment.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
// CharInfo cosmetic pass: the character reads are fields -- g_pCharInfo->X. Where the field form changes this
// function's bytes (measured line by line: the two VehicleName[0] = 0 stores, Inventory[13], Inventory[0], the [x * 10 + 2] record stores,
// the bag-slot loop's two BagItemState[k] stores (re-measured with BagItemState as _GAMEBUFFINFO records),
// the re-based bag / bank index lines, the pack-slot loop) the int arithmetic stays and its offset is the named constant EQ_OFFSET(cls, field).
class EQPlayer;
#include <string.h>  // memcpy, strcpy, strlen, strncpy (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" struct { char VehicleFound; char OnVehicle; } g_0x007ce44c;   // 0x007CE44C: g_VehicleFound, g_OnVehicle (EQMisc.h); g_OnVehicle as a member of its own global on purpose: spelled as the alias, this function's code changes (measured)
// 0x0052b089 CEverQuest::SavePCForce

#include "EQPlayer.h"
extern "C" struct { char ControlledPositionChanged; char SelfPositionChanged; char ZoneServer; char LeaveWorld; } g_0x00799774;   // 0x00799774: the four EQMisc.h bytes g_ControlledPositionChanged .. g_LeaveWorld; g_LeaveWorld as a member of its own global on purpose: spelled as the alias, this function's code changes (measured)
extern "C" struct { char PrimaryAttackReady; char SecondaryAttackReady; char AltTimerReady; unsigned char AutoSaveTicks; } g_0x007cd844;   // 0x007CD844: the four EQMisc.h bytes g_PrimaryAttackReady .. g_AutoSaveTicks; g_AutoSaveTicks as a member on purpose: the alias (a cast store) swaps two instructions' registers in this function (measured); a member store keeps them
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" EQPlayer* GetPlayerFromPartialName(char*);             // 0x0050820e
void __cdecl vehicle_premove(EQPlayer* vehicle);   // definer's C++ declaration; 0x0054d664
void __cdecl vehicle_postmove(EQPlayer* mount);   // definer's C++ declaration; 0x0054d7a9
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int __cdecl ClearOutRentables(EQ_PC* charInfo, int deleteItems);   // definer's C++ declaration; 0x004ef891
#include "EQMisc.h"
extern "C" void send_message(void*, int, void*, int, int); // 0x0054e51a; send_message

struct CI_E { char pad0[0xdd0]; int packItem[8]; };   // +0xDD0 = EQ_PC Inventory[22..29], the pack slots: the EQ_PC field form changes this loop's bytes (measured); declared before EQ_PC.h, so the pad stays a number




#include "CEverQuest.h"
void CEverQuest::SavePCForce(int skipNetworkSave)   // 0x0052b089
{
    char shipNameBuffer[256];
    char valueBuffer[1024];
    short ticketId;
    short itemId;
    unsigned int result;
    void* vehicleEntity;
    int offset, slotIndex, innerIndex, innerOffset, byteIdx;
    int dataOffset, containerOffset, armorType;
    int entPtr, p2f, itm4;
    EQ_Container* ep4;

    saveOptions();
    saveCustom();
    if (g_0x007ce44c.OnVehicle == 0) {   // 0x007ce44d, g_OnVehicle
        if (g_pSelf->Type == 0) {
            g_pCharInfo->ZoneEnterY = g_pSelf->Y;
            g_pCharInfo->ZoneEnterX = g_pSelf->X;
            g_pCharInfo->ZoneEnterZ = g_pSelf->Z;
            g_pCharInfo->ZoneEnterHeading = g_pSelf->Heading;
        }
        result = strlen(g_pCharInfo->VehicleName);  // 0x005c69d0
        if (result > 0) {
            ticketId = IHaveTicket(StripShipName(g_pCharInfo->VehicleName, shipNameBuffer));   // IHaveTicket 0x00535ec3; StripShipName 0x00537acf
            if (ticketId >= 0) {
                vehicleEntity = GetPlayerFromPartialName(StripShipName(g_pCharInfo->VehicleName, shipNameBuffer));   // 0x0050820e; StripShipName 0x00537acf
                if (vehicleEntity != 0) {
                    vehicle_premove((EQPlayer*)(vehicleEntity));   // 0x0054d664
                    g_pCharInfo->ZoneEnterY = g_pSelf->Y;
                    g_pCharInfo->ZoneEnterX = g_pSelf->X;
                    g_pCharInfo->ZoneEnterZ = g_pSelf->Z;
                    g_pCharInfo->ZoneEnterHeading = g_pSelf->Heading;
                    vehicle_postmove((EQPlayer*)(vehicleEntity));   // 0x0054d7a9
                    goto L_1fe;
                }
                EQTRACE("Unable to find EQPlayer for vehicle called %s (in SavePC())\n",g_pCharInfo->VehicleName);   // 0x00402314; 0x006124f4
                *(char*)((char*)g_pCharInfo + EQ_OFFSET(EQ_Character, VehicleName)) = 0;
            } else {
                EQTRACE("No ticket found for the %s\n",g_pCharInfo->VehicleName);   // 0x00402314; 0x006124d8
                *(char*)((char*)g_pCharInfo + EQ_OFFSET(EQ_Character, VehicleName)) = 0;
            }
        }
    }
L_1fe:
    if (g_pCharInfo != 0 && g_0x00799774.LeaveWorld != 0) {   // 0x00799777, g_LeaveWorld
        ClearOutRentables(g_pCharInfo, 1);   // 0x004ef891
    }
    g_pCharInfo->Inventory13IDFileNumber = 0;
    g_pCharInfo->Inventory14IDFileNumber = 0;

    p2f = *(int*)((char*)g_pCharInfo + (EQ_OFFSET(EQ_Character, Inventory) + 13 * 4));
    if (p2f != 0) {
        strcpy(valueBuffer, ((EQ_Item*)p2f)->IDFile);  // 0x005c63c0
        strcpy(valueBuffer, valueBuffer + 2);  // 0x005c63c0
        if (is_number((char*)(valueBuffer)) != 0) {
            g_pCharInfo->Inventory13IDFileNumber = atoi(valueBuffer);  // 0x005c67f6
        }
    }
    p2f = (int)g_pCharInfo->Inventory[14];
    if (p2f != 0) {
        strncpy(valueBuffer, ((EQ_Item*)p2f)->IDFile, 0xf);  // 0x005c6f90
        strcpy(valueBuffer, valueBuffer + 2);  // 0x005c63c0
        if (is_number((char*)(valueBuffer)) != 0) {
            g_pCharInfo->Inventory14IDFileNumber = atoi(valueBuffer);  // 0x005c67f6
        }
    }

    offset = 0;
    do {
        g_pCharInfo->InventoryItemId[offset] = -1;
        g_pCharInfo->InventoryItemState[offset].BuffType = 0;
        *(char*)((int)g_pCharInfo + (EQ_OFFSET(EQ_Character, InventoryItemState) + 2) + offset * 0xa) = 0;
        offset += 1;
    } while (offset <= 0x1d);

    offset = 0;
    do {
        entPtr = (int)g_pCharInfo->Inventory[offset];
        if (entPtr != 0) {
            itemId = ((EQ_Item*)entPtr)->ID;
            if (itemId >= 0x3e8) {
                g_pCharInfo->InventoryItemId[offset] = itemId;
                entPtr = (int)g_pCharInfo->Inventory[offset];
                if (((EQ_Item*)entPtr)->Type == 0) {
                    memcpy(&g_pCharInfo->InventoryItemState[offset], &((EQ_Equipment*)entPtr)->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
                }
            }
        }
        offset += 1;
    } while (offset <= 0x1d);

    {
        int j = 0;
        do {
            int c = 10;
            do {
                int k = j * 10 + (10 - c);
                EQ_PC* pb = g_pCharInfo;
                pb->BagItemId[k] = (short)0xffff;
                pb = g_pCharInfo;
                *(char*)((char*)pb + (k * 10 + EQ_OFFSET(EQ_Character, BagItemState))) = 0;         // BagItemState[k].BuffType
                pb = g_pCharInfo;
                *(char*)((char*)pb + (k * 10 + (EQ_OFFSET(EQ_Character, BagItemState) + 2))) = 0;   // BagItemState[k].Modifier
                c--;
            } while (c != 0);
            j++;
        } while (j < 9);
    }

    entPtr = *(int*)((char*)g_pCharInfo + EQ_OFFSET(EQ_Character, Inventory));
    if (entPtr != 0 && ((EQ_Item*)entPtr)->Type == 1) {
        containerOffset = 0;
        if (0 < (int)((EQ_Container*)entPtr)->Capacity) {
            do {
                if ((int)((EQ_Container*)entPtr)->items[containerOffset] != 0) {
                    itemId = ((EQ_Container*)entPtr)->items[containerOffset]->ID;
                    if (itemId >= 0x3e8) {
                        EQ_PC* pb = g_pCharInfo;
                        *(short*)((char*)pb + (containerOffset * 2 + 0x39a)) = itemId;
                        if ((char)((EQ_Container*)entPtr)->items[containerOffset]->Type == 0) {
                            pb = g_pCharInfo;
                            memcpy((char*)pb + (containerOffset * 10 + 0x6ce), &((EQ_Equipment*)((EQ_Container*)entPtr)->items[containerOffset])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
                        }
                    }
                }
                containerOffset += 1;
            } while (containerOffset < (int)((EQ_Container*)entPtr)->Capacity);
        }
    }

    {
    int slot4;
    slot4 = 0xdc + (int)((char*)&slot4 - (char*)&slot4);
    dataOffset = 0;
    do {
        ep4 = (EQ_Container*)((CI_E*)g_pCharInfo)->packItem[dataOffset];
        if (ep4 != 0 && ep4->Type == 1) {
            innerIndex = 0;
            if (0 < (int)ep4->Capacity) {
                do {
                    if (ep4->items[innerIndex] != 0) {
                        itemId = ep4->items[innerIndex]->ID;
                        if (itemId >= 0x3e8) {
                            *(short*)((char*)g_pCharInfo + (slot4 + innerIndex) * 2 + (EQ_OFFSET(EQ_Character, BagItemId) - 0xdc * 2)) = itemId;
                            if (ep4->items[innerIndex]->Type == 0) {
                                memcpy((char*)g_pCharInfo + (slot4 + innerIndex) * 10 - (0xdc * 10 - EQ_OFFSET(EQ_Character, BagItemState)), &((EQ_Equipment*)ep4->items[innerIndex])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
                            }
                        }
                    }
                    innerIndex += 1;
                } while (innerIndex < (int)ep4->Capacity);
            }
        }
        dataOffset += 1;
        slot4 += 10;
    } while (dataOffset <= 7);
    }

    {
        int j = 0;
        do {
            int c3 = 10;
            g_pCharInfo->BankItemId[j] = -1;
            g_pCharInfo->BankItemState[j].BuffType = 0;
            *(char*)((char*)g_pCharInfo + (j * 10 + (EQ_OFFSET(EQ_PC, BankItemState) + 2))) = 0;
            do {
                int k = j * 10 + (10 - c3);
                g_pCharInfo->BankBagItemId[k] = -1;
                g_pCharInfo->BankBagItemState[k].BuffType = 0;
                *(char*)((char*)g_pCharInfo + (k * 10 + (EQ_OFFSET(EQ_PC, BankBagItemState) + 2))) = 0;
                c3--;
            } while (c3 != 0);
            j++;
        } while (j < 8);
    }

    offset = 0;
    do {
        entPtr = (int)g_pCharInfo->InventoryBankItem[offset];
        if (entPtr != 0) {
            itemId = ((EQ_Item*)entPtr)->ID;
            if (itemId >= 0x3e8) {
                g_pCharInfo->BankItemId[offset] = itemId;
                entPtr = (int)g_pCharInfo->InventoryBankItem[offset];
                if (((EQ_Item*)entPtr)->Type == 0) {
                    memcpy(&g_pCharInfo->BankItemState[offset], &((EQ_Equipment*)entPtr)->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
                }
            }
        }
        offset += 1;
    } while (offset < 8);

    {
        int i6 = 0;
        do {
            entPtr = (int)g_pCharInfo->InventoryBankItem[i6];
            if (entPtr != 0 && ((EQ_Item*)entPtr)->Type == 1) {
                slotIndex = 0;
                if (0 < (int)((EQ_Container*)entPtr)->Capacity) {
                    do {
                        if ((int)((EQ_Container*)entPtr)->items[slotIndex] != 0) {
                            itemId = ((EQ_Container*)entPtr)->items[slotIndex]->ID;
                            if (itemId >= 0x3e8) {
                                *(short*)((char*)g_pCharInfo + (i6 * 10 + EQ_OFFSET(EQ_PC, BankBagItemState) / 10 + slotIndex) * 2 + (EQ_OFFSET(EQ_PC, BankBagItemId) - EQ_OFFSET(EQ_PC, BankBagItemState) / 10 * 2)) = itemId;
                                if ((char)((EQ_Container*)entPtr)->items[slotIndex]->Type == 0) {
                                    memcpy((char*)g_pCharInfo + (i6 * 10 + EQ_OFFSET(EQ_PC, BankBagItemState) / 10 + slotIndex) * 10, &((EQ_Equipment*)((EQ_Container*)entPtr)->items[slotIndex])->EffectBuffType, 10);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
                                }
                            }
                        }
                        slotIndex += 1;
                    } while (slotIndex < (int)((EQ_Container*)entPtr)->Capacity);
                }
            }
            i6 += 1;
        } while (i6 < 8);
    }

    if (g_pSelf != 0) {
        int equipSlot = 0;
        do {
            int colorOffset = equipSlot * 4 + EQ_OFFSET(EQ_Character, EquipmentMaterialColor);
            int t = g_pSelf->GetArmorType(equipSlot); // 0x00520020
            g_pCharInfo->SetArmorType(equipSlot, t); // 0x004d0c5d
            int av = *(int*)((char*)g_pSelf + colorOffset + 0x10);   // EquipmentMaterialColor[equipSlot] (+0xC8); the field forms change this loop's bytes
            *(int*)((char*)g_pCharInfo + colorOffset) = av;   // EquipmentMaterialColor[equipSlot] through the same offset on purpose (measured): the indexed store changes the loop's code
            equipSlot++;
        } while (equipSlot < 9);
    }

    if (skipNetworkSave != 0) {
        ((EQ_PC*)(char*)g_pCharInfo)->RefitNewbieEQ(); // 0x004d020f
    } else {
        send_message(&g_world, OP_SaveOnZoneReq, (char*)g_pCharInfo, 0x2104, 1);   // 0x0054e51a
    }
    g_0x007cd844.AutoSaveTicks = 0;   // 0x007cd847, g_AutoSaveTicks
    in_game = 0;
}
