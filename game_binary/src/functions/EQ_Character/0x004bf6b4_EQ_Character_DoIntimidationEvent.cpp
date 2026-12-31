#include "CDisplay.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
class EQPlayer;
extern "C" int g_world;

#include "StringTable.h"

#include "CEverQuest.h"
extern "C" void send_message(int world, int opcode, void* buf, int len, int flag);   // 0x0054e51a
#include "EQ_Character.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

void EQ_Character::DoIntimidationEvent()
{
    int animation;
    Animation_Struct msg;   // message 0x40A1

    EQPlayer* entity = SpawnInfo;
    if (entity == 0)
        return;
    if (entity->Type == 0) {
        if (entity->StandingState != 0x64)
            goto fishing;
        {
            EQPMInfo* actor = entity->ActorInfo;
            unsigned char stage = actor->IntimidationStage;
            if (stage < 1)
                return;
            if (g_pDisplay->GameTimeMs < actor->IntimidationTimer)
                return;
            EQPlayer* target = g_pTarget;
            if ((int)target == 0 || (int)target == (int)entity || (int)target == (int)g_pControlledPlayer) {
                g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_CANT_INTIMIDATE_YOURSELF, 0)), 0x10e, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
                SpawnInfo->ActorInfo->IntimidationTimer = 0;
                goto reload;
            }
            while (1) {
                switch (stage) {
                case 1:
                    actor->IntimidationTimer = 0;
                    goto reload;
                case 2:
                    animation = ((((char)Class != CLASS_MONK) - 1) & 0x2c) + 2;
                    goto do_anim;
                case 3:
                    animation = ((((char)Class != CLASS_MONK) - 1) & 0x26) + 7;
                    goto do_anim;
                case 4:
                    animation = ((((char)Class != CLASS_MONK) - 1) & 0x2a) + 5;
                    goto do_anim;
                case 5:
                    animation = ((((char)Class != CLASS_MONK) - 1) & 0xfffffffb) + 6;
                    goto do_anim;
                case 6:
                    animation = 0x2b;
                    break;
                default:
                    return;
                }
                break;
            }
do_anim:
            SpawnInfo->ActorInfo->IntimidationStage -= 1;
            SpawnInfo->ActorInfo->IntimidationTimer =
                g_pDisplay->GameTimeMs + 0x3e8;
            {
                EQPlayer* e3 = SpawnInfo;
                msg.spawnid = (short)(e3)->SpawnId;
                msg.action = animation;
                msg.anim_speed = 1.2f;
                (g_pDisplay->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(e3, animation, 1, 0, 1.2f, 1);   // 0x004d933a (definer: ..., float speedMul, float blendTime)
            }
            send_message((int)&g_world, OP_Animation, &msg, sizeof(msg), 1);   // 0x0054e51a
            return;
        }
    }

    entity = SpawnInfo;
    if (entity == 0)
        return;
    goto fishing;

reload:
    entity = SpawnInfo;
fishing:
    entity->ActorInfo->IntimidationStage = 0;
}
