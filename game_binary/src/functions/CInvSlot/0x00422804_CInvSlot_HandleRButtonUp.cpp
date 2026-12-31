#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
extern "C" int g_0x007d0254; // actionInProgress; C, decided for this address
#include "EQ_Item.h"
#include "CLootWnd.h"
#include "EQ_Note.h"
// 0x00422804 CInvSlot::HandleRButtonUp(CXPoint)
// __thiscall, this=EDI, RET 8 (CXPoint = 2 ints)
// Key trick: EBX caches constant 1 via PUSH 1; POP EBX

#include "EQ_PC.h"
#include "EQ_Container.h"
#include "CContainerMgr.h"




class CContainerMgr;
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager

extern "C" bool __cdecl IsValidSpellIndex(int sid);          // 0x004d79ea; IsValidSpellIndex

#include "CInvSlot.h"
#include "CInvSlotWnd.h"
#include "CXWndManager.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_WaitingForServerAck
class EQ_Container;
void CInvSlot::HandleRButtonUp(int px, int py)   // 0x00422804
{
    if (g_WaitingForServerAck) return;
    CInvSlotWnd* wnd = InvSlotWnd;
    if (!wnd) return;
    int idx = wnd->EQType;
    if (idx == -1) return;
    if (idx >= 0x1f40 && idx <= 0x1f5e) return;

    int one = 1;
    if (g_pCXWndManager->GetKeyboardFlags() & one) return; // 0x00809db4; 0x0059e6f0
    if (((unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 1)) & one) return; // 0x00809db4; 0x0059e6f0
    if (((unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 2)) & one) return; // 0x00809db4; 0x0059e6f0

    short curSpell = g_pSelf->ActorInfo->CastingSpellId;
    if (curSpell != -1) {
        if (IsValidSpellIndex((int)curSpell)) {   // 0x004d79ea
            int sid = g_pSelf->ActorInfo->CastingSpellId;
            EQ_Spell* spellPtr;
            if (sid >= 0 && sid < 0xfa0)
                spellPtr = g_pSpellManager->Spells[sid];
            else
                spellPtr = g_pSpellManager->DefaultSpell;

            if (!g_pCharInfo->BardCastBard(spellPtr, g_pSelf->Class)) return; // 0x004c61f1
        }
    }

    EQ_Container* item = (EQ_Container*)Item;
    if (!item) return;

    if (idx >= 0x1388 && idx < 0x13a6) {
        g_pLootWnd->RequestLootSlot(idx - 0x1388, one); // 0x00426b02
        return;
    }

    unsigned char t = item->Type;
    if (t == one) {
        if (item->IsOpen()) {   // IsOpen 0x004cd7dd
            g_pContainerMgr->CloseContainer((EQ_Container*)Item, one);   // 0x0063d6b8; 0x004169e5
        } else {
            g_pContainerMgr->OpenContainer((EQ_Container*)Item, idx); // 0x0063d6b8; 0x004168bd
        }
        return;
    }

    if (idx >= 0x3e8) return;
    if (t == 2) {
        ((EQ_Note*)item)->SendTextRequestMsg(); // 0x004ce45d
        return;
    }
    if (t == 0 && idx <= 0x1e) {
        DoDrinkEatPoison((EQ_Item*)((int)item), idx);   // 0x004223ca
    }
}
