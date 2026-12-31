
// 0x0050b408 EQPlayer_IWasHit
// Returns bool (MMOBUGS EQClasses.h:5607) through a bool local: returning its unsigned char local as bool made it 19 bytes
// longer. It calls EQPlayer_TriggerSpellEffect 0x0050b27c through a member-pointer union
// because that is a free __fastcall function (as a member, the build read 0 of 4).
#pragma optimize("y", on)

#include "EQPlayer.h"
#include "EQMisc.h"   // g_ControlledPositionChanged, g_SelfPositionChanged
#include "Packets.h"   // Action_Struct, message 0x4046
#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine
extern "C" char g_0x00799774;


void __fastcall EQPlayer_TriggerSpellEffect(EQPlayer* self, int edxDummy, Action_Struct* hitData);   // the definer's declaration (?EQPlayer_TriggerSpellEffect@@YIXPAUEQPlayer@@HPAUAction_Struct@@@Z, 0x0050b27c)
#include "EQ_Character.h"
#include "EQPMInfo.h"
// 0x0050b408
bool EQPlayer::IWasHit(Action_Struct* hit)   // 0x0050b408; message 0x4046
{
    EQ_Character *ci = CharInfo;
    bool zero = 0;

    if (hit->type == 0xe7) {
        union { void (__fastcall* f)(EQPlayer*, int, Action_Struct*); void (EQPlayer::*m)(Action_Struct*); } u;   // 0x0050b27c: the definer's fastcall free function (self in ECX, EDX unused), called with this in ECX as before
        u.f = &::EQPlayer_TriggerSpellEffect;   // 0x0050b27c
        (this->*u.m)(hit);
        if (ci == 0) goto done;
        if (!(hit->misc_info & 0x4)) goto done;
        ci->HitBySpell(hit); // 0x004c8492
        goto done;
    }

    if (!ci) goto done;

    {
        EQPlayer **spawnPtr = &ci->SpawnInfo;   // EQ_Character +0xD74: its EQPlayer
        EQPlayer *spawn = *spawnPtr;
        spawn->ActorInfo->Unknown18E = (char)zero;
        spawn = *spawnPtr;
        spawn->VisibilityState = zero;
        EQPlayer *sameSpawn = *spawnPtr;
        sameSpawn->IsSneaking = zero;
    }

    ci->RemovePCAffect((int)(ci->GetPCSpellAffect(0xc, (short*)(zero)))); // 0x004cb0d4 ; 0x004c69fe
    ci->RemovePCAffect((int)(ci->GetPCSpellAffect(0x1c, (short*)(zero)))); // 0x004cb0d4 ; 0x004c69fe
    ci->RemovePCAffect((int)(ci->GetPCSpellAffect(0x1d, (short*)(zero)))); // 0x004cb0d4 ; 0x004c69fe

    zero = 1;

    if (hit->force != 0.0f) {   // 0x005e6f4c
        MovementSpeedY += t3dFloatFastCosine(hit->hit_heading) * hit->force;   // 0x007f9990
        MovementSpeedX += t3dFloatFastSine(hit->hit_heading) * hit->force;   // 0x007f9994
        MovementSpeedZ += t3dFloatFastSine(hit->pushup_angle) * hit->force;   // 0x007f9994

        EQPlayer* self = g_pSelf;
        EQPlayer* controlled = g_pControlledPlayer;
        if ((int)this != (int)self) goto check_ctrl;
        if ((int)controlled != (int)self) {
            g_SelfPositionChanged = (char)zero;   // 0x00799775
            goto done;
        }
check_ctrl:
        if ((int)this == (int)controlled)
            g_ControlledPositionChanged = 1;   // 0x00799774
    }

done:
    return zero;
}
#pragma optimize("", on)
