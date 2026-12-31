#include "EqSoundManager.h"
#include "CItemDisplayWnd.h"
#include "CMerchantWnd.h"
#include "CQuantityWnd.h"
#include "CInvSlotWnd.h"
#include "CBazaarSearchWnd.h"
#include "CBazaarWnd.h"
#include "EQ_Container.h"   // before CTradeWnd.h: its struct EQ_Container forward declaration, seen first, gave this file's CloseContainer 0x004169e5 calls the struct mangling
#include "CTradeWnd.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "CGiveWnd.h"
#include "CCursorAttachment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" int g_0x007d0254; // flag; C, decided for this address
// 0x00421e48 CInvSlot::HandleLButtonUp  member fn, ECX=this=ESI, RET 0xc

#include "CDisplay.h"
#include "EQ_Character.h"
#include "CXPoint.h"

class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager

extern "C" bool IsValidSpellIndex(int);              // 0x004d79ea; IsValidSpellIndex
#include "EQMisc.h"


#include "CContainerMgr.h"
#include "CXWndManager.h"

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQPMInfo.h"


#include "CInvSlotMgr.h"
#include "CInvSlot.h"
void CInvSlot::HandleLButtonUp(CXPoint pt, char hotButtonSlot)   // 0x00421e48; CInvSlotWnd::HandleLButtonUp passes the window's HotButtonSlot
{
    int idx;
    EQ_PC* character;
    EQ_PC* character2;
    int cursorItem;
    unsigned int flags;
    CInvSlot* self = this;
    int zero = 0;

    if (g_pQuantityWnd->Activated != zero) goto L_234c;   // 0x0063d658
    {
        int w = (int)self->InvSlotWnd;
        if (w == zero) goto L_234c;
        idx = ((CInvSlotWnd*)w)->EQType;
    }
    if (idx == -1) goto L_234c;
    if (idx < 0x1f40) goto L_e94;
    if (idx <= 0x1f5e) goto L_234c;
L_e94:
    if ((((char)(g_pCXWndManager->GetKeyboardFlags() >> 2)) & 1) != 0) {   // 0x00809db4; 0x0059e6f0
        int it = (int)self->Item;
        if (it == zero) goto L_234c;
        g_pItemDisplayWnd->SetItem((EQ_Item*)(it), 1);   // 0x0063d5e0
        g_pItemDisplayWnd->Activate();   // 0x0063d5e0; slot 65
        goto L_234c;
    }
L_ed2:
    if (idx >= 0x1b58 && idx <= 0x1ba8) {
        g_pInvSlotMgr->SelectSlot((void*)self);   // 0x0063d6b4; 0x00423054
        g_pBazaarWnd->SelectBazaarSlotItem(idx, self->TextureAnimation); // 0x0063d670; 0x004079c5
        goto L_234c;
    }
L_f02:
    if (g_WaitingForServerAck != zero) goto L_234c;
    {
        short sv = g_pSelf->ActorInfo->CastingSpellId;
        if (sv != -1 && IsValidSpellIndex((int)sv) != 0) {   // 0x004d79ea
            int sid = (int)g_pSelf->ActorInfo->CastingSpellId;
            EQ_Spell* spell;
            if (sid >= zero && sid < 0xfa0)
                spell = g_pSpellManager->Spells[sid];
            else
                spell = g_pSpellManager->DefaultSpell;
            if (g_pCharInfo->BardCastBard(spell, g_pSelf->Class) == 0) goto L_234c; // 0x004c61f1
        }
    }
L_f85:
    if (g_pMerchantWnd->Activated != zero) {   // 0x0063d664
        EQPlayer* msi = g_pMerchant;
        if (msi != (EQPlayer*)zero && (char)(msi)->Type == zero) {
            if (idx < 0x1770 || idx > 0x17c0) goto L_234c;
        }
        g_pInvSlotMgr->SelectSlot((void*)self);   // 0x0063d6b4; 0x00423054
        g_pMerchantWnd->SelectBuySellSlot(idx, self->TextureAnimation);   // 0x0063d664; 0x00427614
        goto L_234c;
    }
    character = g_pCharInfo;
    if (character == (EQ_PC*)zero) goto L_234c;
    {
        CCursorAttachment* cursor = g_pCursorAttachment;   // 0x0063d640
        if (cursor->Activated != zero) {
            if (g_pDisplay->CursorMoneyType != zero) goto L_234c;
            if (hotButtonSlot != zero) {
                int vv = cursor->AttachType;
                if (vv >= 4 && vv <= 0xa) goto L_234c;
            }
            if ((int)character->Inventory[0] == zero) {
                cursor->Deactivate();   // slot 34
                g_pDisplay->CursorHasHotButton = (char)zero;
            }
        }
    }
L_2036:
    character2 = g_pCharInfo;
    if ((cursorItem = (int)character2->Inventory[0]) == zero) {
        int it = (int)self->Item;
        if (it == zero) goto L_2331;
        if (idx < 0xbb8) goto L_2068;
        if (idx < 0xfa0) goto L_2331;
L_2068:
        if (IsStackable((EQ_Item*)it) != 0   // 0x004f0bd4
            && (idx < 0x1388 || idx >= 0x13a6)
            && (idx < 0xfa0 || idx >= 0xfbe)) {
            EQ_Equipment* item2 = (EQ_Equipment*)self->Item;
            int qty = ((int)item2->StackCount - 1) / (int)item2->MaxCharges + 1;
            CXRect rect;
            CXRect* r = &((CXWnd*)self->InvSlotWnd)->GetClientRect();   // slot 54
            rect.left = r->left; rect.top = r->top; rect.right = r->right; rect.bottom = r->bottom;
            CXPoint pt;
            pt = rect.CenterPoint();   // 0x00404d76
            g_pQuantityWnd->Activate((CXWnd*)self->InvSlotWnd, qty, qty, pt.x, pt.y, 1);   // 0x0063d658; 0x0042f28a
            goto L_234c;
        }
L_2111:
        {
            EQ_Item* it2 = self->Item;
            if (it2->Type != 1) goto L_212b;
            g_pContainerMgr->CloseContainer((EQ_Container*)it2, 1);   // 0x0063d6b8; 0x004169e5
        }
L_212b:
        if (idx >= 0x16) goto L_2146;
        g_pDisplay->HandleMaterial(g_pCharInfo, idx, (EQ_Equipment*)zero, (EQ_Equipment*)self->Item); // 0x004a28b0
L_2146:
        if (g_pInvSlotMgr->MoveItem(idx, zero, 1, 1) == 0) goto L_2331;   // 0x0063d6b4
        goto L_22ee;
    }
L_2164:
    if (idx < 0x1e && idx > zero) {
        if (CanItemEquipInSlot(character2, ((EQ_Item*)cursorItem)->EquipableSlots, (short)(idx), (EQ_Item*)(cursorItem)) == 0) goto L_2331;
        if (idx < 0x16
            && g_pCharInfo->can_use_item(g_pCharInfo->Inventory[0]) == 0) { // 0x004bb8e8
            g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
                (int)g_pStringTable->getString(STR_YOUR_CLASS_DEITY_AND_OR_RACE_MAY_NOT_EQUIP_THAT_ITEM_INVSLOT, (bool*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(zero))))))))))))))), 0xd, 1); // 0x007f9490; 0x00550efe
            goto L_2331;
        }
