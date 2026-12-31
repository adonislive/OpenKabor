#include <string.h>  // _strnicmp, strcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <ctype.h>  // isspace (the real C runtime header)
extern const int g_0x005e8cb8;   // 0x005e8cb8 .rdata 278 (commandCount; const: the binary holds it in .rdata; shared with LoadStringTables 0x005263c5; defined in CEverQuest_data.cpp)
// 0x0054572f CEverQuest_InterpretCmd  (CEverQuest member, this=ECX, RET 8)

#include "EQPlayer.h"
extern "C" short g_0x007cd64c;  // g_lastChatChannel
extern "C" unsigned char g_0x008092d8;       // is_new_ui
extern "C" unsigned char g_0x00798598;   // g_defaultChatChannel
extern "C" char g_0x0079859c[64];     // target name buffer

int __cdecl UTF8_isalpha(char* str, int* charSize);   // definer's C++ declaration; 0x005560ff
extern "C" int  UTF8_isdigit(const char*, int);           // 0x00556124; UTF8_isdigit
extern "C" int  EQPartialMatch(const char*, const char*);   // 0x004f3708 (its old label: CXStr_isStringPrefixMatch)
void __cdecl do_chat(EQPlayer* unused, char* messageText);   // definer's C++ declaration; 0x004f6439
void __cdecl do_say(EQPlayer* speaker, char* messageText);   // definer's C++ declaration; 0x004f8172
extern "C" void do_tell(EQPlayer*, char*);                 // 0x004f8367; /tell
extern "C" void do_ooc(EQPlayer*, char*);                 // 0x004f8346; /ooc
extern "C" void do_auction(EQPlayer*, char*);                 // 0x004f8325; /auction
extern "C" void do_gsay(EQPlayer*, char*);                 // 0x004f82a8; /gsay
extern "C" void do_guildsay(EQPlayer*, char*);                 // 0x004f4bd1; /guildsay


#include "EQMisc.h"   // GameCommand, g_CommandList


#include "StringTable.h"

#include "CEverQuest.h"

#include "CRaid.h"
void CEverQuest::InterpretCmd(EQPlayer* player, char* commandText)   // 0x0054572f
{
    char formattedMessage[528];
    char commandName[512];
    char originalCommand[512];
    register int loopIndex;
    int i;
    int c;
    char* destBuffer;

    if (player == 0) return;
    if (g_pSelf == 0) return;

    if (*commandText == 0) return;
    c = (unsigned char)*commandText;
    for (;;) {
        if (isspace(c) == 0) break;  // 0x005c85cc
        commandText++;
        c = (unsigned char)*commandText;
    }

    g_TypedLineIndex |= -1;   // 0x007cd64c
    if (g_bNewUI == 0 && _strnicmp(commandText, "/safelock", 4) != 0) {  // 0x005d6660; 0x0060b7f4
        loopIndex = 0x27;
        destBuffer = g_TypedLines[39];
        do {
            strcpy(destBuffer, destBuffer - 0x800);  // 0x005c63c0
            loopIndex--;
            destBuffer -= 0x800;
        } while (loopIndex != 0);
        strcpy(g_TypedLines[0], commandText);  // 0x005c63c0
    }

    if (*commandText == ';') {
        if (g_SafelockPassword[0] != 0) {
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_INTERFACE_LOCKED_PLEASE_USE_SAFELOCK_TO, 0)); // 0x007f9490; 0x00550efe
            goto done;
        }
        do_chat(player, commandText);   // 0x004f6439
        goto done;
    }

    strcpy(originalCommand, commandText);  // 0x005c63c0
    if (*commandText != '/' && UTF8_isalpha(commandText, 0) == 0 && UTF8_isdigit(commandText, 0) == 0) {   // 0x005560ff; 0x00556124
        commandName[0] = *commandText;
        commandName[1] = 0;
        for (;;) {
            commandText++;
            if (isspace((unsigned char)*commandText) == 0) break;  // 0x005c85cc
        }
    } else {
        commandText = GrabFirstWord(commandText, commandName);
    }

after_extract:
    if (g_SafelockPassword[0] != 0) {
        if (_strnicmp(commandName, "/safelock", 4) != 0) {  // 0x005d6660; 0x0060b7f4
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_INTERFACE_LOCKED_PLEASE_USE_SAFELOCK_TO, 0)); // 0x007f9490; 0x00550efe
            goto done;
        }
    }

    for (i = 0; i < g_0x005e8cb8; i++) {
        char* s = g_CommandList[i].localized_name;
        if (s != 0 && commandName[0] == *s && EQPartialMatch(commandName, s) != 0) {   // 0x004f3708
            if (g_CommandList[i].gm_command <= 0 || (char)g_pSelf->IsGameMaster != 0) {
                g_CommandList[i].fn(player, commandText);
                goto done;
            }
            break;
        }
    }

    for (i = 0; i < g_0x005e8cb8; i++) {
        char* s = g_CommandList[i].name;
        if (commandName[0] == *s && EQPartialMatch(commandName, s) != 0) {   // 0x004f3708
            if (g_CommandList[i].gm_command <= 0 || (char)g_pSelf->IsGameMaster != 0) {
                g_CommandList[i].fn(player, commandText);
                goto done;
            }
            break;
        }
    }

    if (originalCommand[0] == 0) goto done;
    if (originalCommand[0] != '/') {
    switch (g_DefaultChannel) {
        case 0:    do_guildsay(player, originalCommand); break;   // 0x004f4bd1
        case 2:    do_gsay(player, originalCommand); break;   // 0x004f82a8
        case 4:    do_auction(player, originalCommand); break;   // 0x004f8325
        case 5:    do_ooc(player, originalCommand); break;   // 0x004f8346
        case 0x13: sprintf(formattedMessage, "#%s %s", g_DefaultChannelTell, originalCommand);  // 0x005c5f6c; 0x00613c6c
                   do_chat(player, formattedMessage); break;   // 0x004f6439
        case 7:    sprintf(formattedMessage, "%s %s", g_DefaultChannelTell, originalCommand);  // 0x005c5f6c; 0x005fc4c4
                   do_tell(player, formattedMessage); break;   // 0x004f8367
        case 0xf:  g_RaidInfo.SendRaidChat(originalCommand); break; // 0x0049e2e8
        default:   do_say(player, originalCommand); break;   // 0x004f8172
    }
    goto done;
    }

    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_THAT_IS_NOT_A_VALID_COMMAND, 0), 0xd, 1); // 0x007f9490; 0x00550efe
    clr_chat_input();   // 0x00537f6c
    return;

done:
    clr_chat_input();   // 0x00537f6c
}
