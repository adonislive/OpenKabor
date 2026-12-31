#include "EQPlayer.h"
// 0x0052d0e6 PrintConsiderAssessment

#include <string.h>  // strcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" unsigned char g_0x008092d8;  // chat-channel flag


#include "StringTable.h"
#include "EQ_PC.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

int WhatDeityAlliance(int deity);                         // 0x0050976e
extern "C" void  orderedStringExpansion(char* out, const char* fmt, char** params, int a, int b);  // 0x004f7ea2; orderedStringExpansion


#include "Packets.h"   // msgNpcReaction, message 0x4137

// 0x0052d0e6
int PrintConsiderAssessment(EQ_PC* charInfo, EQPlayer* target, msgNpcReaction* considerData)   // 0x0052d0e6; message 0x4137
{
    char  outputBuffer[512];
    char  attitudeBuffer[256];
    char  assessmentBuffer[256];
    char* nameParams[3];
    char  genderPronoun[16];
    int   levelDifference;
    short difficultyRating;

    int factionStanding = considerData->reaction;
    levelDifference = target->Level - charInfo->Level;
    if (target == 0) {
        return 0;
    }

    int g = target->Gender;
    switch (g) {
    case GENDER_MALE:  strcpy(genderPronoun, g_pStringTable->getString(STR_HE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
    case GENDER_FEMALE:  strcpy(genderPronoun, g_pStringTable->getString(STR_SHE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
    default: strcpy(genderPronoun, g_pStringTable->getString(STR_IT, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
    }

    if (target->Type == 0) factionStanding = 5;

    if (factionStanding == 1)      strcpy(attitudeBuffer, g_pStringTable->getString(STR_REGARDS_YOU_AS_AN_ALLY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 2) strcpy(attitudeBuffer, g_pStringTable->getString(STR_LOOKS_UPON_YOU_WARMLY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 3) strcpy(attitudeBuffer, g_pStringTable->getString(STR_KINDLY_CONSIDERS_YOU, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 4) strcpy(attitudeBuffer, g_pStringTable->getString(STR_JUDGES_YOU_AMIABLY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 5) strcpy(attitudeBuffer, g_pStringTable->getString(STR_REGARDS_YOU_INDIFFERENTLY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 6) strcpy(attitudeBuffer, g_pStringTable->getString(STR_SCOWLS_AT_YOU_READY_TO_ATTACK, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 7) strcpy(attitudeBuffer, g_pStringTable->getString(STR_GLARES_AT_YOU_THREATENINGLY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 8) strcpy(attitudeBuffer, g_pStringTable->getString(STR_GLOWERS_AT_YOU_DUBIOUSLY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    else if (factionStanding == 9) strcpy(attitudeBuffer, g_pStringTable->getString(STR_LOOKS_YOUR_WAY_APPREHENSIVELY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe

    if (considerData->server_type == 4) {
        if (target->NotOnSameDeity(g_pSelf, 0) != 0) { // 0x005097d2
            int pa = WhatDeityAlliance((short)g_pSelf->Deity);   // 0x0050976e
            int ta = WhatDeityAlliance((short)target->Deity);   // 0x0050976e
            if (pa == 2) {
                if (ta == 1) strcpy(attitudeBuffer, g_pStringTable->getString(STR_APPEARS_TO_HAVE_A_GOODLY_DEMEANOR, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else         strcpy(attitudeBuffer, g_pStringTable->getString(STR_APPEARS_TO_HAVE_AN_EVIL_DEMEANOR, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            } else if ((pa == 1 || pa == 3) && ta == 2) {
                strcpy(attitudeBuffer, g_pStringTable->getString(STR_LOOKS_YOUR_WAY_APPREHENSIVELY, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            } else {
                sprintf(attitudeBuffer, g_pStringTable->getString(STR_GLARES_AT_YOU_THREATENINGLY, 0));  // 0x007f9490; 0x005c5f6c; 0x00550efe
            }
        } else {
            sprintf(attitudeBuffer, g_pStringTable->getString(STR_REGARDS_YOU_AS_AN_ALLY, 0));  // 0x007f9490; 0x005c5f6c; 0x00550efe
        }
    }

    difficultyRating = 0x14;

    if (considerData->server_type == 1) {
        if (levelDifference < -4) difficultyRating = 2;
        else if (levelDifference < 0) difficultyRating = 0x14;
        else if (levelDifference == 0) difficultyRating = 0x14;
        else difficultyRating = (levelDifference < 5) ? 0x14 : 0xd;
    } else if (considerData->server_type == 2) {
        if (levelDifference < -8) difficultyRating = 2;
        else if (levelDifference < 0) difficultyRating = 0x14;
        else if (levelDifference == 0) difficultyRating = 0x14;
        else difficultyRating = (levelDifference < 9) ? 0x14 : 0xd;
    } else if (considerData->server_type == 4) {
        if (levelDifference < -5) difficultyRating = 2;
        else if (levelDifference < 0) difficultyRating = 0x14;
        else if (levelDifference == 0) difficultyRating = 0x14;
        else difficultyRating = (levelDifference < 6) ? 0x14 : 0xd;
    } else {
        difficultyRating = (short)considerData->level;
    }

    if (considerData->server_type != 0) {
            if (target->Level < 6 && charInfo->Level > 5)      difficultyRating = 2;
        else if (target->Level > 5 && charInfo->Level < 6) difficultyRating = 0xd;
        else if (target->Level < 6 && charInfo->Level < 6) difficultyRating = 2;
    }

    if (considerData->server_type != 0) {
        switch (difficultyRating) {
        case 2:    build_token_string_PARAM((char*)(assessmentBuffer), (int)(STR_WOULD_NOT_MAKE_A_WORTHY_OPPONENT), (char*)(genderPronoun), 0, 0, 0, 0, 0, 0, 0, 0); break;
        case 0xd:  strcpy(assessmentBuffer, g_pStringTable->getString(STR_WHAT_WOULD_YOU_LIKE_YOUR_TOMBSTONE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
        case 0x14: build_token_string_PARAM((char*)(assessmentBuffer), (int)(STR_WOULD_MAKE_QUITE_A_FORMIDABLE_OPPONENT), (char*)(genderPronoun), 0, 0, 0, 0, 0, 0, 0, 0); break;
        }
    } else {

        if (charInfo->Level < 0xf) {
            switch (difficultyRating) {
            case 2:    strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_A_REASONABLY_SAFE_OPPONENT, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 4:
                if (levelDifference < -3 || charInfo->Level < 7) strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_YOU_WOULD_HAVE_THE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else                                strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_KIND_OF_RISKY_BUT_YOU, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                break;
            case 0xd:  strcpy(assessmentBuffer, g_pStringTable->getString(STR_WHAT_WOULD_YOU_LIKE_YOUR_TOMBSTONE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0xf:  strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_QUITE_A_GAMBLE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0x12: strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_YOU_WOULD_HAVE_THE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0x14:
                if (charInfo->Level < 8) strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_AN_EVEN_FIGHT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else        strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_KIND_OF_RISKY_YOU_MIGHT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                break;
            }
        } else if (charInfo->Level < 0x19) {
            switch (difficultyRating) {
            case 2:
                if (levelDifference < -5) strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_A_REASONABLY_SAFE_OPPONENT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else                      strcpy(assessmentBuffer, g_pStringTable->getString(STR_YOU_WOULD_PROBABLY_WIN_THIS_FIGHT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                break;
            case 4:
                if (levelDifference > -3) strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_KIND_OF_DANGEROUS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else                      strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_QUITE_RISKY_BUT_MIGHT_BE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                break;
            case 0xd:  strcpy(assessmentBuffer, g_pStringTable->getString(STR_WHAT_WOULD_YOU_LIKE_YOUR_TOMBSTONE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0xf:  strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_QUITE_A_GAMBLE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0x12: strcpy(assessmentBuffer, g_pStringTable->getString(STR_YOU_WOULD_PROBABLY_WIN_THIS_FIGHT, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0x14: build_token_string_PARAM((char*)(assessmentBuffer), (int)(STR_APPEARS_TO_BE_QUITE_FORMIDABLE), (char*)(genderPronoun), 0, 0, 0, 0, 0, 0, 0, 0); break;
            }
        } else {
            switch (difficultyRating) {
            case 2:
                if (levelDifference < -10) strcpy(assessmentBuffer, g_pStringTable->getString(STR_YOU_COULD_PROBABLY_WIN_THIS_FIGHT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                else                       strcpy(assessmentBuffer, g_pStringTable->getString(STR_THIS_CREATURE_COULD_POSE_PROBLEMS_YOU, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                break;
            case 4:    build_token_string_PARAM((char*)(assessmentBuffer), (int)(STR_APPEARS_TO_BE_QUITE_FORMIDABLE), (char*)(genderPronoun), 0, 0, 0, 0, 0, 0, 0, 0); break;
            case 0xd:  strcpy(assessmentBuffer, g_pStringTable->getString(STR_WHAT_WOULD_YOU_LIKE_YOUR_TOMBSTONE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0xf:  build_token_string_PARAM((char*)(assessmentBuffer), (int)(STR_LOOKS_LIKE_WOULD_WIPE_THE_FLOOR), (char*)(genderPronoun), 0, 0, 0, 0, 0, 0, 0, 0); break;
            case 0x12: strcpy(assessmentBuffer, g_pStringTable->getString(STR_YOU_WOULD_PROBABLY_WIN_THIS_FIGHT, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            case 0x14: strcpy(assessmentBuffer, g_pStringTable->getString(STR_LOOKS_LIKE_QUITE_A_GAMBLE, 0)); break;  // 0x007f9490; 0x005c63c0; 0x00550efe
            }
        }
    }

    nameParams[0] = g_pEverQuest->stripName(target->Name); // 0x00537e4b
    nameParams[1] = attitudeBuffer;
    nameParams[2] = assessmentBuffer;
    orderedStringExpansion(outputBuffer, g_pStringTable->getString(STR_CONSIDER_MESSAGE_FORMAT, 0), nameParams, -1, 0); // 0x004f7ea2; 0x007f9490; 0x00550efe

    if (g_bNewUI != 0 && difficultyRating == 0x14) difficultyRating = 0xa;
    g_pEverQuest->dsp_chat(outputBuffer, difficultyRating, 1); // 0x00537f99
    return 1;
}












