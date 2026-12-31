#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Equipment.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
// 0x004f15cb AutoGenInventory
// __cdecl, EH-prolog new EQItemList + delete; drop-to-ground / auto-inventory.

#include <string.h>  // memcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQMisc.h"
extern "C" {
    int  __cdecl CanGoInBag(int item, int container, int flag); // 0x004f11a3; CanGoInBag
    void __cdecl send_message(int* world, int op, void* data, int size, int flag); // 0x0054e51a; send_message
}

extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (pass &)
class CEverQuest;


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQPlayer.h"
#include "EQ_PC.h"

#include "EQItemList.h"
#include "Packets.h"   // moveItem

#pragma optimize("y", off)
int __cdecl AutoGenInventory(EQ_PC* pEQ, int* ppItem, short n, int)   // 0x004f15cb
   // 1 unused trailing parameter(s): every caller passes 4 (cdecl, caller cleans up) -
{
    moveItem msg;
    char* item;
    int bagSlot = 0;
    int returnValue = -1;

    EQ_PC* pq3;
    int* bagPtr3;

    if ((item = *(char**)ppItem) == 0) goto LAB_18fc;
    if (pEQ == 0) goto LAB_18fc;

    if (IsStackable((EQ_Item*)(int)item) != 0) {   // 0x004f0bd4
        {
            int slot = 0x16;
            EQ_Item** pslot = &pEQ->Inventory[22];
            int slotCtr = slot + (int)((char*)&slotCtr - (char*)&slotCtr);
            do {
                if (item != 0 && *pslot != 0 && IsStackable((EQ_Item*)(*pslot)) != 0 &&   // 0x004f0bd4
                    SwapCombine((EQ_Item**)((int*)&item), pslot, n, slot) != 0) {
                    returnValue = slotCtr;
                }
                slot++;
                slotCtr++;
                pslot++;
            } while ((short)slot <= 0x1d);
        }

        if (item == 0) goto LAB_1b26;
        if (((EQ_Item*)item)->Type != 1) {
            int sIdx = 0;
            EQ_Item** bagPtr = &pEQ->Inventory[22];
            int slotIndex = 0xfa;
            int retBase = slotIndex + (int)((char*)&retBase - (char*)&retBase);
            do {
                if (item != 0) {
                int container = (int)*bagPtr;
                if (container != 0 && ((EQ_Item*)container)->Type == 1) {
                    bagSlot = 0;
                    if (((EQ_Container*)container)->Capacity > 0) {
                        do {
                            if (item != 0) {
                                sIdx = (short)bagSlot;
                                EQ_Item** pc2 = &((EQ_Container*)container)->items[sIdx];
                                if (*pc2 != 0 &&
                                    CanGoInBag((int)item, container, 0) != 0 &&   // 0x004f11a3
                                    IsStackable((EQ_Item*)(*pc2)) != 0) {   // 0x004f0bd4
                                    int slot4 = slotIndex;   // slotIndex as the accumulator (dag: the += LHS takes EAX)
                                    slot4 += bagSlot;
                                    if (SwapCombine((EQ_Item**)((int*)&item), pc2, n, slot4) != 0) {
                                        returnValue = retBase + sIdx;
                                    }
                                }
                            }
                            bagSlot++;
                        } while ((short)bagSlot < (short)((EQ_Container*)container)->Capacity);
                    }
                }
                }
                slotIndex += 0xa;
                bagPtr++;
                retBase += 0xa;
            } while ((short)slotIndex <= 0x140);
        }
    }

    if (item == 0) goto LAB_1b26;
    {
        EQ_PC* pq = pEQ;
        short idx = 0x16;
        while (idx <= 0x1d) {
            if (pq->Inventory[idx] == 0) {
                pq->Inventory[idx] = (EQ_Item*)item;
                item = 0;
                msg.qty = 0;
                msg.from = n;
                msg.to = idx;
                send_message(&g_world, OP_MoveItem, &msg, sizeof(msg), 1);   // 0x0054e51a
                UpdateLight(pEQ);
                returnValue = idx;
                break;
            }
            idx++;
        }
    }

    if (item == 0) goto LAB_1b26;
    if (((EQ_Item*)item)->Type == 1) goto LAB_188a;
    {
        int slotNum = 0xfa;
        EQ_Item** pBag = &pEQ->Inventory[22];
        int cnt = 8;
        EQ_Item** pc3;
        do {
            if (item != 0) {
            int container = (int)*pBag + (int)((char*)&container - (char*)&container);
            if (container != 0 && ((EQ_Item*)container)->Type == 1) {
                bagSlot = 0;
                if (((EQ_Container*)container)->Capacity > 0) {
                    do {
                        if (item != 0) {
                            pc3 = &((EQ_Container*)container)->items[(short)bagSlot];
                            if (*pc3 == 0 && CanGoInBag((int)item, container, 0) != 0) {   // 0x004f11a3
                                *(int*)pc3 = (int)item;
                                item = 0;
                                msg.from = n;
                                msg.qty = 0;
                                msg.to = slotNum + (short)bagSlot;
                                send_message(&g_world, OP_MoveItem, &msg, sizeof(msg), 1);   // 0x0054e51a
                                returnValue = slotNum + (short)bagSlot;
                            }
                        }
                        bagSlot++;
                    } while ((short)bagSlot < (short)((EQ_Container*)container)->Capacity);
                }
            }
            }
            pBag++;
            slotNum += 0xa;
            cnt--;
        } while (cnt != 0);
    }

LAB_188a:
    if (item == 0) goto LAB_1b26;
    pq3 = pEQ;
    if (pq3->Inventory[0] == 0) {
        pq3->Inventory[0] = (EQ_Item*)item;
        msg.from = n;
        item = 0;
        msg.to = 0;
        msg.qty = 0;
        send_message(&g_world, OP_MoveItem, &msg, sizeof(msg), 1);   // 0x0054e51a
        UpdateLight(pEQ);
        returnValue = 0;
    }

    if (item == 0) goto LAB_1b26;
    if (n >= 0x2710) {
        *ppItem = (int)item;
        return 0;
    }
    if (CanDrop((EQ_Item*)((int)item), (int)(1)) == 0) goto LAB_18fc;

    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THERE_WAS_NO_PLACE_TO_PUT, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    if (pEQ->SpawnInfo == 0) goto LAB_1b26;
    if (item == 0) goto LAB_1b26;
    if (CanDrop((EQ_Item*)((int)item), (int)(0)) == 0) goto LAB_1b26;
    {
        EQItemList* p = new EQItemList;
        returnValue = -1;
        p->x = pEQ->SpawnInfo->Y;
        p->y = pEQ->SpawnInfo->X;
        p->z = pEQ->SpawnInfo->Z;
        p->record_nbr = ((EQ_Item*)item)->ID;
        p->affect.BuffType = 0;
        p->weight = ((EQ_Item*)item)->Weight;
        p->locked = 0;
        p->expires = ((EQ_Item*)item)->Cost;
        if (((EQ_Item*)item)->Type == 0)
            memcpy(&p->affect, &((EQ_Equipment*)item)->EffectBuffType, 0xa);   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
        {
            for (int k = 0; k < 10; k++) {
                p->items_held[k] = -1;
                p->con_affects[k].BuffType = 0;
            }
        }
        sprintf(p->actor_tag, "%s_ACTORDEF", ((EQ_Item*)item)->IDFile);  // 0x005c5f6c; 0x00609364
        if (((EQ_Item*)item)->Type == 1) {
            int cont = (int)item;
            int loopvar;
            loopvar = 0;
            unsigned char* pNum = &((EQ_Container*)item)->Capacity;
            if (*pNum > 0) {
                do {
                    EQ_Item** pc = &((EQ_Container*)cont)->items[(short)loopvar];
                    int c = (int)*pc;
                    if (c == 0 || CanDrop((EQ_Item*)(c), (int)(0)) == 0) {
                        int c2 = (int)*pc;
                        if (c2 != 0) {
                            ::operator delete((void*)c2);  // 0x005c63b3
                            *pc = 0;
                        }
                    } else {
                        p->items_held[(short)loopvar] = (*pc)->ID;
                        p->affect.BuffType = 0;
                        if ((char)(*pc)->Type == 0)
                            memcpy(&p->con_affects[(short)loopvar], &((EQ_Equipment*)*pc)->EffectBuffType, 0xa);  // 0x005c6c50
                        ::operator delete((void*)*pc);  // 0x005c63b3
                        *pc = 0;
                    }
                    loopvar++;
                } while ((short)loopvar < (short)*pNum);
            }
        }
        send_message(&g_world, OP_GroundSpawn, p, sizeof(*p), 1);   // 0x0054e51a
        delete p;
        ::operator delete((void*)item);  // 0x005c63b3
        item = 0;
    }

LAB_1b26:
    *ppItem = (int)item;
    if (pEQ->Inventory[0] == 0)
        g_pDisplay->CursorHasItem = 0;
    else
        g_pDisplay->CursorHasItem = 1;
    return returnValue;

LAB_18fc:
    return -1;
}
