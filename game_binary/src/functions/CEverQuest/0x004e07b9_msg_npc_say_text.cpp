#include "EQ_PC.h"
extern "C" int g_0x00799770; // languageId; C, decided for this address

#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)
void __cdecl HearBabel(char* text, char* output, unsigned char skillLevel);   // definer's C++ declaration; 0x005063a9

void __cdecl msg_npc_say_text(int messageType, int npcId, int messageFlag, char* messageText)   // 0x004e07b9
{
    int zero = 0;
    char npcNameBuffer[256];
    char translatedTextBuffer[4096];
    char finalMessageBuffer[4096];

    if (npcId != zero) {
        if (g_pCharInfo->Languages[npcId] > 0x18) {
            build_token_string_PARAM((char*)((int)npcNameBuffer), (int)(STR_IN_LANGUAGE), (char*)((int)(g_pEverQuest->GetLangDesc(npcId))), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x0052d997 */;
        } else {
            strcpy((char*)(int)npcNameBuffer,  // 0x005c63c0
                (const char*)(int)g_pStringTable->getString(STR_IN_AN_UNKNOWN_TONGUE, (bool*)(zero))); // 0x007f9490; 0x00550efe
        }
        if (g_LocaleIndex == zero) {
            HearBabel((char*)((int)messageText), (char*)((int)translatedTextBuffer), g_pCharInfo->Languages[npcId]);   // 0x005063a9
            messageText = translatedTextBuffer;
        }
    }

    switch (messageType) {
    case 1:
        if (npcId != zero)
            build_token_string_PARAM((char*)((int)finalMessageBuffer), (int)(STR_SHOUTS_RECEIVED), (char*)(messageFlag), (char*)((int)npcNameBuffer), (char*)((int)messageText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        else
            build_token_string_PARAM((char*)((int)finalMessageBuffer), (int)(STR_GENERIC_SHOUT), (char*)(messageFlag), (char*)((int)messageText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        break;
    case 2:
        build_token_string_PARAM((char*)((int)finalMessageBuffer), (int)(STR_PARAM_2_ONLY), (char*)(messageFlag), (char*)((int)messageText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        break;
    case 3:
        build_token_string_PARAM((char*)((int)finalMessageBuffer), (int)(STR_GENERIC_EMOTE), (char*)(messageFlag), (char*)((int)messageText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        break;
    default:
        if (npcId != zero)
            build_token_string_PARAM((char*)((int)finalMessageBuffer), (int)(STR_SAYS_RECEIVED), (char*)(messageFlag), (char*)((int)npcNameBuffer), (char*)((int)messageText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        else
            build_token_string_PARAM((char*)((int)finalMessageBuffer), (int)(STR_GENERIC_SAY), (char*)(messageFlag), (char*)((int)messageText), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    }

    g_pEverQuest->dsp_chat((char*)((int)finalMessageBuffer), 0xa, 1); // 0x00537f99
}
