#include "EQ_Bag.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CEverQuest.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f64f8[];   // container of the data around 0x007f64f8
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
#include <string.h>  // memcpy (the real C runtime header)
extern int g_0x0063beb0; // oldScreenMode
extern int g_0x00798624; // g_rightClickProcessed
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// 0x00495404 EQ_Main_doHotButtonRightClick
// member fn, ECX=this (ESI), RET 4, EBX zero cache, EDI=hotButtonIndex

#include "CDisplay.h"
extern "C" char  g_0x0079856c;   // InChatMode
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char  g_0x007f62e8;   // socials dest buffer
#include "EQMisc.h"   // EQSOCIAL, g_Socials

#include "EQ_Main.h"
#include "CHotButtonWnd.h"   // HotButtonSlot (the hot-button slots)

extern "C" int  __cdecl send_message(void*, int, void*, int, int);         // 0x0054e51a; send_message

#include "EQ_Overlay.h"
#include "Packets.h"   // launchSpellInfo, message 0x4182 out


void EQ_Main::doHotButtonRightClick(short hotButtonIndex)   // 0x00495404
{
    int zero = 0;
    int hbi = hotButtonIndex;
    EQ_Bag* piv;
    short slot;

    if (((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Type == 5) {   // 0x007f69f6; 0x007f6542
        if (g_0x00798624 == zero) {
            EQ_Container* p = (EQ_Container*)(g_pCharInfo->Inventory[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id]);   // 0x007f69f6; 0x007f6542
            if (p != 0 && p->Type == 1) {
                if (p->isOpen == 1) {
                    if (g_pBag1->IsActive() == 0
                        || (char*)g_pBag1->Container != (char*)p) {
                        if (g_pBag2->IsActive() == 0
                            || (char*)g_pBag2->Container != (char*)p)
                            goto L_4955ab;
                        p->isOpen = 0;
                        g_pBag2->Deactivate();
                        g_pBag2->Container = 0;
                    } else {
                        p->isOpen = 0;
                        g_pBag1->Deactivate();
                        g_pBag1->Container = 0;
                    }
                } else {
                    if (g_pBag1->IsActive() == 0) {
                        p->isOpen = 1;
                        g_pBag1->Container = p;
                        g_pBag1->Activate(((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id - 0x16);   // 0x007f69f6; 0x007f6542; 0x0043d728
                        slot = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
                        piv = g_pBag1;
                    } else {
                        if (g_pBag2->IsActive() != 0)
                            goto L_4955ab;
                        p->isOpen = 1;
                        g_pBag2->Container = p;
                        g_pBag2->Activate(((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id - 0x16);   // 0x007f69f6; 0x007f6542; 0x0043d728
                        slot = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
                        piv = g_pBag2;
                    }
                    piv->InventorySlot = slot;
                }
            }
        }
L_4955ab:
        {
            short act = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
            EQ_Item* item2 = g_pCharInfo->Inventory[act];
            EQ_Item* item2b = g_pCharInfo->Inventory[act];
            if (item2 != 0 && item2->Type == 0 && item2b != 0)
                DoDrinkEatPoison((EQ_Equipment*)((void*)((int)item2)), item2, act); // 0x00485653
        }
    }

    char t = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Type;   // 0x007f69f6; 0x007f6542
    if (t == 2) {
        if (g_ScreenMode == 2) {
            g_0x0063beb0 = 2;
            g_ScreenMode = 1;
            g_pDisplay->ChangeVideoMode(zero);
        }
        Deactivate();
        PickingCombatSkill = 1;
        PickSlot = (short)(char)((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
        LastActionCode = -1;
        PressedAction = -1;
        ReleasedAction = -1;
        CurrentScreen = 2;
    } else if (t == 3) {
        if (g_ScreenMode == 2) {
            g_0x0063beb0 = 2;
            g_ScreenMode = 1;
            g_pDisplay->ChangeVideoMode(zero);
        }
        Deactivate();
        PickingAbilitySkill = 1;
        PickSlot = (short)(char)((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
        LastActionCode = -1;
        PressedAction = -1;
        ReleasedAction = -1;
        CurrentScreen = 1;
    } else if (t == 4) {
        short sel = ((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
        g_EditHotButtonId = sel;   // 0x007f67fa
        if (sel < 0x78) {
            if (g_ScreenMode == 2) {
                g_0x0063beb0 = 2;
                g_ScreenMode = 1;
                g_pDisplay->ChangeVideoMode(zero);
            }
            Deactivate();
            g_0x0079856c = 0;
            g_pEverQuest->TextIORedrawPending = 1;
            int s = g_EditHotButtonId;   // 0x007f67fa
            memcpy(&g_EditSocial,  // 0x007F62E8; 0x005c6c50
                         &g_Socials[s % 0xc + s / 0xc * 0xc], sizeof(EQSOCIAL));
            g_SocialEditLine = (char)0xff;   // 0x007f67fc
            Deactivate();
            CurrentScreen = 3;
            LastActionCode = -1;
            PressedAction = -1;
            ReleasedAction = -1;
            SocialEditOpen = 1;
        } else {
            ShowAltAbility((int)sel - 0x78); // 0x004963cb
            return;
        }
    } else {
        if (t != 7) return;
        if (g_0x00798624 != zero) return;
        short* pa = &((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id;   // 0x007f69f6; 0x007f6542
        if (g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlotsByAction)[hbi + g_HotkeyPage * 10].Id] == -1) return;   // 0x007f69f6; 0x007f6542
        if (g_WaitingForServerAck != zero) return;
        g_WaitingForServerAck = 1;
        launchSpellInfo payload;   // message 0x4182, type 2, for this hot button's gem
        payload.slot = *pa;
        payload.spell = (short)g_pCharInfo->MemorizedSpell[payload.slot];
        payload.type = 2;
        send_message(&g_world, OP_MemorizeSpell, &payload, sizeof(payload), 1);   // 0x0054e51a
        return;
    }
    Activate();
}
