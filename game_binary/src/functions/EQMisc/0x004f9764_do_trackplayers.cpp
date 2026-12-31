#include <string.h>  // _stricmp (the real C runtime header)
#include "CTrackingWnd.h"
// 0x004f9764 /trackplayers
// Separate WPPS per branch to let tail-merger keep PUSH ini per-branch

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte flag)

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);


#include "StringTable.h"
#include "EQ_Main.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_TrackPlayers
extern "C" char strings_GROUP[];   // 0x0060ca3c
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4

void __cdecl do_trackplayers(EQPlayer* unused, char* mode_string)   // 0x004f9764
{
    int zero = 0;

    if (_stricmp(mode_string,  // 0x005ca3d0
            g_pStringTable->getString(STR_ON, (bool*)(zero))) == zero) { // 0x007f9490; 0x00550efe
        g_TrackPlayers = 1;
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_TRACK_PLAYERS_ON, (bool*)(zero))); // 0x007f9490; 0x00550efe
        WritePrivateProfileStringA(g_0x005fb6b4, strings_GROUP + 8,   // 0x005fb6b4; 0x0060ca44
                                   "TRUE", ".\\eqclient.ini");   // 0x00603d60; 0x005fb6d8
    } else if (_stricmp(mode_string,  // 0x005ca3d0
            g_pStringTable->getString(STR_OFF, (bool*)(zero))) == zero) { // 0x007f9490; 0x00550efe
        g_TrackPlayers = zero;
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_TRACK_PLAYERS_OFF, (bool*)(zero))); // 0x007f9490; 0x00550efe
        WritePrivateProfileStringA(g_0x005fb6b4, strings_GROUP + 8,   // 0x005fb6b4; 0x0060ca44
                                   "FALSE", ".\\eqclient.ini");   // 0x00603da4; 0x005fb6d8
    } else if (_stricmp(mode_string,  // 0x005ca3d0
            g_pStringTable->getString(STR_GROUP, (bool*)(zero))) == zero) { // 0x007f9490; 0x00550efe
        g_TrackPlayers = 2;
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_TRACK_PLAYERS_GROUP_ONLY, (bool*)(zero))); // 0x007f9490; 0x00550efe
        WritePrivateProfileStringA(g_0x005fb6b4, strings_GROUP + 8,   // 0x005fb6b4; 0x0060ca44
                                   strings_GROUP, ".\\eqclient.ini");   // 0x0060ca3c; 0x005fb6d8
    } else {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_FORMAT_TRACKPLAYERS_ON_OFF_GROUP, (bool*)(zero))); // 0x007f9490; 0x00550efe
    }

    if (g_bNewUI) {
        g_pTrackingWnd->DoTrackFilter(1); // 0x00438d53
        return;
    }
    g_pEQMain->DoTrackFilter(); // 0x00485464
}