L_21ce:
        {
            EQ_Item* it3 = self->Item;
            if ((int)it3 == zero) goto L_21ec;
            if (it3->Type != 1) goto L_21ec;
            g_pContainerMgr->CloseContainer((EQ_Container*)it3, 1);   // 0x0063d6b8; 0x004169e5
        }
L_21ec:
        if (idx >= 0x16) goto L_22c1;
        g_pDisplay->HandleMaterial(g_pCharInfo, idx, // 0x004a28b0
            (EQ_Equipment*)g_pCharInfo->Inventory[0], (EQ_Equipment*)self->Item);
        goto L_22c1;
    }
L_2215:
    if (idx >= 0xbb8 && idx < 0xbd6) {
        if ((int)self->Item != zero) goto L_2331;
        if (g_pTradeWnd->Activated == zero   // 0x0063d668
            && g_pGiveWnd->Activated == zero) goto L_2331;   // 0x0063d678
        {

            if (g_pTradeTarget != (EQPlayer*)zero && g_pTradeTarget->Type == 1) goto L_22c1;
        }
        if (CanDrop((EQ_Item*)(cursorItem), (int)(1)) == 0) goto L_2331;
        goto L_22c1;
    }
    else if (idx >= 0xbd6 && idx < 0xfa0) goto L_2331;
    else if (idx >= 0x1388 && idx < 0x13a6) goto L_2331;
    else if (idx <= 0x1e) goto L_2331;
    else {
        EQ_Item* it4 = self->Item;
        if ((int)it4 == zero) goto L_22c1;
        if (it4->Type != 1) goto L_22c1;
        g_pContainerMgr->CloseContainer((EQ_Container*)it4, 1);   // 0x0063d6b8; 0x004169e5
    }
L_22c1:
    if (g_pInvSlotMgr->MoveItem(zero, idx, 1, 1) == 0) goto L_2331;   // 0x0063d6b4
    self->InvSlotWnd->Quantity |= -1;
    g_pCursorAttachment->Deactivate();   // 0x0063d640; slot 34
L_22ee:
    if (idx == 0xd) goto L_22fd;
    if (idx == 0xe) goto L_22fd;
    if (idx != 0xb) goto L_230f;
L_22fd:
    g_pDisplay->DoItemSlot(g_pSelf, idx); // 0x004a9c8a
L_230f:
    if (idx >= 0x1e) goto L_2320;
    UpdateLight(g_pCharInfo);
L_2320:
    g_pEqSoundManager->WavePlay(0x92, (void*)(zero)); // 0x004d518b
L_2331:
    if ((int)g_pCharInfo->Inventory[0] != zero)
        g_pDisplay->CursorHasItem = 1;
    else
        g_pDisplay->CursorHasItem = (char)zero;
L_234c:
    ;
}
