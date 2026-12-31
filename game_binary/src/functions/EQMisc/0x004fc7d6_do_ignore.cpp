#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include "CFriendsWnd.h"
// 0x004fc7d6 /ignore

extern "C" unsigned char g_0x008092d8;    // is_new_ui
extern "C" int g_0x00806154;    // numBuf

extern "C" class EQPlayer* __cdecl GetPlayerFromName(const char* name);                     // 0x005081db


#include "StringTable.h"
       // StringTable_getString
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPlayer.h"

void __cdecl do_ignore(EQPlayer* pc, char* playerName)   // 0x004fc7d6
{
    int zero = 0;
    char messageBuffer[256];
    int firstEmptySlot;
    int foundPlayerIndex;
    char* currentIgnoreEntry;
    char* msg;
    int i;

    if (*playerName == zero) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_NAMES_OF_THOSE_CURRENTLY_BEING_IGNORED, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
        char* ignoreListPtr = g_IgnoreList[0];
        int loopIndex = 30;
        do {
            if (*ignoreListPtr != zero) {
                g_pEverQuest->dsp_chat(ignoreListPtr, 0xf, 1); // 0x00537f99
            }
            ignoreListPtr += 0x40;
            loopIndex--;
        } while (loopIndex != zero);
        goto done;
    }

    foundPlayerIndex = -1;
    firstEmptySlot = -1;
    i = 0;
    do {
        currentIgnoreEntry = g_IgnoreList[i];
        if (_stricmp(currentIgnoreEntry, playerName) == zero) {  // 0x005ca3d0
            foundPlayerIndex = i;
        }
        if (*currentIgnoreEntry == zero) {
            firstEmptySlot = i;
        }
        i++;
    } while ((short)i < 30);

    if ((short)foundPlayerIndex >= 0) {
        g_IgnoreList[(short)foundPlayerIndex][0] = (char)zero;
        g_pEverQuest->ProcessLocalPCIni(zero); // 0x0053dd81
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_REMOVED_FROM_YOUR_IGNORE), playerName, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    } else if ((short)firstEmptySlot >= 0) {
        EQPlayer* player = GetPlayerFromName(playerName);   // 0x005081db
        if (player != (EQPlayer*)zero && (char)(player)->IsGameMaster != zero) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THAT_PERSON_CANNOT_BE_IGNORED, (bool*)(zero)), 0xf, 1); // 0x007f9490; 0x00550efe
            goto done;
        }
        strcpy(g_IgnoreList[(short)firstEmptySlot], playerName);  // 0x005c63c0
        g_pEverQuest->ProcessLocalPCIni(zero); // 0x0053dd81
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_ADDED_TO_YOUR_IGNORE), playerName, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    } else {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_ALL_IGNORE_SLOTS_FULL), (char*)(_itoa(30, (char*)(&g_0x00806154), 10)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x005d65ab */;
    }
    msg = messageBuffer;
    g_pEverQuest->dsp_chat(msg, 0xf, 1); // 0x00537f99

done:
    if (g_bNewUI != zero && (int)g_pFriendsWnd != zero) {
        g_pFriendsWnd->UpdateIgnoreList(); // 0x0041c5d6
    }
}
