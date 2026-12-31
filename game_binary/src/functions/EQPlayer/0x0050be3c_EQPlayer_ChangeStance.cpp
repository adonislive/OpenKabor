#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
extern int g_0x00798600; // best guess: AutoRunBoolean_Numlock
extern int g_0x00798604; // best guess: g_poisonEffectTimer
extern int g_0x00798608; // best guess: g_activePoisonEffect
#include "EQMisc.h"   // g_CampingInProgress
extern "C" int g_0x00798738; // best guess: CampingInProgress (the C name 0x00530829 defines -- SH)
extern int g_0x007f95bc; // best guess: CampToDesktopBoolean
// 0x0050be3c EQPlayer_ChangeStance (our name and Zeal's game_structures.h model's; Mac, PPC and MMOBUGS EQClasses.h:5668
// ChangePosition, a note). Its argument stays char: as their unsigned char it came out 8 bytes longer.
#pragma optimize("y", off)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)



#include "StringTable.h"


#include "CEverQuest.h"


extern "C" void send_message(int, int, char*, int, int);  // 0x0054e51a; send_message/OpCode

#include "EQ_Character.h"
#include "EQPMInfo.h"
#include "Packets.h"   // spawnAppearance, message 0x40F5 out
void EQPlayer::ChangeStance(char newStance)   // 0x0050be3c
{
    int zero = 0;

    if ((char)StandingState == newStance)   // signed compare (the definer's char)
        return;

    if ((int)ActorInfo != zero && newStance != 's') {
        ActorInfo->Unknown18E = (char)zero;
    }

    if ((int)ActorInfo != zero && newStance == 'n' && (int)ActorInfo->Mount != zero) {
        return;
    }

    int charInfo = (int)CharInfo;

    if ((int)this != (int)g_pSelf)
        goto after_self_block;

    g_0x00798600 = zero;

    if (g_CampingInProgress != zero) {   // 0x00798738
        g_CampingInProgress = zero;   // 0x00798738
        g_0x007f95bc = zero;
        char* str = g_pStringTable->getString(STR_CAMP_ABANDON, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(str); // 0x005380fd
    }

    if (g_0x00798604 != 0) {
        char* str2 = g_pStringTable->getString(STR_YOUR_ATTEMPT_TO_APPLY_POISON_HAS, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(str2); // 0x005380fd
        g_0x00798604 = 0;
        g_0x00798608 = 0;
    }

    if (StandingState == 0x6e) {
        g_pEverQuest->DeacSpellScreen(); // 0x00545caf
    }

    {
        int is3d = (g_pDisplay)->is_3dON(); // 0x004a3ca8
        if (is3d && StandingState == 0x6f && newStance == 'd') {
            StandingState = 0x64;
            char canFit = (g_pDisplay)->CanIFitHere(this, Y, X, Z); // 0x0050453a
            if (!canFit || ActorInfo->ZCeiling - Z < ModelHeightOffset) {
                StandingState = 0x6f;
                return;
            }
            StandingState = 0x6f;
        }
    }

after_self_block:
    {
        int one = 1;

        if (charInfo != 0) {
            spawnAppearance pkt;   // message 0x40F5: this spawn's new stance (appearance type 0xE)
            pkt.spawn_id = SpawnId;
            pkt.type = 0xe;
            pkt.value = (unsigned char)newStance;
            send_message((int)&g_world, OP_SpawnAppearance, (char*)&pkt, sizeof(pkt), one);   // 0x0054e51a
            ((EQ_PC*)charInfo)->StandingState = newStance;
        }

        switch ((unsigned char)newStance) {
        case 'd':
        {
            char oldStance = StandingState;
            if (oldStance != 0x6f) {
                if (oldStance == 0x69 || ActorInfo->Animation == 0x24) {
                    ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(this, 0x24, one, one, 1.0f, one);   // 0x004d933a (CDisplay.h: the (..., float, float) overload selected, then re-typed to the caller's int last argument)
                } else if (oldStance != 0x66) {
                    ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(this, 0x21, one, one, 1.0f, one);   // 0x004d933a (CDisplay.h: the (..., float, float) overload selected, then re-typed to the caller's int last argument)
                }
            } else {
                ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(this, 0x18, one, one, 1.0f, one);   // 0x004d933a (CDisplay.h: the (..., float, float) overload selected, then re-typed to the caller's int last argument)
            }
            break;
        }
        case 'i':
            ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(this, 0x24, one, 0, 1.0f, one);   // 0x004d933a (CDisplay.h: the (..., float, float) overload selected, then re-typed to the caller's int last argument)
            MovementSpeed = 0.0f;
            MovementSpeedHeading = 0.0f;
            break;
        case 'n':
            ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(this, 0x21, one, 0, 1.0f, one);   // 0x004d933a (CDisplay.h: the (..., float, float) overload selected, then re-typed to the caller's int last argument)
            MovementSpeed = 0.0f;
            MovementSpeedHeading = 0.0f;
            {
                EQPMInfo* actor = ActorInfo;
                actor->StanceChangeTime = g_pDisplay->GameTimeMs;
            }
            break;
        case 'o':
        {
            int animId = ActorInfo->Animation;
            if (animId != 0x18 && animId != 0x16) {
                ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(this, 0x18, one, 0, 1.0f, one);   // 0x004d933a (CDisplay.h: the (..., float, float) overload selected, then re-typed to the caller's int last argument)
            }
            break;
        }
        case 's':
        {
            if ((int)ActorInfo != 0 && (int)ActorInfo->Mount != 0) {
                Dismount(); // 0x0051ff5f
                if (g_pCharInfo != 0 && (int)g_pSelf == (int)this) {
                    int affect = (int)(g_pCharInfo->GetPCSpellAffect(0x71, 0)); // 0x004c69fe
                    g_pCharInfo->RemovePCAffect(affect); // 0x004cb0d4
                }
            }
            if (ActorInfo->Animation != 0x10) {
                ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(this, 0x10, one, 0, 1.0f, one);   // 0x004d933a (CDisplay.h: the (..., float, float) overload selected, then re-typed to the caller's int last argument)
            }
            MovementSpeed = 0.0f;
            MovementSpeedHeading = 0.0f;
            break;
        }
        default:
            break;
        }

        StandingState = newStance;
        (g_pDisplay)->SetPlayerPitchType((EQPlayer*)((int)this)); // 0x004a2cdd
    }
}

#pragma optimize("y", on)
