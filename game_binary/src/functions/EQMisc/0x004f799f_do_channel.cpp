#include "CChatWindow.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strncpy, _stricmp (the real C runtime header)
#include "CChatManager.h"
#include "ChannelServerApi.h"   // GetChannelNumber 0x0049cdaf
// 0x004f799f do_channel
// Mac __Z10do_channelP8EQPlayerPc, PPC do_channel__FP8EQPlayerPc; the old label was EQ::/channel (no class EQ in our code)
// with a solving note, "EXPERIMENT E: dllimport hoist + goto-dispatch (CHAT body source-first)".
// __cdecl(void* unused, char* commandArgs)

extern "C" {
 extern unsigned char g_0x00798598;// g_defaultChatChannel
#pragma bss_seg(".datz$0079859c")
extern "C" { char g_0x0079859c[64]; }   // 0x0079859c zero-fill: placed by its section name
#pragma bss_seg()
    extern unsigned char g_0x008092d8;   // is_new_ui flag (defined in CEverQuest_data.cpp)
#include "CEverQuest.h"

    __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA

}




#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char string_Rs[];   // 0x0060c96c
extern "C" char string_Gu[];   // 0x0060c974
extern "C" char string_Auc[];   // 0x0060c964
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4





class EQPlayer;   // Mac / PPC parameter type of do_channel
// 0x004f799f
void do_channel(EQPlayer* unused, char* commandArgs)
{
    int zero = 0;
    int originalChannel;
    char firstWord[64];
    char secondWord[32];
    char outputBuffer[128];
    char messageBuffer[128];
    int id;
    char* remaining;

    originalChannel = g_DefaultChannel;

    if (commandArgs == (char*)zero || *commandArgs == zero)
        goto usage;

    remaining = g_pEverQuest->GrabFirstWord2(commandArgs, firstWord, 0x40); // 0x00545b0f
    g_pEverQuest->GrabFirstWord2(remaining, secondWord, 0x20); // 0x00545b0f

    if (_stricmp(g_pStringTable->getString(STR_GUILDSAY_CHANNEL, (bool*)(zero)), firstWord) == 0  // 0x007f9490; 0x005ca3d0; 0x00550efe
        || _stricmp(string_Gu, firstWord) == 0)  // 0x005ca3d0; 0x0060c974
    { id = 0x330e; g_DefaultChannel = (unsigned char)zero; goto simple_out; }

    if (_stricmp(g_pStringTable->getString(STR_GSAY_CHANNEL, (bool*)(zero)), firstWord) == 0  // 0x007f9490; 0x005ca3d0; 0x00550efe
        || _stricmp("g", firstWord) == 0)  // 0x005ca3d0; 0x0060c970
    { id = 0x330f; g_DefaultChannel = 2; goto simple_out; }

    if (_stricmp(g_pStringTable->getString(STR_RSAY, (bool*)(zero)), firstWord) == 0  // 0x007f9490; 0x005ca3d0; 0x00550efe
        || _stricmp(string_Rs, firstWord) == 0)  // 0x005ca3d0; 0x0060c96c
    { id = 0x13f7; g_DefaultChannel = 0xf; goto simple_out; }

    if (_stricmp(g_pStringTable->getString(STR_TELL_CHANNEL, (bool*)(zero)), firstWord) == 0  // 0x007f9490; 0x005ca3d0; 0x00550efe
        || _stricmp("t", firstWord) == 0)  // 0x005ca3d0; 0x0060c968
        goto tell_blk;

    if (_stricmp(g_pStringTable->getString(STR_AUCTION_CHANNEL, (bool*)(zero)), firstWord) == 0  // 0x007f9490; 0x005ca3d0; 0x00550efe
        || _stricmp(string_Auc, firstWord) == 0)  // 0x005ca3d0; 0x0060c964
    { id = 0x3312; g_DefaultChannel = 4; goto simple_out; }

    if (_stricmp(g_pStringTable->getString(STR_OOC_CHANNEL, (bool*)(zero)), firstWord) == 0)  // 0x007f9490; 0x005ca3d0; 0x00550efe
    { id = 0x3313; g_DefaultChannel = 5; goto simple_out; }

    if (_stricmp(g_pStringTable->getString(STR_SAY_CHANNEL, (bool*)(zero)), firstWord) == 0)  // 0x007f9490; 0x005ca3d0; 0x00550efe
    { id = 0x3314; g_DefaultChannel = 8; goto simple_out; }

    if (_stricmp(g_pStringTable->getString(STR_CHAT_CHANNEL, (bool*)(zero)), firstWord) != 0)  // 0x007f9490; 0x005ca3d0; 0x00550efe
        goto usage;

chat_blk:
    g_DefaultChannel = 0x13;
    strcpy(g_DefaultChannelTell, secondWord);  // 0x005c63c0
    build_token_string_PARAM((char*)(outputBuffer), (int)(STR_CHAT_TO_CHANNEL), (char*)(g_DefaultChannelTell), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    goto format_common;

tell_blk:
    g_DefaultChannel = 7;
    strcpy(g_DefaultChannelTell, secondWord);  // 0x005c63c0
    build_token_string_PARAM((char*)(outputBuffer), (int)(STR_TELL_TO), (char*)(g_DefaultChannelTell), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    goto format_common;

simple_out:
    strcpy(outputBuffer, g_pStringTable->getString(id, (bool*)(zero)));  // 0x007f9490; 0x005c63c0; 0x00550efe

format_common:
    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOUR_DEFAULT_CHANNEL_FOR_TYPING_IS), (char*)(outputBuffer), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99

    if (g_bNewUI != zero)
    {
        CChatManager* mgr = g_pChatManager;   // 0x0063d5d0
        if (mgr != (CChatManager*)zero)
        {
            CChatWindow* win = (CChatWindow*)mgr->GetActiveChatWindow(); // 0x0041114a
            win->ChannelType = g_DefaultChannel;
            if (g_DefaultChannel == 0x13)
            {
                ChannelServerApi* cm = g_pEverQuest->ChatServerApi;
                if (cm != (ChannelServerApi*)zero)
                    win->ChannelData = cm->GetChannelNumber(g_DefaultChannelTell);
            }
            else if (g_DefaultChannel == 7)
            {
                strncpy(win->ChannelName, (char*)0x79859c, 0x40);  // 0x005c6f90; g_DefaultChannelTell by address, left on purpose (measured): with this and the GetChannelNumber argument above both by name, the function is 12 bytes longer (either one alone by name is the same code)
            }
        }
        g_DefaultChannel = (unsigned char)originalChannel;
    }
    else
    {
        sprintf(messageBuffer, "%d", g_DefaultChannel);  // 0x005c5f6c; 0x005fb348
        WritePrivateProfileStringA(g_0x005fb6b4, "DefaultChannel", messageBuffer, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6b4; 0x0060229c; 0x005fb6d8
        if (g_DefaultChannel == 7 || g_DefaultChannel == 0x13)
        {
            WritePrivateProfileStringA(g_0x005fb6b4, "DefaultChannelTell", g_DefaultChannelTell, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6b4; 0x0060c950; 0x005fb6d8
        }
        else
        {
            g_DefaultChannelTell[0] = (char)zero;
            WritePrivateProfileStringA(g_0x005fb6b4, "DefaultChannelTell", (const char*)zero, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6b4; 0x0060c950; 0x005fb6d8
        }
    }
    return;

usage:
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_USAGE_CHANNEL_CHANNEL, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_CHANNEL_CAN_BE_ONE_OF_GUILDSAY, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_IF_YOU_SPECIFY_TELL_THEN_FOLLOW, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_IF_YOU_SPECIFY_CHAT_FOLLOW_IT, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
}
