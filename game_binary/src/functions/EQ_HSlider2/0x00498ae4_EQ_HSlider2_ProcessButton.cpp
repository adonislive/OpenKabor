#include "EQ_DragItem.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // memcpy (the real C runtime header)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
#include "EQ_HSlider2.h"
#include "Packets.h"   // moveItem 0x412C, retHouseItem 0x4112 (out)
// 0x00498ae4 EQ_HSlider2_ProcessButton
// Mac (__ZN11EQ_HSlider213ProcessButtonEss) and PPC (ProcessButton__11EQ_HSlider2Fss) name it as our code does; the file and
// label had the name of Activate 0x004986ac.
// `SUB reg, EDI` where EDI is the zero-cache (i.e. subtract ZERO) is
// meaningless in if/else IR -- it is c2's switch-base normalization (subtract the
// lowest case value). Seeing `MOVSX ecx,val; SUB ecx,<zero>; JZ c0; DEC ecx; JZ c1;
// DEC ecx; JZ c2; DEC ecx; JNZ default` means the ORIGINAL SOURCE IS A REAL `switch`,
// not an if/else chain. Converting the if/else chain here to switch: 44%->61% aligned
// and +7B -> -8B in ONE compile. An if/else chain never emits the subtract-zero.
// when two case bodies differ only in a pushed constant, c2 cross-jumps
// them into a shared tail (`mov ecx,esi; call; jmp`). The case body emitted LAST owns
// the tail (falls through into it); the other jumps to it. SOURCE ORDER of the case
// labels picks the owner -- the dec-chain dispatch order is fixed by the case VALUES,
// so reordering labels is free. `case 2` before `case 3` gave mine the tail on case 3
// (case 2 jumping BACKWARD); writing `case 3:` before `case 2:` moved the tail onto

#include "EQ_Main.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x007f950c;  // GuildChest_ptr

#include "EQMisc.h"
extern "C" void send_message(int, int, void*, int, int);         // 0x0054e51a; send_message/OpCode

#include "EQ_Equipment.h"



void EQ_HSlider2::ProcessButton(short mouseButton, short buttonId)   // 0x00498ae4
{
    moveItem msg;       // message 0x412C: the quantity taken onto the cursor
    retHouseItem m;     // message 0x4112 (a house-bank move): this slot's item record, or recnum -1
    EQ_Item* item = *ItemPtr;
    if (Active != 0) {

    if ((g_pEQMain == 0 || g_WaitingForServerAck == 0)
        && g_pCharInfo->Inventory[0] == 0
        && g_pDisplay->CursorMoneyType== 0
        && g_pDisplay->CursorHasHotButton== 0)
    {
        if (mouseButton == 0 && MouseDown != 0) {
            short v = buttonId;
            if (v >= 1 && v <= 3) PressedButton = v;
            if (v == 4) Dragging = 1;
            return;
        }

        switch (buttonId) {
        case 0:
            TrackHeld ^= 1;
            if (TrackHeld != 0
                && g_pDragItem->CursorRect[3] >= ThumbRect[1])
                TrackHeld = 0;
            return;
        case 1:
            break;
        case 3:
            AdjustSliderPosition(1); // 0x00498e56
            return;
        case 2:
            AdjustSliderPosition(-1); // 0x00498e56
            return;
        default:
            return;
        }

        g_pEQMain->NeedsRedraw = 1;
        TrackHeld = 0;
        if (g_pEQMain->MerchantOpen != 0
            && g_pEQMain->SelectedItemIndex < 0x1e)
        {
            g_pEQMain->BuyItem((int)TakeQuantity); // 0x0047df45
        } else {
            if (TakeQuantity > 0) {
                EQ_Item* pNew = (EQ_Item*)new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
                memcpy(pNew, item, 0x168);  // 0x005c6c50
                g_pCharInfo->Inventory[0] = pNew;
                char ev = (char)(((EQ_Equipment*)item)->MaxCharges
                                 * (signed char)TakeQuantity);
                ((EQ_Equipment*)pNew)->StackCount = ev;
                if ((unsigned char)ev > StackCount)
                    ((EQ_Equipment*)pNew)->StackCount = StackCount;
                g_pDisplay->CursorHasItem= 1;
            }

            if (LeaveQuantity > 0) {
                if (TakeQuantity != 0) {
                    ((EQ_Equipment*)item)->StackCount =
                        (char)(StackCount
                               - (char)((EQ_Equipment*)g_pCharInfo->Inventory[0])->StackCount);
                } else {
                    ((EQ_Equipment*)item)->StackCount = StackCount;
                }
            } else {
                ::operator delete(item);  // 0x005c63b3
                item = 0;
            }

            if (TakeQuantity > 0) {
                msg.from = ItemSlot;
                msg.to = 0;
                msg.qty = (int)TakeQuantity;
                send_message((int)&g_world, OP_MoveItem, &msg, sizeof(msg), 1);   // 0x0054e51a
            }

            if (g_pEQMain->MerchantOpen == 0
                || g_pCharInfo->Inventory[0] == 0)
            {
                if (Unknown1D8 != 0
                    && g_pEQMain->TradeOpen != 0
                    && g_pTradeTarget != 0)
                {
                    g_pEQMain->TradeAcceptedSelf = 0;
                    g_pEQMain->TradeAcceptedOther = 0;
                } else {
                    if (HouseBankMove != 0) {
                        m.id = (short)g_pSelf->SpawnId;
                        m.sernbr = (int)*(short*)((char*)g_0x007f950c + 0x62);
                        m.slot = HouseBankSlot;
                        m.value = 0;
                        if (item == 0) {
                            m.recnum = (short)0xffff;
                        } else {
                            if (CanDrop(item, (int)(1))) {
                                m.recnum = item->ID;
                                unsigned short t = item->Type;
                                m.type = t;
                                m.value = item->Cost;
                                if (t == 0)
                                    memcpy(&m.affect, &((EQ_Equipment*)item)->EffectBuffType, sizeof(m.affect));   // the 10-byte buff record (EQ_Equipment.h)  // 0x005c6c50
                            }
                        }
                        send_message((int)&g_world, OP_HouseItem, &m, sizeof(m), 1);   // 0x0054e51a
                    }
                }
            } else {
                g_pEQMain->SellItem((int*)&g_pCharInfo->Inventory[0], 0);   // the slot as SellItem's int* parameter // 0x0047e0af
            }

            *ItemPtr = item;
            if (ItemSlot > 0 && ItemSlot < 0x1e)
                g_pDisplay->DoItemSlot(g_pSelf, (short)ItemSlot); // 0x004a9c8a
        }
    }

    Deactivate();
    }
}
