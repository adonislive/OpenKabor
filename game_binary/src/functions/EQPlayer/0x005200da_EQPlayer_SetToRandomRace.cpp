#include <string.h>  // strcat (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include "EQMisc.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#define GDISP Gender=(unsigned char)dg; if(dg==1) { Gender=GENDER_NEUTER; goto L32a; } goto L305;
void EQPlayer::SetToRandomRace()   // 0x005200da
{
    int dg = 2;
    int randVal = RandNbr();
    int raceIndex = randVal % 46 + 1;
    int k = raceIndex - 13;
    switch (k) {
    case 0: Race = RACE_IKSAR; goto L115;
    case 1: Race = RACE_VAH_SHIR;
L115:
        Height = -1.0f;
        goto L30a;
    case 2: Race = RACE_SPECTRE; goto Lm2;
    case 3: Race = RACE_ELEMENTAL; goto Lm2;
    case 4: Race = RACE_WOLF; goto Lm2;
    case 5: Race = RACE_BEAR; goto Lm2;
    case 6: Race = RACE_ALLIGATOR; goto Lm2;
    case 7: Race = RACE_DRAKE; goto Lm2;
    case 8: Race = RACE_SKELETON; goto Lm2;
    case 9: Race = RACE_AKHEVA; goto Lz;
    case 10: Race = RACE_FUNGAL_FIEND; goto Lm2;
    case 11: Race = RACE_GALORIAN; goto Lm2;
    case 12: Race = RACE_GRIMLING; goto L319;
    case 13: Race = RACE_KAHLI_SHAH; goto Lm2;
    case 14: Race = RACE_LIGHTCRAWLER; goto Lm2;
    case 15: Race = RACE_NETHERBIAN; goto Lm2;
    case 16: Race = RACE_OWLBEAR; goto Lm2;
    case 17: Race = RACE_RECUSO; goto Lz;
    case 18: Race = RACE_RHINO_BEETLE; goto Lm2;
    case 19: Race = RACE_ROCKHOPPER; goto Lm2;
    case 20: Race = RACE_SCARLET_CHEETAH; goto Lm2;
    case 21: Race = RACE_SHADE; goto L30a;
    case 22: Race = RACE_SHIKNAR; goto Lm2;
    case 23: Race = RACE_SHISSAR; goto Lm2;
    case 24: Race = RACE_SHRIEKER; goto Lm2;
    case 25: Race = RACE_SONIC_WOLF; goto Lm2;
    case 26: Race = RACE_MUTANT_HUMANOID; goto Lm2;
    case 27: Race = RACE_STONEGRABBER; goto Lm2;
    case 28: Race = RACE_SUNFLOWER; goto Lm2;
    case 29: Race = RACE_TEGI; goto Lm2;
    case 30: Race = RACE_THOUGHT_HORROR; goto Lm2;
    case 31: Race = RACE_UNDERBULK; goto Lm2;
    case 32: Race = RACE_VAMPYRE;
Lz:
        dg = 0; goto Lm2;
    case 33: Race = RACE_ZELNIAK; goto Lm2;
    default:
        Height = -1.0f;
        if (raceIndex < 13) { Race = (short)raceIndex; goto L30a; }
        if (raceIndex >= 13) { Race = RACE_HUMAN; goto L30a; }
    }
Lm2:
    GDISP
L305:
    if (dg == 3) goto L30a;
L314:
    if (dg != 4) goto L32a;
L319:
    Gender = (unsigned char)(RandNbr() % 3);
    goto L32a;
L30a:
    Gender = (unsigned char)(RandNbr() % 2);
L32a:
    { char *ad = ActorInfo->ActorDef; GetActorTag(ad);
      strcat(ActorInfo->ActorDef, (char *)"_ACTORDEF"); SetHeights(); }  // 0x005c63d0; 0x005fc574
}
