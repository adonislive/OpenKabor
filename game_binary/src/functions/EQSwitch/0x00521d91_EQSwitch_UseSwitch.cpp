#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "EQPlayer.h"
#include "Packets.h"   // EQToggleSwitch, message 0x408D out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x00521d91 EQSwitch_UseSwitch
// member fn, ECX=this (ESI), RET 0xc: the spawn using it (an EQP_IDArray index, 0 none), the item held, the skill.
// Range and lock checks, then the state change; a combination switch passes the use on to its LinkedIds; outside the
// game loop it sends packet 0x408D instead.

extern "C" float g_0x005e577c;   // 0.01

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "EQGfx_Dx8.h"   // t3dGetScaledActorBoundingRadius

#include "CDisplay.h"


#include "StringTable.h"

#include "CEverQuest.h"

extern "C" void send_message(void* world, int opcode, void* buf, int size, int flag);  // 0x0054e51a; cdecl send_message

#include "EQSwitch.h"
void EQSwitch::UseSwitch(unsigned short spawnId, short itemId, short skill)   // 0x00521d91
{
    bool openFlag = 0;

    unsigned char st = SwitchType;
    if (st == 0x36 || st == 0x37 || st == 0x38)
        return;

    if ((st < 0x69 || st > 0x6b) && (this->*(short (EQSwitch::*)())&EQSwitch::GetSwitchDamage)() == 0) {   // 0x005217ba (definer returns int; the caller's short kept)
        if (State == 2)
            return;
        if (State == 3)
            return;
    }

    if (State == 1 && Param == -2)
        return;

    if (skill > 0xfe)
        skill = 0xfe;

    EQPlayer* player;
    if (spawnId > 0 && spawnId < 0x1388)
        player = g_EntityArray[spawnId];
    else
        player = 0;

    if (player != 0) {
        if (SwitchIsNotUsable(skill) != 0) // 0x00521d6f
            return;
        float dist = g_pDisplay->TrueDistance(player->Y, player->X, player->X, // 0x004b1ed3
                                                Y, X, Z, 0.0f);
        float radius;
        if (Actor != 0)
            radius = (*t3dGetScaledActorBoundingRadius)(Actor) * 0.25f;   // 0x007f9a34; 0x005e620c
        else
            radius = (float)(int)Scale * g_0x005e577c;
        if (dist > (radius + player->Height) + 20.0f) {   // 0x005e3840
            char* msg = g_pStringTable->getString(STR_YOU_CANT_REACH_THAT_GET_CLOSER, 0); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(msg); // 0x005380fd
            return;
        }
    }

    if (g_pEverQuest->GameState == 1 || passed_tutorial != 0) {
        if (HasCombo == 0) {
            if (SwitchWasOpened(itemId, skill, player, &openFlag) != 0) { // 0x00521c77
                if ((this->*(short (EQSwitch::*)())&EQSwitch::GetSwitchDamage)() != 0)   // 0x005217ba (definer returns int; the caller's short kept)
                    (this->*(void (EQSwitch::*)(int, EQPlayer*, char))&EQSwitch::ChangeState)(4, player, openFlag);   // 0x00521815 (re-typed on purpose: the caller's int / char arguments kept)
                else if (State == 0)
                    (this->*(void (EQSwitch::*)(int, EQPlayer*, char))&EQSwitch::ChangeState)(2, player, openFlag);   // 0x00521815 (re-typed on purpose: the caller's int / char arguments kept)
                else
                    (this->*(void (EQSwitch::*)(int, EQPlayer*, char))&EQSwitch::ChangeState)(3, player, openFlag);   // 0x00521815 (re-typed on purpose: the caller's int / char arguments kept)
            }
        } else {
            if (SwitchWasOpened(itemId, skill, player, &openFlag) != 0) { // 0x00521c77
                if (Clickable != 0) {
                    Combo[0] = (Combo[0] == 0);
                } else {
                    if (spawnId > 0)
                        return;
                }
                if ((Combo[0] == ComboTarget[0] && Combo[1] == ComboTarget[1] &&
                     Combo[2] == ComboTarget[2] &&
                     (Combo[3] == ComboTarget[3] && Combo[4] == ComboTarget[4])) ||
                    State == 1) {
                    if ((this->*(short (EQSwitch::*)())&EQSwitch::GetSwitchDamage)() != 0)   // 0x005217ba (definer returns int; the caller's short kept)
                        (this->*(void (EQSwitch::*)(int, EQPlayer*, char))&EQSwitch::ChangeState)(4, player, openFlag);   // 0x00521815 (re-typed on purpose: the caller's int / char arguments kept)
                    else if (State == 0)
                        (this->*(void (EQSwitch::*)(int, EQPlayer*, char))&EQSwitch::ChangeState)(2, player, openFlag);   // 0x00521815 (re-typed on purpose: the caller's int / char arguments kept)
                    else
                        (this->*(void (EQSwitch::*)(int, EQPlayer*, char))&EQSwitch::ChangeState)(3, player, openFlag);   // 0x00521815 (re-typed on purpose: the caller's int / char arguments kept)
                    int i = 0;
                    do {
                        unsigned char lv = LinkedIds[i];
                        if (lv != 0xff && lv != SwitchId) {
                            EQSwitch* targetSwitch = get_switch_with_id(lv, 0);   // 0x005214d5
                            if (targetSwitch != 0) {
                                char val = LinkedCombo[i];
                                if (val >= 0 && val <= 4) {
                                    if (targetSwitch->Clickable == 0 || val != 0) {
                                        targetSwitch->Combo[val] = (targetSwitch->Combo[val] == 0);
                                    }
                                    targetSwitch->UseSwitch(0, itemId, skill);   // 0x00521d91 (on the linked switch)
                                }
                            }
                        }
                        i++;
                    } while (i < 5);
                }
            }
        }
    } else if (passed_solo == 0) {
        EQToggleSwitch sd;   // message 0x408D: use this switch
        sd.id = SwitchId;
        sd.picking_skill = skill;
        sd.record_nbr = itemId;
        sd.player_id = spawnId;
        send_message(&g_world, OP_ClickDoor, &sd, sizeof(sd), 1);   // 0x0054e51a
    }
}
