#include "EqSoundManager.h"
#include "EQ_PC.h"
#pragma optimize("s", on)
#include "EQPlayer.h"
#include "CDisplay.h"
#include "EQ_Character.h"
#include "EQPMInfo.h"
void EQPlayer::headEnvironmentChange(unsigned char ne)   // 0x0050bcac
{
    unsigned char oe = ActorInfo->HeadEnvironment;
    if (oe == ne) return;
    int sc = 0xa1;
    if (oe != 5) {
        if (oe != 6) {
            if (oe != 7) {
                if (oe <= 7) {
                } else if (oe <= 0xa) {
                    goto ws_sc;
                }
                goto dold;
            }
            g_pEqSoundManager->WaveStop(0xa0); // 0x004d5228
            goto dold;
        }
ws_sc:  g_pEqSoundManager->WaveStop(sc); // 0x004d5228
        goto dold;
    }
    g_pEqSoundManager->WaveStop(sc); // 0x004d5228
    g_pDisplay->SetGenericEnvironment(); // 0x004aa8ea
dold:
    ActorInfo->HeadEnvironment = ne;
    int soundId = -1;
    if (ne != 5) {
        if (ne != 6) {
            if (ne != 7) {
                if (ne <= 7) {
                } else if (ne <= 0xa) {
                    soundId = sc;
                }
                goto dnew;
            }
            soundId = 0xa0;
            goto dnew;
        }
        soundId = sc;
        goto dnew;
    }
    // case 5: set soundId BEFORE the call
    soundId = sc;
    g_pDisplay->SetSpecialEnvironment(0x16); // 0x004aa8cd
dnew:
    { int a = (int)ActorInfo; int z = 0;
      if (a != z && (int)((EQPMInfo*)a)->Rider != z) {
          EQ_PC* ci = g_pCharInfo;
          if ((int)ci != z) { int af = (int)(ci->GetPCSpellAffect(0x71, (short*)(z))); // 0x004c69fe
              g_pCharInfo->RemovePCAffect(af); } } // 0x004cb0d4
      if ((short)soundId != (short)-1)
          g_pEqSoundManager->WavePlay((int)(short)soundId, (void*)(z)); } // 0x004d518b
}
#pragma optimize("", on)
