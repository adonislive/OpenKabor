#include "EQ_Equipment.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "Packets.h"   // switchClick, message 0x410F out
// 0x00547034 CEverQuest::ClickedSwitch (member function, ECX=this, RET 8)
// block 2's store position:
// `itemId = -1;` moved BELOW the null-check, which previously produced the original's
// `cmp ebx,edi` + post-jz `or esi,-1`.
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void send_message(void* world, int opcode, void* buf, int len, int flag);   // 0x0054e51a


#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQ_Character.h"
#include "EQSwitch.h"
EQSwitch* CEverQuest::ClickedSwitch(short mouseX, short mouseY)   // 0x00547034
{
    unsigned short hasRequiredSkill = 0;
    short itemId;
    EQ_Equipment* heldItem;
    unsigned char itemSkill;
    unsigned char b2v;
    int* clickedActor;
    EQSwitch* clickedSwitch;
    EQ_PC* ci;

    clickedActor = (int*)(g_pDisplay->GetClickedActor((int)mouseX, (int)mouseY, 0)); // 0x004b008a
    if (clickedActor == 0)
        return 0;

    clickedSwitch = g_pSwitchList->get_switch((T3D_tagACTORINSTANCE*)clickedActor);   // 0x005214b6
    if (clickedSwitch == 0)
        goto ret_switch;
    itemId = -1;

    if ((clickedSwitch->*(short (EQSwitch::*)())&EQSwitch::GetSwitchDamage)() != 0) {   // 0x005217ba (definer returns int)
        hasRequiredSkill = (unsigned short)g_pCharInfo->HasSkill(SKILL_DISARM_TRAPS); // 0x004b9f08
        goto do_use;
    }
    ci = g_pCharInfo;
    heldItem = (EQ_Equipment*)(ci->Inventory[0]);
    if (heldItem == 0)
        goto do_use;
    b2v = heldItem->Type;
    do {
        if (b2v != 0)
            goto lab_117;
        itemSkill = heldItem->Skill;
        if (itemSkill == 0xc) {
            itemId = (unsigned short)heldItem->ID;
            hasRequiredSkill = (unsigned short)(ci)->HasSkill(SKILL_PICK_LOCK); // 0x004b9f08
            goto do_use;
        }
        if (itemSkill == 0x21)
            goto lab_117;
        itemId = (unsigned short)heldItem->ID;
        if (itemSkill != 0x27)
            goto lab_11e;
        hasRequiredSkill = heldItem->HouseLockID;
        if (clickedSwitch->SwitchType == 0x38) {
            switchClick msg;   // message 0x410F: this switch, with the item and skill used on it
            msg.id = clickedSwitch->SwitchId;
            msg.itemId = (unsigned short)itemId;
            msg.skill = hasRequiredSkill;
            send_message(&g_world, OP_ClickSwitch, &msg, sizeof(msg), 1);   // 0x0054e51a
        }
    } while (b2v > 0);
    goto do_use;

lab_117:
    itemId = (unsigned short)heldItem->ID;
lab_11e:
    hasRequiredSkill = 0;

do_use:
    {
        EQPlayer* playerSpawn = g_pCharInfo->SpawnInfo;
        if (playerSpawn == 0)
            clickedSwitch->UseSwitch( // 0x00521d91
                g_pSelf->SpawnId, itemId, hasRequiredSkill);
        else
            clickedSwitch->UseSwitch( // 0x00521d91
                playerSpawn->SpawnId, itemId, hasRequiredSkill);
    }

ret_switch:
    return clickedSwitch;
}
