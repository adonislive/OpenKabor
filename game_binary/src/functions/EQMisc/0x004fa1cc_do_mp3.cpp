#include "EqSoundManager.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CMusicPlayerWnd.h"
#include "Mp3Manager.h"
// 0x004fa1cc do_mp3
// No source names it: Mac and PPC have no mp3 command handler, Zeal and MMOBUGS don't name it, and eqgame has no string
// for it. do_mp3 is this run's form, do_ and the command; ours was _mp3, for the /mp3 command.

extern "C" int  UTF8_strnicmp(char* a, char* b, int n);  // 0x00555db4; UTF8_strnicmp
extern "C" int  UTF8_stricmp(char* a, char* b);         // 0x00555d15; UTF8_stricmp


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
// Left on purpose (measured): these locals in one struct, in this order, as the binary's frame has them; as plain
// locals (both orders) this function's code changes.
struct LocalBuf_mp3 {
    char  output_buffer[256];   // [ebp-0x228]
    char  message_buffer[256];  // [ebp-0x128]
    char  number_buffer[16];    // [ebp-0x28]
    char* stop_command;         // [ebp-0x18]
    char* pause_command;        // [ebp-0x14]
    char* list_command;         // [ebp-0x10]
    char* ordered_command;      // [ebp-0xc]
    char* shuffle_command;      // [ebp-8]
    char* clear_command;        // [ebp-4]
};

void __cdecl do_mp3(EQPlayer* unused_param, char* command_args)   // 0x004fa1cc
{
    LocalBuf_mp3 loc;
    char* add_command;
    char* play_command;
    char* p;
    int   n;

    if (g_pEqSoundManager->Mp3Mgr == 0) {
        return;
    }
    if (*command_args == '\0') {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_MP3_ADD_FILENAME_MP3_OR, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        if (g_pMusicPlayerWnd == 0) {
            return;
        }
        g_pMusicPlayerWnd->Activate(); // 0x00428834
        return;
    }

    loc.clear_command   = g_pStringTable->getString(STR_CLEAR, 0); // 0x007f9490; 0x00550efe
    add_command         = g_pStringTable->getString(STR_ADD, 0); // 0x007f9490; 0x00550efe
    play_command        = g_pStringTable->getString(STR_PLAY, 0); // 0x007f9490; 0x00550efe
    loc.pause_command   = g_pStringTable->getString(STR_PAUSE, 0); // 0x007f9490; 0x00550efe
    loc.list_command    = g_pStringTable->getString(STR_LIST_MP3, 0); // 0x007f9490; 0x00550efe
    loc.stop_command    = g_pStringTable->getString(STR_STOP, 0); // 0x007f9490; 0x00550efe
    loc.shuffle_command = g_pStringTable->getString(STR_SHUFFLE, 0); // 0x007f9490; 0x00550efe
    loc.ordered_command = g_pStringTable->getString(STR_ORDERED, 0); // 0x007f9490; 0x00550efe

    if (UTF8_strnicmp(command_args, add_command, strlen(add_command)) == 0) {  // 0x00555db4; 0x005c69d0
        p = command_args + strlen(add_command);  // 0x005c69d0
        while (*p == ' ') p++;
        n = g_pEqSoundManager->Mp3Mgr->loadMusicPlaylist(p); // 0x005504da
        if (n > 0) {
            sprintf(loc.number_buffer, "%d", n);  // 0x005c5f6c; 0x005fb348
            build_token_string_PARAM((char*)(loc.message_buffer), (int)(STR_SONG_S_HAVE_BEEN_ADDED_TO), (char*)(loc.number_buffer), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(loc.message_buffer); // 0x005380fd
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_COULD_NOT_FIND_THE_SPECIFIED_FILE, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        }
    } else if (UTF8_strnicmp(command_args, play_command, strlen(play_command)) == 0) {  // 0x00555db4; 0x005c69d0
        p = command_args + strlen(play_command);  // 0x005c69d0
        while (*p == ' ') p++;
        if (*p == '\0') {
            g_pEqSoundManager->Mp3Mgr->Play(); // 0x005501b8
        } else {
            g_pEqSoundManager->Mp3Mgr->SetPosition(atoi(p) - 1);  // 0x005c67f6; 0x0055030d
        }
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_STARTING_PLAY_LIST, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else if (UTF8_strnicmp(command_args, loc.clear_command, strlen(loc.clear_command)) == 0) {  // 0x00555db4; 0x005c69d0
        p = command_args + strlen(loc.clear_command);  // 0x005c69d0
        while (*p == ' ') p++;
        if (*p == '\0') {
            g_pEqSoundManager->Mp3Mgr->ClearMusicPlaylist(); // 0x0055035c
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ALL_SONGS_HAVE_BEEN_REMOVED_FROM, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        } else {
            g_pEqSoundManager->Mp3Mgr->RemovePlaylistItem(atoi(p) - 1);  // 0x005c67f6; 0x0055039b
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SPECIFIED_SONG_HAS_BEEN_DELETED_FROM, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        }
    } else if (UTF8_stricmp(command_args, loc.pause_command) == 0) {   // 0x00555d15
        g_pEqSoundManager->Mp3Mgr->ToggleStreamPause(); // 0x00550224
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PLAY_LIST_HAS_BEEN_PAUSED_RESTARTED, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else if (UTF8_stricmp(command_args, loc.stop_command) == 0) {   // 0x00555d15
        g_pEqSoundManager->Mp3Mgr->StopMusicAndUpdatePlayerState(); // 0x00550199
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PLAY_LIST_HAS_BEEN_STOPPED, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else if (UTF8_stricmp(command_args, loc.shuffle_command) == 0) {   // 0x00555d15
        g_pEqSoundManager->Mp3Mgr->SetPlaylistShuffleMode((enum Mp3Manager::SortOrder)1); // 0x005500f5
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PLAY_LIST_HAS_BEEN_RANDOMLY_SHUFFLED, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else if (UTF8_stricmp(command_args, loc.ordered_command) == 0) {   // 0x00555d15
        g_pEqSoundManager->Mp3Mgr->SetPlaylistShuffleMode((enum Mp3Manager::SortOrder)0); // 0x005500f5
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PLAY_LIST_HAS_BEEN_SORTED_BACK, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
    } else if (UTF8_stricmp(command_args, loc.list_command) == 0) {   // 0x00555d15
        n = g_pEqSoundManager->Mp3Mgr->GetMusicPlaylistCount(); // 0x00550309
        sprintf(loc.number_buffer, "%d", n);  // 0x005c5f6c; 0x005fb348
        build_token_string_PARAM((char*)(loc.output_buffer), (int)(STR_CURRENT_MP3_PLAY_LIST_COUNT), (char*)(loc.number_buffer), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(loc.output_buffer); // 0x005380fd
        for (int i = 0; i < n; i++) {
            char* name = g_pEqSoundManager->Mp3Mgr->GetMusicPlaylistItemName(i); // 0x005502ef
            if (name != 0) {
                sprintf(loc.output_buffer, "  %d = %s", i + 1, name);  // 0x005c5f6c; 0x0060cad8
                g_pEverQuest->dsp_chat(loc.output_buffer); // 0x005380fd
            }
        }
    }
}
