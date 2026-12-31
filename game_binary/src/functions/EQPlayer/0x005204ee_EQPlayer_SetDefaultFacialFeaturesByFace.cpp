#include "EQ_CharCreateS.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CFacePick.h"
// 0x005204ee EQPlayer_SetDefaultFacialFeaturesByFace
// The second argument stays int (Mac and MMOBUGS EQClasses.h:5711 unsigned char): the body keeps whole ints in its slot
// (GetAllowedHairColorIndexRange 0x00520863 writes through &forceUpdate), so as unsigned char it doesn't compile.

extern "C" unsigned char g_0x008092d8;  // is_new_ui
#include "EQMisc.h"

#include "EQPlayer.h"

struct ActorProto_5204ee {
    char pad_000[0x3b0];
    unsigned char HasFace;       // 0x3b0
};


#include "CDisplay.h"
#include "EQPMInfo.h"
void EQPlayer::SetDefaultFacialFeaturesByFace(int faceNumber, int forceUpdate, unsigned char randomize)   // 0x005204ee
{
    unsigned char newFace;
    int maxColor;

    if ((unsigned char)forceUpdate == 0 && EyeColor1 != 0xff)
        return;
    if (LegalPlayerRace(-1) == 0) // 0x0050bd9d
        return;

    EQPMInfo* actor = ActorInfo;
    if (actor == 0)
        return;
    ActorProto_5204ee* proto = (ActorProto_5204ee*)actor->Prototype;
    if (proto == 0)
        return;
    if (proto->HasFace == 0)
        return;

    newFace = Face;
    if (faceNumber < 0)
        faceNumber = GetBaseFaceNbr(-1, 0); // 0x005203e6
    else
        faceNumber = GetBaseFaceNbr(faceNumber, 0); // 0x005203e6

    if (Race == RACE_VAH_SHIR && faceNumber == 7)
        HairStyle = 0;
    else
        HairStyle = 0xff;
    HairColor = 0xff;
    BeardStyle = 0xff;
    BeardColor = 0xff;

    if (HasAttachedHair() == 1) { // 0x0052049a
        GetAllowedHairColorIndexRange(-1, &forceUpdate, &maxColor); // 0x00520863
        if (randomize != 0) {
            HairStyle = (unsigned char)(RandNbr() % 3);
            int mx = maxColor;
            int mn = forceUpdate;
            int hc = mn;
            if (mn < mx)
                hc = RandNbr() % (mx - mn + 1) + mn;
            HairColor = (unsigned char)hc;
        } else {
            HairStyle = 0;
            HairColor = (unsigned char)forceUpdate;
        }
    }

    if (randomize != 0) {
        unsigned char eye = (unsigned char)(RandNbr() % 9 + 1);
        newFace = (unsigned char)faceNumber;
        EyeColor1 = eye;
        EyeColor2 = eye;
        if (Race == RACE_BARBARIAN && RandNbr() % 100 + 1 < 0x1f)
            newFace = (unsigned char)(RandNbr() % 9) * 10 + (unsigned char)faceNumber;

        if (HasAttachedHair() == 1) { // 0x0052049a
            GetAllowedHairColorIndexRange(-1, &forceUpdate, &maxColor); // 0x00520863
            HairStyle = (unsigned char)(RandNbr() % 3);
            int mx = maxColor;
            int mn = forceUpdate;
            int hc = mn;
            if (mn < mx)
                hc = RandNbr() % (mx - mn + 1) + mn;
            HairColor = (unsigned char)hc;
        } else if (HasAttachedHair() == 2) { // 0x0052049a
            unsigned char cntb;
            int sel;
            if (Race == RACE_ERUDITE) {
                cntb = (Gender == GENDER_MALE) ? 5 : 8;
            } else {
                cntb = 5;
            }
            int cnt = cntb;
            if (cnt <= 0)
                sel = 0;
            else
                sel = RandNbr() % (cnt + 1);
            newFace = (char)sel * 10 + (unsigned char)faceNumber;
        }

        if (HasAttachedBeard() == 1) { // 0x00520436
            if (Race == RACE_DWARF) {
                BeardStyle = (unsigned char)(RandNbr() % 5);
            } else if (RandNbr() % 100 + 1 < 0x29) {
                BeardStyle = (unsigned char)(RandNbr() % 5);
            } else {
                BeardStyle = 0xff;
                BeardColor = 0xff;
                goto after;
            }
        } else if (HasAttachedBeard() == 2 && RandNbr() % 100 + 1 < 0x29) { // 0x00520436
            int sel;
            unsigned char cb = (Race == RACE_DWARF) ? 1 : 4;
            int cnt = cb;
            if (cnt <= 0)
                sel = 0;
            else
                sel = RandNbr() % (cnt + 1);
            newFace = (char)sel * 10 + (unsigned char)faceNumber;
        } else {
            goto after;
        }
    } else {
        if (Gender != GENDER_MALE || Race != RACE_DWARF)
            goto after;
        BeardStyle = 0;
    }
    BeardColor = HairColor;

after:
    if (Face != newFace)
        g_pDisplay->SwapFace((EQPlayer*)((int)this), newFace, Face); // 0x004a0e67
    if (randomize != 0) {
        if (g_bNewUI != 0) {
            g_pFacePick->SetFaceSelectionsFromPlayer(); // 0x0041a84c
        } else if (g_pCharCreateS != 0) {
            g_pCharCreateS->BeardStyle = BeardStyle;
            g_pCharCreateS->BeardColor = BeardColor;
            g_pCharCreateS->HairStyle = HairStyle;
            g_pCharCreateS->HairColor = HairColor;
            g_pCharCreateS->EyeColor1 = EyeColor1;
            g_pCharCreateS->EyeColor2 = EyeColor2;
        }
    }
}
