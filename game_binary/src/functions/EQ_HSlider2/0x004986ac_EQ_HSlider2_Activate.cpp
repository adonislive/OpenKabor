#include "EQ_Item.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // memcpy (the real C runtime header)
extern int g_0x00799738; // SHIFTisPressed
extern int g_0x0079973c; // CTRLisPressed
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
extern int g_0x008092e8; // MouseX
extern int g_0x008092ec; // MouseY
// 0x004986ac EQ_HSlider2_Activate MONSTER
// SEH from new EQ_Item() (op_new 0x168 + ctor 0x4cd7e8). Merchant(buy/sell) + slider tail.
// Twin: 0x00497c62 EQ_HSlider_Activate -- typed RECT form (byte-exact there).

#include "EQ_Button.h"
#include "EQ_Main.h"
#include "CDisplay.h"
typedef long LONG;
struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };
typedef struct tagRECT RECT;
typedef struct tagRECT* LPRECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(LPRECT lprc, int l, int t, int r, int b);
extern "C" __declspec(dllimport) int __stdcall CopyRect(LPRECT dst, const RECT* src);

extern "C" int g_0x007f950c;  // GuildChest
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" void __cdecl send_message(int, int, void*, int, int);  // 0x0054e51a; send_message/OpCode




#include "EQ_Equipment.h"



#include "EQ_HSlider2.h"
#include "Packets.h"   // moveItem 0x412C, retHouseItem 0x4112 (out)

// 0x004986ac EQ_HSlider2::Activate: a stack on the cursor's slot; one item goes straight to the
// cursor (or the merchant), more opens the splitter at the mouse
void EQ_HSlider2::Activate(EQ_Item** item, int slot)   // 0x004986ac
{
    EQ_Item* currentItem;
    int xLeft, yTop;
    int deltaY, deltaX;
    EQ_Button* e;
    if (item == 0) { Deactivate(); return; }       // feeder 1 -> tail-merged slot-2 call
    ItemPtr = item;
    ItemSlot = slot;
    currentItem = *item;
    if ((g_pEQMain == 0 || g_WaitingForServerAck == 0)
        && g_pCharInfo->Inventory[0] == 0
        && g_pDisplay->CursorMoneyType== 0
        && currentItem != 0
        && g_pDisplay->CursorHasHotButton== 0
        && currentItem->Type == 0)
    {
        Unknown1D4 = 0;
        if ((int)(char)((EQ_Equipment*)currentItem)->MaxCharges < 1) { Deactivate(); return; }  // feeder 2
        if (IsStackable(currentItem) == 0) return;                            // IsStackable 0x004f0bd4 == 0 -> epilogue
        if (g_pEQMain->MerchantOpen != 0
            && g_pEQMain->SelectedItemIndex < 0x1e) {
            MaxQuantity = 0x14;
            StackCount = 1;
        } else {
            MaxQuantity = (char)(((int)((EQ_Equipment*)currentItem)->StackCount - 1)
                / (int)(char)((EQ_Equipment*)currentItem)->MaxCharges) + 1;
            StackCount = ((EQ_Equipment*)currentItem)->StackCount;
        }

        if (MaxQuantity == 0) { Deactivate(); return; }   // feeder 3 (anchor) -> tail-merged slot-2 call

        if (MaxQuantity == 1) {
            // MERCHANT
            g_pEQMain->NeedsRedraw = 1;
            EQ_Item* pNew = (EQ_Item*)new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
            memcpy(pNew, currentItem, 0x168);  // 0x005c6c50
            g_pCharInfo->Inventory[0] = pNew;
            g_pDisplay->CursorHasItem= 1;
            ::operator delete(currentItem);  // 0x005c63b3

            int* pWorld = &g_world;
            moveItem msg;   // message 0x412C: the one item onto the cursor
            msg.from = ItemSlot;
            msg.qty = 1;
            msg.to = 0;
            send_message((int)pWorld, OP_MoveItem, &msg, sizeof(msg), 1);   // 0x0054e51a

            if (g_pEQMain->MerchantOpen != 0
                && g_pCharInfo->Inventory[0] != 0) {
                g_pEQMain->SellItem( (int*)(// 0x0047e0af
                    (EQ_Item**)(g_pCharInfo)->Inventory), 0);
            } else {
                if (Unknown1D8 != 0
                    && g_pEQMain->TradeOpen != 0
                    && g_pTradeTarget != 0) {
                    g_pEQMain->TradeAcceptedSelf = 0;
                    g_pEQMain->TradeAcceptedOther = 0;
                } else {
                    if (HouseBankMove != 0) {
                        retHouseItem m;   // message 0x4112 (a house-bank move): recnum -1 and value 0 for this slot
                        m.id = (short)g_pSelf->SpawnId;
                        m.sernbr = (int)*(short*)((char*)g_0x007f950c + 0x62);
                        m.recnum = -1;
                        m.slot = HouseBankSlot;
                        m.value = 0;
                        send_message((int)pWorld, OP_HouseItem, &m, sizeof(m), 1);   // 0x0054e51a
                    }
                }
            }
            *ItemPtr = 0;
            if (ItemSlot > 0 && ItemSlot < 0x1e)
                g_pDisplay->DoItemSlot(g_pSelf, (short)ItemSlot); // 0x004a9c8a
            return;
        }

        // SLIDER
        Active = 1;
        int x = mouse_client_x_dinput_accum;   // 0x008092e8
        int y = mouse_client_y_dinput_accum;   // 0x008092ec
        xLeft = x;
        if (0x200 < x) xLeft = 0x200;
        if (xLeft < 0) xLeft = 0;
        yTop = y;
        if (0x1a0 < y) yTop = 0x1a0;
        if (yTop < 0) yTop = 0;
        deltaX = xLeft - DestRect[0];
        deltaY = yTop - DestRect[1];
        SetRect((LPRECT)DestRect, xLeft, yTop, xLeft + 0x80, yTop + 0x40);

        e = Buttons;
        while (e != 0) {
            e->Move(deltaX, deltaY); // 0x0043fd1e
            CopyRect((LPRECT)ButtonRects[e->Id], (const RECT*)e->Rect);
            e = e->Next;
        }

        TakeQuantity = StackCount;
        LeaveQuantity = 0;
        SetRect((LPRECT)ThumbRect, ButtonRects[4][2], ThumbRect[1], ButtonRects[4][2] + 0xa, ThumbRect[3]);
        CopyRect((LPRECT)ButtonRects[4], (const RECT*)ThumbRect);

        Position = StackCount;
        ThumbRect[0] = Position * 0x38 / (int)MaxQuantity + ButtonRects[2][2];
        if (ThumbRect[0] > ButtonRects[3][0] - 0xa) ThumbRect[0] = ButtonRects[3][0] - 0xa;
        if (ThumbRect[0] < ButtonRects[2][2]) ThumbRect[0] = ButtonRects[2][2];
        ThumbRect[2] = ThumbRect[0] + 0xa;
        CopyRect((LPRECT)ButtonRects[4], (const RECT*)ThumbRect);

        if (g_0x0079973c != 0) {
            TakeQuantity = 1;
            LeaveQuantity = (short)(MaxQuantity - 1);
        } else {
            if (g_0x00799738 == 0)
                return;
            TakeQuantity = MaxQuantity;
            LeaveQuantity = 0;
        }
        ProcessButton(0, 1);
    }
}
