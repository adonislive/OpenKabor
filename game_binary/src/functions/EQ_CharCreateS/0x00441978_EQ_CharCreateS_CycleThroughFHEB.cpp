class EQPlayer;
#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
// 0x00441978 EQ_CharCreateS_CycleThroughFHEB
// Mac (__ZN14EQ_CharCreateS16CycleThroughFHEBEii) and PPC (CycleThroughFHEB__14EQ_CharCreateSFii) name it, as the new UI's
// CFacePick::CycleThroughFHEB 0x0041a8d0; ours: processbutton. It steps one feature, or its colour, up or down between
// its minimum and maximum, retrying: type 1 face, 2 hair, 3 eyes (EyeColor2, copied to EyeColor1), 4 beard. Callers:
// ProcessButton 0x00441d1d, EQ_Main::ProcessButton 0x00471a6a.
// member function (ECX=this in EDI), 2 stack params (int buttonDirection, int isColorChange), RET 8

#include "EQPlayer.h"


#include "EQ_CharCreateS.h"
void EQ_CharCreateS::CycleThroughFHEB(int buttonDirection, int isColorChange)   // 0x00441978
{
    struct { unsigned char pad0; unsigned char fa; unsigned char rc; unsigned char mv; } pk;
    unsigned char &featureApplied = pk.fa;
    unsigned char &retryCount = pk.rc;
    unsigned char &minFeatureValue = pk.mv;
    unsigned char featureType;
    unsigned char maxFeatureValue;
    unsigned char* featureValuePtr;
    int savedMin;

    featureApplied = 0;
    minFeatureValue = 0;
    featureType = FeatureType;
    maxFeatureValue = 0x1d;

    switch (featureType) {
    case 2:
        if (g_pSelf->HasAttachedHair() == 0) // 0x0052049a
            return;
        if (g_pSelf->Race == RACE_ERUDITE) {
            if (isColorChange != 0)
                return;
            featureType = 1;
            isColorChange = 1;
            minFeatureValue = 0;
            maxFeatureValue = (g_pSelf->Gender == GENDER_MALE) ? 5 : 8;
        LAB_a85:
            featureValuePtr = &FaceVariant;
            goto LAB_af3;
        }
        if (isColorChange != 0) {
            maxFeatureValue = 0x17;
            featureValuePtr = &HairColor;
        } else {
            maxFeatureValue = (unsigned char)(g_pSelf->CanBeBald() + 2); // 0x00520929
            featureValuePtr = &HairStyle;
        }
        break;
    case 1:
        if (isColorChange != 0) {
            if (g_pSelf->Race != RACE_BARBARIAN)
                return;
            minFeatureValue = 0;
            maxFeatureValue = 8;
            featureValuePtr = &FaceVariant;
            goto LAB_af3;
        } else {
            featureValuePtr = &Face;
            int faceNumber = g_pSelf->GetBaseFaceNbr((unsigned int)Face, 0); // 0x005203e6
            *featureValuePtr = (unsigned char)faceNumber;
            minFeatureValue = 0;
            maxFeatureValue = 7;
        }
        break;
    case 3:
        if (isColorChange != 0)
            return;
        featureValuePtr = &EyeColor2;
        minFeatureValue = 1;
        maxFeatureValue = 0x14;
        break;
    case 4:
        {
            unsigned char beard = g_pSelf->HasAttachedBeard(); // 0x00520436
            BeardType = beard;
            if (beard == 2) {
                if (isColorChange != 0)
                    goto LAB_a05;
                featureType = 1;
                isColorChange = 1;
                minFeatureValue = 0;
                maxFeatureValue = (g_pSelf->Race == RACE_DWARF) ? 1 : 3;
                goto LAB_a85;
            }
            if (beard == 0)
                return;
            if (isColorChange != 0) {
            LAB_a05:
                maxFeatureValue = 0x17;
                featureValuePtr = &BeardColor;
            } else {
                featureValuePtr = &BeardStyle;
            }
            goto LAB_af3;
        }
    default:
        return;
    }
    goto LAB_af3;

LAB_af3:
    retryCount = 0;
    if (buttonDirection == 0) {
        if (*featureValuePtr == minFeatureValue)
            *featureValuePtr = maxFeatureValue;
        else
            *featureValuePtr = *featureValuePtr - 1;
        buttonDirection = *featureValuePtr;
        savedMin = minFeatureValue;
        while (buttonDirection >= savedMin) {
            if (buttonDirection > (int)maxFeatureValue)
                buttonDirection = maxFeatureValue;
            int res;
            if (isColorChange != 0) {
                res = ((g_pDisplay)->*(int (CDisplay::*)(EQPlayer*, unsigned char, unsigned char))&CDisplay::SetFHEB_Color)(g_pSelf, (unsigned char)buttonDirection, featureType);   // 0x004a0015 (re-typed: the caller's EQPlayer* / unsigned char arguments kept)
            } else {
                unsigned char idx;
                if (featureType == 1 && FaceVariant > 0)
                    idx = (unsigned char)(FaceVariant * 10 + buttonDirection);
                else
                    idx = (unsigned char)buttonDirection;
                res = g_pDisplay->SetFHEB(g_pSelf, idx, featureType); // 0x0049f915
            }
            if (res != 0) { featureApplied = 1; goto LAB_c87; }
            if (buttonDirection == savedMin) goto LAB_c87;
            buttonDirection--;
        }
        goto LAB_c87;
    } else {
        *featureValuePtr = *featureValuePtr + 1;
        if (*featureValuePtr > maxFeatureValue)
            *featureValuePtr = minFeatureValue;
        buttonDirection = *featureValuePtr;
        while (buttonDirection <= (int)maxFeatureValue) {
            if (isColorChange != 0) {
                int res = ((g_pDisplay)->*(int (CDisplay::*)(EQPlayer*, unsigned char, unsigned char))&CDisplay::SetFHEB_Color)(g_pSelf, (unsigned char)buttonDirection, featureType);   // 0x004a0015 (re-typed: the caller's EQPlayer* / unsigned char arguments kept)
                if (res != 0) { featureApplied = 1; goto LAB_c87; }
            } else {
                unsigned char idx;
                if (featureType == 1 && FaceVariant > 0)
                    idx = (unsigned char)(FaceVariant * 10 + buttonDirection);
                else
                    idx = (unsigned char)buttonDirection;
                int res = g_pDisplay->SetFHEB(g_pSelf, idx, featureType); // 0x0049f915
                if (res != 0) { featureApplied = 1; goto LAB_c87; }
                if (buttonDirection == (int)maxFeatureValue) {
                    if (featureType != 3) {
                        if (featureType == 2) {
                            if (g_pSelf->CanBeBald() != 0) goto LAB_c6f; // 0x00520929
                        } else {
                            if (featureType != 4 || g_pSelf->Race != RACE_DWARF) goto LAB_c6f;
                            if (g_pSelf->Gender != GENDER_MALE) goto LAB_c6f;
                        }
                    }
                    buttonDirection = (int)minFeatureValue - 1;
                    retryCount++;
                }
            }
        LAB_c6f:
            if (retryCount > 1) goto LAB_c87;
            buttonDirection++;
        }
        goto LAB_c87;
    }

LAB_c87:
    *featureValuePtr = (unsigned char)buttonDirection;
    if (featureType == 3) {
        EyeColor1 = EyeColor2;
    } else if (featureType == 1 && isColorChange != 0) {
        if (!featureApplied)
            *featureValuePtr = 0;
    } else if (featureApplied == 1) {
        if (featureType == 2) {
            ((g_pDisplay)->*(int (CDisplay::*)(EQPlayer*, unsigned char, unsigned char))&CDisplay::SetFHEB_Color)(g_pSelf, HairColor, 2);   // 0x004a0015 (re-typed: the caller's EQPlayer* / unsigned char arguments kept)
        } else {
            if (featureType != 4)
                return;
            ((g_pDisplay)->*(int (CDisplay::*)(EQPlayer*, unsigned char, unsigned char))&CDisplay::SetFHEB_Color)(g_pSelf, BeardColor, 4);   // 0x004a0015 (re-typed: the caller's EQPlayer* / unsigned char arguments kept)
        }
    } else {
        if (featureType == 2) {
            if (g_pSelf->CanBeBald() != 1) // 0x00520929
                return;
        } else {
            if (featureType != 4)
                return;
            if (g_pSelf->Race == RACE_DWARF)
                return;
        }
        *featureValuePtr = 0xff;
    }
}
