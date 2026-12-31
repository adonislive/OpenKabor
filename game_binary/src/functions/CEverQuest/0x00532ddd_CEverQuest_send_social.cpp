#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
#include <string.h>  // _stricmp, strcat, strcpy, strlen (the real C runtime header)
#include <ctype.h>  // isdigit (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x00532ddd CEverQuest::send_social (a switch of 176 cases)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" EQPlayer* GetPlayerFromPartialName(char*);                       // 0x0050820e
int __cdecl find_utf8_character_start(char* p);   // find_utf8_character_start -- the definer's C++ declaration (was extern "C" char* (char*)) // 0x00556047
int __cdecl UTF8_isalpha(char* str, int* charSize);   // the definer's C++ declaration // 0x005560ff
extern "C" void send_message(int*, int, void*, int, int); // 0x0054e51a; send_message


#include "StringTable.h"





struct SocialPkt_ss {   // message 0x4015: Packets.h's idText with room for the text (idText's text is variable-length)
    short id;
    char text[1026];
};


#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::send_social(short socialId, char* target, char* text)   // 0x00532ddd
{
    int anim;
    char bufC[8];
    char buf4C[64];
    char buf54[8];
    char buf94[64];
    char buf9C[8];
    char selfMsg[128];
    char buf128[8];
    char buf130[8];
    char buf138[8];
    char finalMsg[512];
    Animation_Struct apkt;   // message 0x40A1
    SocialPkt_ss spkt;
    char* p;

    short len = (short)strlen(target);  // 0x005c69d0
    anim = -1;
    if (g_ChatDisabled != 0) {   // 0x007985f1
        return;
    }
    if (len > 0 && _stricmp(target, g_pStringTable->getString(STR_SAY_SOCIAL, 0)) != 0) {  // 0x007f9490; 0x005ca3d0; 0x00550efe
        target = (char*)GetPlayerFromPartialName(target);   // 0x0050820e
        if (target == 0) {
            dsp_chat(g_pStringTable->getString(STR_I_DONT_SEE_ANYONE_BY_THAT_NAME_NOT_FOUND, 0)); // 0x007f9490; 0x00550efe
            return;
        }
    } else {
        target = (char*)g_pTarget;
    }
    if (target == (char*)g_pSelf) {
        target = 0;
    }
    buf4C[0] = 0;
    switch (g_pSelf->Gender) {
    case GENDER_MALE:
        strcpy(buf54, g_pStringTable->getString(STR_HE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        strcpy(buf9C, g_pStringTable->getString(STR_HIM, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        strcpy(bufC, g_pStringTable->getString(STR_HIS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        break;
    case GENDER_FEMALE:
        strcpy(buf54, g_pStringTable->getString(STR_SHE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        strcpy(buf9C, g_pStringTable->getString(STR_HER_OBJECT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        strcpy(bufC, g_pStringTable->getString(STR_HER_POSSESSIVE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        break;
    default:
        strcpy(buf54, g_pStringTable->getString(STR_IT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        strcpy(buf9C, g_pStringTable->getString(STR_IT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        strcpy(bufC, g_pStringTable->getString(STR_ITS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        break;
    }
    if (target != 0) {
        if (g_pDisplay->PlayerDistance(g_pSelf, (EQPlayer*)target, 0.0f) > 60.0f) { // 0x004b1f80; 0x005e7810
            dsp_chat(g_pStringTable->getString(STR_I_DONT_SEE_ANYONE_BY_THAT_NAME_TOO_FAR, 0)); // 0x007f9490; 0x00550efe
            return;
        }
        strcpy(buf94, (char*)(stripName(((EQPlayer*)target)->Name)));  // 0x005c63c0
        switch (((EQPlayer*)target)->Gender) {
        case GENDER_MALE:
            strcpy(buf130, g_pStringTable->getString(STR_HE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcpy(buf128, g_pStringTable->getString(STR_HIM, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcpy(buf138, g_pStringTable->getString(STR_HIS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            break;
        case GENDER_FEMALE:
            strcpy(buf130, g_pStringTable->getString(STR_SHE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcpy(buf128, g_pStringTable->getString(STR_HER_OBJECT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcpy(buf138, g_pStringTable->getString(STR_HER_POSSESSIVE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            break;
        default:
            strcpy(buf130, g_pStringTable->getString(STR_IT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcpy(buf128, g_pStringTable->getString(STR_IT, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcpy(buf138, g_pStringTable->getString(STR_ITS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
            break;
        }
    }
    selfMsg[0] = 0;
    finalMsg[0] = 0;
    switch (socialId) {   // SWITCH1
    case 0:
        anim = 77;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SMILES), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BEAM_SMILE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 1:
        anim = 28;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_FROWNS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_FROWNS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        anim = 63;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LAUGHS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LAUGHS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 3:
        anim = 28;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_CRIES), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CRIES_OVER), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 4:
        anim = 54;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_CHUCKLES), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CHUCKLES_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 5:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_HUGS_SELF), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_HUGS), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 6:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_POKES_SELF), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_POKES), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 7:
        anim = 70;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BOWS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BOWS_BEFORE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 8:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BOUNCES_WITH_EXCITEMENT), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BOUNCES_AROUND), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 9:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_PANICS_AND_SCREAMS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PANICS_AT_THE_SIGHT_OF), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 10:
        anim = 48;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_NODS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_NODS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 11:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_ROLLS_ON_THE_FLOOR_LAUGHING), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_ROLLS_ON_THE_FLOOR_LAUGHING_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 12:
        anim = 29;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_WAVES), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WAVES_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 13:
        anim = 27;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_CHEERS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CHEERS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 14:
        anim = 30;
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_MAKES_A_RUDE_GESTURE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_MAKES_A_RUDE_GESTURE_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 15:
        anim = 48;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_AGREES_WITH), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_AGREES_WITH_EVERYONE_AROUND), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 16:
        anim = 49;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GASPS_AT_IN_AMAZEMENT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_IS_AMAZED), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 17:
        anim = 50;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_APOLOGIZES_TO_WHOLE_HEARTEDLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_APOLOGIZES_TO_EVERYONE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 18:
        anim = 51;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_APPLAUDS_S_PERFORMANCE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_GIVES_A_ROUND_OF_APPLAUSE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 19:
        anim = 50;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PLEADS_WITH_DESPERATELY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_PLEADS_WITH_EVERYONE_AROUND), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 20:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BITES_ON_THE_LEG), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_AROUND_FOR_SOMEONE_TO_BITE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 21:
        anim = 52;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BLEEDS_ALL_OVER), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BLEEDS_QUIETLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 22:
        anim = 59;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BLINKS_AT_IN_DISBELIEF), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BLINKS_IN_DISBELIEF), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 23:
        anim = 53;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BLUSHES_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BLUSHES_PROFUSELY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 24:
        anim = 49;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BOGGLES_AT_SHAKING_HEAD_AND_LOOKING), (char*)(buf4C), (char*)(buf94), (char*)(bufC), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BOGGLES_SHAKING_HEAD_AND_LOOKING_CONFUSED), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 25:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BONKS_ON_THE_HEAD), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_AROUND_FOR_SOMEONE_TO_BONK), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 26:
        anim = 31;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_INFORMS_THAT_IS_BORED), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_INFORMS_EVERYONE_THAT_IS_BORED), (char*)(buf4C), (char*)(buf54), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 27:
        anim = 29;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LETS_KNOW_THAT_WILL_BE_RIGHT), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_ANNOUNCES_THAT_WILL_BE_RIGHT_BACK), (char*)(buf4C), (char*)(buf54), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 28:
        anim = 55;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BURPS_LOUDLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BURPS_LOUDLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 29:
        anim = 29;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WAVES_GOODBYE_TO), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_WAVES_GOODBYE_TO_EVERYONE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 30:
        anim = 54;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CACKLES_GLEEFULLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_CACKLES_GLEEFULLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 31:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_TRIES_TO_CALM_DOWN), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_PEACEFUL_AND_CALM), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 32:
        anim = 51;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CLAPS_HAPPILY_FOR_HURRAY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_CLAPS_HANDS_TOGETHER_HURRAY), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 33:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_COMFORTS), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_NEEDS_TO_BE_COMFORTED), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 34:
        anim = 27;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CONGRATULATES_ON_A_JOB_WELL_DONE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_CONGRATULATES_THOSE_AROUND_ON_A_JOB), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 35:
        anim = 55;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_COUGHS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_COUGHS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 36:
        anim = 56;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CRINGES_AWAY_FROM), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_CRINGES), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 37:
        anim = 57;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOOKS_AT_CURIOUSLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_AROUND_CURIOUSLY), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 38:
        anim = 58;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GRABS_HOLD_OF_AND_BEGINS_TO), (char*)(buf4C), (char*)(buf94), (char*)(buf128), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_STANDS_ON_TIP_TOES_AND_DOES), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 39:
        anim = 61;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_DROOLS_ALL_OVER), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_DROOLS_SOMETHING_MUST_HAVE_EXCITED), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 40:
        anim = 56;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_DUCKS_BEHIND), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_DUCKS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 41:
        anim = 60;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_RAISES_AN_EYEBROW_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_RAISES_AN_EYEBROW_INQUIRINGLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 42:
        anim = 49;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GASPS_AT_IN_ASTONISHMENT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_GASPS_IN_ASTONISHMENT), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 43:
        anim = 54;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GIGGLES_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_GIGGLES), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 44:
        anim = 60;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_TURNS_AN_ICY_GLARE_UPON), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_GLARES_AT_NOTHING_IN_PARTICULAR), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 45:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GRINS_EVILLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_GRINS_EVILLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 46:
        anim = 28;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GROANS_AT_THE_SIGHT_OF), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_GROANS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 47:
        anim = 50;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GROVELS_BEFORE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_GROVELS_PITIFULLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 48:
        anim = 27;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_IS_VERY_HAPPY_WITH), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_IS_SO_HAPPY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 49:
        anim = 52;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LETS_KNOW_THAT_NEEDS_FOOD_BADLY), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_NEEDS_FOOD_BADLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 50:
        anim = 29;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_INTRODUCES_TO_YOU), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_INTRODUCES_SELF_HI_THERE), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 51:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LETS_KNOW_THAT_WAS_JUST_KIDDING), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_WAS_JUST_KIDDING), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 52:
        anim = 62;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_KNEELS_BEFORE_IN_HUMILITY_AND_REVERENCE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_KNEELS_DOWN), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 53:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_INFORMS_THAT_IS_COMPLETELY_LOST), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_COMPLETELY_LOST), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 54:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_MASSAGES_S_SHOULDERS), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_AROUND_FOR_SOMEONE_TO_MASSAGE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 55:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_MOANS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BEGINS_TO_MOAN), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 56:
        anim = 28;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOWERS_HEAD_AND_MOURNS_THE_LOSS_OF), (char*)(buf4C), (char*)(bufC), (char*)(buf94), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOWERS_HEAD_AND_MOURNS_THE_LOSS_OF_THE), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 57:
        anim = 61;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PEERS_AT_LOOKING_UP_AND_DOWN), (char*)(buf4C), (char*)(buf94), (char*)(buf128), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_PEERS_AROUND_INTENTLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 58:
        anim = 64;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_POINTS_AT_YEAH_YOU), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_POINTS_STRAIGHT_AHEAD), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 59:
        anim = 65;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PONDERS_WHAT_IS_GOING_ON_WITH), (char*)(buf4C), (char*)(buf94), (char*)(buf128), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_PONDERS_THE_MATTERS_AT_HAND), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 60:
        anim = 57;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOOKS_AT_COMPLETELY_PUZZLED), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_COMPLETELY_PUZZLED), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 61:
        anim = 66;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOOKS_AT_AND_RAISES_HAND), (char*)(buf4C), (char*)(buf94), (char*)(bufC), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_RAISES_HAND), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 62:
        anim = 66;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_ASKS_IF_IS_READY), (char*)(buf4C), (char*)(buf94), (char*)(buf130), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LETS_EVERYONE_KNOW_THAT_IS_READY), (char*)(buf4C), (char*)(buf54), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 63:
        anim = 27;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_EMITS_A_LOW_RUMBLE_AND_THEN_ROARS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_EMITS_A_LOW_RUMBLE_AND_THEN_ROARS_LIKE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 64:
        anim = 67;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SNAPS_TO_ATTENTION_AND_SALUTES_CRISPLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SALUTES_THE_GODS_IN_PURE_ADMIRATION), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 65:
        anim = 68;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SHIVERS_AT_THE_THOUGHT_OF_MESSING), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SHIVERS_BRRRRRR), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 66:
        anim = 65;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SHRUGS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SHRUGS_UNKNOWINGLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 67:
        anim = 28;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SIGHS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SIGHS_CLEARLY_DISAPPOINTED), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 68:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SMIRKS_MISCHIEVIOUSLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SMIRKS_MISCHIEVIOUSLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 69:
        anim = 60;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SNARLS_MEANLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BARES_TEETH_IN_A_TERRIBLE_SNARL), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 70:
        anim = 54;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SNICKERS_SOFTLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SNICKERS_SOFTLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 71:
        anim = 57;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_STARES_DREAMILY_AT_COMPLETELY_LOST_IN), (char*)(buf4C), (char*)(buf94), (char*)(buf138), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_STARES_AT_THE_GROUND), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 72:
        anim = 69;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_TAPS_FOOT_AS_LOOKS_AT_IMPATIENTLY), (char*)(buf4C), (char*)(bufC), (char*)(buf54), (char*)(buf94), 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_TAPS_FOOT_IMPATIENTLY), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 73:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_TEASES_MERCILESSLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_LOOKS_ABOUT_FOR_SOMEONE_TO_TEASE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 74:
        anim = 70;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_THANKS_HEARTILY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_THANKS_EVERYONE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 75:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LETS_KNOW_THAT_NEEDS_DRINK_BADLY), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_NEEDS_DRINK_BADLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 76:
        anim = 59;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_VETOS_S_IDEA), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_VETOS_THE_IDEA), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 77:
        anim = 29;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WELCOMES_WARMLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_WELCOMES_EVERYONE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 78:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WHINES_PITIFULLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_WHINES_PITIFULLY), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 79:
        anim = 61;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WHISTLES_AT_APPRECIATIVELY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_WHISTLES_A_LITTLE_TUNE), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 80:
        anim = 31;
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YAWNS_RUDELY_IN_S_FACE_WHEW), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_OPENS_MOUTH_WIDE_AND_YAWNS), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 81:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_SMACKS_SELF_ON_THE_FOREHEAD), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SMACKS), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 82:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_PATS_SELF_ON_THE_BACK), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PATS_ON_THE_BACK), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 83:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_NUDGES), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 84:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_FIDGETS), (char*)(buf4C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 87:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_FLEXES_MUSCLES_PROUDLY), (char*)(buf4C), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_FLEXES_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 85:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_PURRS_TO_SELF), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PURRS_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 86:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_BLOWS_A_KISS_INTO_THE_AIR), (char*)(buf4C), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_KISSES_ON_THE_CHEEK), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        break;
    default:
        return;
    }
    if (g_pSelf->MovementSpeed != 0.0f || g_pSelf->StandingState != 0x64) {   // 0x005e6f4c
        anim = -1;
    }
    if ((unsigned int)strlen(text) > 1) {  // 0x005c69d0
        sprintf(finalMsg, "%s %s.", buf4C, text);  // 0x005c5f6c; 0x006128d4
    } else if (target == 0 && selfMsg[0] != 0) {
        sprintf(finalMsg, "%s %s", buf4C, selfMsg);  // 0x005c5f6c; 0x005fc4c4
    }
    if (finalMsg[0] != 0) {
        p = ((char* (__cdecl*)(char*))find_utf8_character_start)(&finalMsg[(short)strlen(finalMsg) - 1]);   // 0x00556047 (called in this file's own form) // 0x005c69d0
        if (UTF8_isalpha(p, 0) != 0 || isdigit((unsigned char)*p) != 0) {   // 0x005560ff; 0x005c85a4
            strcat(finalMsg, ".");  // 0x005c63d0; 0x005fbb68 "."
        }
        DoPercentConvert(finalMsg, 1);
        spkt.id = -1;
        strcpy(spkt.text, finalMsg);  // 0x005c63c0
        send_message(&g_world, OP_Emote, &spkt, 0x402, 1);   // 0x0054e51a
    }
    if (anim != -1) {
        apkt.spawnid = g_pSelf->SpawnId;
        apkt.action = anim;
        apkt.anim_speed = 1.0f;
        send_message(&g_world, OP_Animation, &apkt, sizeof(apkt), 1);   // 0x0054e51a
    }
    selfMsg[0] = 0;
    finalMsg[0] = 0;
    strcpy(buf4C, g_pStringTable->getString(STR_YOU_SOCIAL_CAPITAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(buf54, g_pStringTable->getString(STR_YOU_SOCIAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(buf9C, g_pStringTable->getString(STR_YOU_SOCIAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(bufC, g_pStringTable->getString(STR_YOUR, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
    switch (socialId) {   // SWITCH2
    case 0:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SMILE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_BEAM_A_SMILE_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 1:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_FROWN), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_FROWN_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LAUGH), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_LAUGH_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 3:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_CRY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_CRY_OVER), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 4:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_CHUCKLE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_CHUCKLE_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 5:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_HUG_YOURSELF), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_HUG), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 6:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_POKE_YOURSELF), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_POKE), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 7:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BOW), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_BOW_BEFORE), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 8:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BOUNCE_WITH_EXCITEMENT), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_BOUNCE_AROUND), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 9:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_PANIC_AND_SCREAM), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_PANIC_AT_THE_SIGHT_OF), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 10:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_NOD), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_NOD_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 11:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_ROLL_ON_THE_FLOOR_LAUGHING), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_ROLL_ON_THE_FLOOR_LAUGHING_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 12:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_WAVE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_WAVE_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 13:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_CHEER), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_CHEER_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 14:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_MAKE_A_RUDE_GESTURE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_MAKE_A_RUDE_GESTURE_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 15:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_AGREE_WITH), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_AGREE_WITH_EVERYONE_AROUND_YOU), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 16:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GASP_AT_IN_AMAZEMENT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_ARE_AMAZED), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 17:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_APOLOGIZE_TO_WHOLE_HEARTEDLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_APOLOGIZE_TO_EVERYONE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 18:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_APPLAUD_S_PERFORMANCE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_GIVE_A_ROUND_OF_APPLAUSE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 19:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PLEAD_WITH_DESPERATELY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_PLEAD_WITH_EVERYONE_AROUND_YOU), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 20:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BITE_ON_THE_LEG), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_AROUND_FOR_SOMEONE_TO_BITE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 21:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_BLEED_ALL_OVER), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BLEED_QUIETLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 22:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BLINK_AT_IN_DISBELIEF), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BLINK_IN_DISBELIEF), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 23:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_BLUSH_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BLUSH_PROFUSELY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 24:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BOGGLE_AT_SHAKING_HEAD_AND_LOOKING), (char*)(buf4C), (char*)(buf94), (char*)(bufC), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BOGGLE_SHAKING_HEAD_AND_LOOKING), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 25:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_BONK_ON_THE_HEAD), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_AROUND_FOR_SOMEONE_TO_BONK), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 26:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_INFORM_THAT_ARE_BORED), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_INFORM_EVERYONE_THAT_ARE_BORED), (char*)(buf54), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 27:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LET_KNOW_THAT_WILL_BE_RIGHT), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_ANNOUNCE_THAT_WILL_BE_RIGHT), (char*)(buf54), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 28:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_BURP_LOUDLY_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BURP_LOUDLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 29:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_WAVE_GOODBYE_TO), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_WAVE_GOODBYE_TO_EVERYONE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 30:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_CACKLE_GLEEFULLY_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_CACKLE_GLEEFULLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 31:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_TRY_TO_CALM_DOWN), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_PEACEFUL_AND_CALM), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 32:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CLAP_HAPPILY_FOR_HURRAY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_CLAP_HANDS_TOGETHER_HURRAY), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 33:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_COMFORT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_NEED_TO_BE_COMFORTED), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 34:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_CONGRATULATE_ON_A_JOB_WELL_DONE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_CONGRATULATE_THOSE_AROUND_ON_A), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 35:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_COUGH_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_COUGH), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 36:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_CRINGE_AWAY_FROM), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_CRINGE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 37:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOOK_AT_CURIOUSLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_AROUND_CURIOUSLY), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 38:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GRAB_HOLD_OF_AND_BEGIN_TO), (char*)(buf4C), (char*)(buf94), (char*)(buf128), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_STAND_ON_TIP_TOES_AND), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 39:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_DROOL_ALL_OVER), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_DROOL_SOMETHING_MUST_HAVE_EXCITED), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 40:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_DUCK_BEHIND), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_DUCK), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 41:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_RAISE_AN_EYEBROW_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_RAISE_AN_EYEBROW_INQUIRINGLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 42:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_GASP_AT_IN_ASTONISHMENT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_GASP_IN_ASTONISHMENT), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 43:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_GIGGLE_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_GIGGLE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 44:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_TURN_AN_ICY_GLARE_UPON), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_GLARE_AT_NOTHING_IN_PARTICULAR), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 45:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_GRIN_EVILLY_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_GRIN_EVILLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 46:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_GROAN_AT_THE_SIGHT_OF), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_GROAN), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 47:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_GROVEL_BEFORE), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_GROVEL_PITIFULLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 48:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_ARE_VERY_HAPPY_WITH), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_ARE_SO_HAPPY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 49:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LET_KNOW_THAT_NEED_FOOD_BADLY), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_NEED_FOOD_BADLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 50:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_INTRODUCE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_INTRODUCE_SELF_HI_THERE), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 51:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LET_KNOW_THAT_WERE_JUST_KIDDING), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_WERE_JUST_KIDDING), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 52:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_KNEEL_BEFORE_IN_HUMILITY_AND_REVERENCE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_KNEEL_DOWN), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 53:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_INFORM_THAT_ARE_COMPLETELY_LOST), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_COMPLETELY_LOST), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 54:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_MASSAGE_S_SHOULDERS), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_AROUND_FOR_SOMEONE_TO_MASSAGE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 55:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_MOAN_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BEGIN_TO_MOAN), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 56:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOWER_HEAD_AND_MOURN_THE_LOSS), (char*)(buf4C), (char*)(bufC), (char*)(buf94), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOWER_HEAD_AND_MOURN_THE), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 57:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PEER_AT_LOOKING_UP_AND_DOWN), (char*)(buf4C), (char*)(buf94), (char*)(buf128), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_PEER_AROUND_INTENTLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 58:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_POINT_AT_YEAH_YOU), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_POINT_STRAIGHT_AHEAD), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 59:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_PONDER_WHAT_IS_GOING_ON_WITH), (char*)(buf4C), (char*)(buf94), (char*)(buf128), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_PONDER_THE_MATTERS_AT_HAND), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 60:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOOK_AT_COMPLETELY_PUZZLED), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_COMPLETELY_PUZZLED), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 61:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LOOK_AT_AND_RAISE_HAND), (char*)(buf4C), (char*)(buf94), (char*)(bufC), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_RAISE_HAND), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 62:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_ASK_IF_IS_READY), (char*)(buf4C), (char*)(buf94), (char*)(buf130), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LET_EVERYONE_KNOW_THAT_ARE), (char*)(buf54), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 63:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_EMIT_A_LOW_RUMBLE_AND_THEN_ROAR_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_EMIT_A_LOW_RUMBLE_AND_THEN_ROAR_LIKE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 64:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SNAP_TO_ATTENTION_AND_SALUTE_CRISPLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SALUTE_THE_GODS_IN_PURE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 65:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SHIVER_AT_THE_THOUGHT_OF_MESSING), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SHIVER_BRRRRRR), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 66:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SHRUG_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SHRUG_UNKNOWINGLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 67:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SIGH_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SIGH_CLEARLY_DISAPPOINTED), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 68:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SMIRK_MISCHIEVIOUSLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SMIRK_MISCHIEVIOUSLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 69:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SNARL_MEANLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BARE_TEETH_IN_A_TERRIBLE), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 70:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_SNICKER_SOFTLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SNICKER_SOFTLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 71:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_STARE_DREAMILY_AT_COMPLETELY_LOST_IN), (char*)(buf4C), (char*)(buf94), (char*)(buf138), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_STARE_AT_THE_GROUND), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 72:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_TAP_FOOT_AS_LOOK_AT_IMPATIENTLY), (char*)(buf4C), (char*)(bufC), (char*)(buf54), (char*)(buf94), 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_TAP_FOOT_IMPATIENTLY), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 73:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_TEASE_MERCILESSLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_LOOK_ABOUT_FOR_SOMEONE_TO), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 74:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_THANK_HEARTILY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_THANK_EVERYONE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 75:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_LET_KNOW_THAT_NEED_DRINK_BADLY), (char*)(buf4C), (char*)(buf94), (char*)(buf54), 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_NEED_DRINK_BADLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 76:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_VETO_S_IDEA), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_VETO_THE_IDEA), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 77:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WELCOME_WARMLY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_WELCOME_EVERYONE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 78:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WHINE_PITIFULLY_AT), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_WHINE_PITIFULLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 79:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_WHISTLE_AT_APPRECIATIVELY), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_WHISTLE_A_LITTLE_TUNE), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 80:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YAWN_RUDELY_IN_S_FACE), (char*)(buf4C), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_OPEN_MOUTH_WIDE_AND_YAWN), (char*)(bufC), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 81:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_SMACK_YOURSELF_ON_THE_FOREHEAD), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_SMACK), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 82:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_PAT_YOURSELF_ON_THE_BACK), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_PAT_ON_THE_BACK), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 83:
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_NUDGE), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 84:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_FIDGET), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 87:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_FLEX_YOUR_MUSCLES_PROUDLY), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_FLEX_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 85:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_PURR), 0, 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_PURR_AT), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 86:
        build_token_string_PARAM((char*)(selfMsg), (int)(STR_YOU_BLOW_A_KISS_INTO_THE), (char*)(buf9C), 0, 0, 0, 0, 0, 0, 0, 0);
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_KISS_ON_THE_CHEEK), (char*)(buf94), 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    }
    if ((unsigned int)strlen(text) > 1) {  // 0x005c69d0
        build_token_string_PARAM((char*)(finalMsg), (int)(STR_YOU_EMOTE), text, 0, 0, 0, 0, 0, 0, 0, 0);
    } else if (target == 0 && selfMsg[0] != 0) {
        strcpy(finalMsg, selfMsg);  // 0x005c63c0
    }
    if (anim != -1) {
        ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(g_pSelf, (unsigned char)anim, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
    }
    if (finalMsg[0] != 0) {
        p = ((char* (__cdecl*)(char*))find_utf8_character_start)(&finalMsg[(short)strlen(finalMsg) - 1]);   // 0x00556047 (called in this file's own form) // 0x005c69d0
        if (UTF8_isalpha(p, 0) != 0 || isdigit((unsigned char)*p) != 0) {   // 0x005560ff; 0x005c85a4
            strcat(finalMsg, ".");  // 0x005c63d0; 0x005fbb68 "."
        }
        finalMsg[(short)strlen(finalMsg)] = 0;  // 0x005c69d0
        dsp_chat(finalMsg, 0x107, 1);
    }
}
