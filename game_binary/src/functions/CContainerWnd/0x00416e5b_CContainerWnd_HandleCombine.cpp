#include "EQ_Container.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Item.h"
extern "C" int g_0x007d0254; // combine counter (INC dword); C, decided for this address
#include "StringTable.h"
// 0x00416e5b CContainerWnd_HandleCombine
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (pass &g_0x007952fc)

#include "CDisplay.h"
    // 0x00550efe thiscall

#include "EQ_PC.h"
#include "CContainerMgr.h"
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "CEverQuest.h"
extern "C" int send_message(int world, int op, int buf, int size, int flag);  // 0x0054e51a; __cdecl send_message



// 0x00416e5b CContainerWnd_HandleCombine
#include "CContainerWnd.h"
#include "EQMisc.h"   // g_WaitingForServerAck
void CContainerWnd::HandleCombine()   // 0x00416e5b
{
    if (CanCombine == 0) return;
    EQ_PC* ci = g_pCharInfo;
    if (ci == 0) return;
    EQ_Container* cont = pContainerInfo;
    doCombine msg;   // message 0x4105: combine the items in this container
    EQ_Container* active;
    int idx, count, i;

    if ((cont->Combine==0x18 && ci->Class!=CLASS_WIZARD) || (cont->Combine==0x19 && ci->Class!=CLASS_MAGICIAN) ||
        (cont->Combine==0x1a && ci->Class!=CLASS_NECROMANCER) || (cont->Combine==0x1b && ci->Class!=CLASS_ENCHANTER))
        { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOUR_CLASS_MAY_NOT_USE_THIS, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x1f && ci->Race!=RACE_HIGH_ELF)   { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_HIGH_ELVES_MAY_USE_THIS, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x20 && ci->Race!=RACE_DARK_ELF)   { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_DARK_ELVES_MAY_USE_THIS, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x21 && ci->Race!=RACE_OGRE) { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_OGRES_MAY_USE_THIS_FORGE, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x22 && ci->Race!=RACE_DWARF)   { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_DWARVES_MAY_USE_THIS_FORGE, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x23 && ci->Race!=RACE_GNOME) { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_GNOMES_MAY_USE_THIS_FORGE, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x24 && ci->Race!=RACE_BARBARIAN)   { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_BARBARIANS_MAY_USE_THIS_FORGE, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x26 && ci->Race!=RACE_IKSAR){ g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_IKSARS_MAY_USE_THIS_FORGE, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if ((cont->Combine==0x27 && ci->Race!=RACE_HUMAN) || (cont->Combine==0x28 && ci->Race!=RACE_HUMAN))
        { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_HUMANS_MAY_USE_THIS_FORGE, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x2d && ci->Race!=RACE_IKSAR){ g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_IKSAR_MAY_USE_THIS_POTTERY, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x2a && ci->Race!=RACE_ERUDITE)   { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_ERUDITES_MAY_USE_THIS_TAILORING, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x29 && ci->Race!=RACE_HALFLING) { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_HALFLINGS_MAY_USE_THIS_TAILORING, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x2b && ci->Race!=RACE_WOOD_ELF)   { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_WOOD_ELVES_MAY_USE_THIS_TAILORING, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99
    if (cont->Combine==0x2c && ci->Race!=RACE_WOOD_ELF)   { g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ONLY_WOOD_ELVES_MAY_USE_THIS_FLETCHING, 0),0xf,1); return; } // 0x007f9490; 0x00550efe ; 0x00537f99

    if (((EQ_Container*)ci->Inventory[0]) == 0 && g_pDisplay->CursorMoneyType == 0) {
    msg.itemrefnum   = cont->ID;          // asm: id-store, type-read, f1a, type-store
    msg.type = cont->Combine;
    msg.product  = -1;
    msg.skill  = 0;
    msg.location = 0;

    active = g_pContainerMgr->WorldContainer;   // 0x0063d6b8
    if (active != 0 && active == cont) {
        msg.location = 0x3e8;
    } else {
        for (idx = 0; idx < 30; idx++)
            if (((EQ_Container*)ci->Inventory[idx]) == cont) msg.location = (short)idx;
        if (msg.location == 0) return;
    }

    count = 0;
    for (i = 0; i < 10; i++) {
        msg.item[i] = -1;
        if (i < cont->Capacity && (EQ_Container*)cont->items[i] != 0) {
            msg.item[i] = ((EQ_Container*)cont->items[i])->ID;
            count++;
        }
    }
    if (count > 0) {
        g_WaitingForServerAck++;
        send_message((int)&g_world, OP_TradeSkillCombine, (int)&msg, sizeof(msg), 1);   // 0x0054e51a
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_MUST_PLACE_ITEMS_IN_THIS, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    }
    return;
    }
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_CANNOT_COMBINE_ITEMS_WHEN_YOUR, 0),0xf,1); // 0x007f9490; 0x00550efe ; 0x00537f99
}
