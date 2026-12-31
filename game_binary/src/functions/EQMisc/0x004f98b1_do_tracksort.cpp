#include "EQ_PC.h"
#include "CTrackingWnd.h"
// 0x004f98b1 /tracksort - Ranger track sort slash command
// __cdecl, EBX=zero cache, ESI=sort_command

extern "C" unsigned char g_0x008092d8;   // is_new_ui

extern "C" char g_0x005fb6b4;   // "Defaults"

extern "C" int __cdecl UTF8_stricmp(const char*, const char*);  // 0x00555d15; UTF8_stricmp


#include "StringTable.h"
#include "EQ_Main.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_TrackSortType

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);     // 0x005e3224 WritePrivateProfileStringA

void __cdecl do_tracksort(EQPlayer* unused_param, char* sort_command)   // 0x004f98b1
{
    int zero = 0;
    char* message_text;
    int compare;

    if (g_pCharInfo == (EQ_PC*)zero) {
        return;
    }
    if ((char)g_pCharInfo->Class == CLASS_RANGER) {
        if ((*sort_command != 'N') && (*sort_command != 'n')) {
            compare = UTF8_stricmp(sort_command, g_pStringTable->getString(STR_NORMAL_COMMAND, (bool*)(zero))); // 0x00555d15; 0x007f9490; 0x00550efe
            if (compare != 0) {
                if ((*sort_command != 'D') && (*sort_command != 'd')) {
                    compare = UTF8_stricmp(sort_command, g_pStringTable->getString(STR_DISTANCE, (bool*)(zero))); // 0x00555d15; 0x007f9490; 0x00550efe
                    if (compare != 0) {
                        if ((*sort_command != 'C') && (*sort_command != 'c')) {
                            compare = UTF8_stricmp(sort_command, g_pStringTable->getString(STR_CONSIDER_TRACKSORT, (bool*)(zero))); // 0x00555d15; 0x007f9490; 0x00550efe
                            if (compare != 0) {
                                if (((*sort_command != 'R') && (*sort_command != 'r')) ||
                                    ((sort_command[1] != 'D') && (sort_command[1] != 'd'))) {
                                    compare = UTF8_stricmp(sort_command, g_pStringTable->getString(STR_RDISTANCE, (bool*)(zero))); // 0x00555d15; 0x007f9490; 0x00550efe
                                    if (compare != 0) {
                                        if (((*sort_command != 'R') && (*sort_command != 'r')) ||
                                            ((sort_command[1] != 'C') && (sort_command[1] != 'c'))) {
                                            compare = UTF8_stricmp(sort_command, g_pStringTable->getString(STR_RCONSIDER, (bool*)(zero))); // 0x00555d15; 0x007f9490; 0x00550efe
                                            if (compare != 0) {
                                                message_text = g_pStringTable->getString(STR_FORMAT_TRACKSORT_NORMAL_DISTANCE_CONSIDER_RDISTANCE, (bool*)(zero)); // 0x007f9490; 0x00550efe
                                                g_pEverQuest->dsp_chat(message_text); // 0x005380fd
                                                return;
                                            }
                                        }
                                        g_TrackSortType = 4;
                                        message_text = g_pStringTable->getString(STR_TRACK_SORT_TYPE_SET_TO_REVERSE_CONSIDER, (bool*)(zero)); // 0x007f9490; 0x00550efe
                                        g_pEverQuest->dsp_chat(message_text); // 0x005380fd
                                        WritePrivateProfileStringA(&g_0x005fb6b4, "TrackSortType", "RCONSIDER", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060ca54; 0x0060ca84
                                        goto LAB_ui;
                                    }
                                }
                                g_TrackSortType = 3;
                                message_text = g_pStringTable->getString(STR_TRACK_SORT_TYPE_SET_TO_REVERSE_DISTANCE, (bool*)(zero)); // 0x007f9490; 0x00550efe
                                g_pEverQuest->dsp_chat(message_text); // 0x005380fd
                                WritePrivateProfileStringA(&g_0x005fb6b4, "TrackSortType", "RDISTANCE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060ca54; 0x0060ca78
                                goto LAB_ui;
                            }
                        }
                        g_TrackSortType = 2;
                        message_text = g_pStringTable->getString(STR_TRACK_SORT_TYPE_SET_TO_CONSIDER, (bool*)(zero)); // 0x007f9490; 0x00550efe
                        g_pEverQuest->dsp_chat(message_text); // 0x005380fd
                        WritePrivateProfileStringA(&g_0x005fb6b4, "TrackSortType", "CONSIDER", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060ca54; 0x006008b8
                        goto LAB_ui;
                    }
                }
                g_TrackSortType = 1;
                message_text = g_pStringTable->getString(STR_TRACK_SORT_TYPE_SET_TO_DISTANCE, (bool*)(zero)); // 0x007f9490; 0x00550efe
                g_pEverQuest->dsp_chat(message_text); // 0x005380fd
                WritePrivateProfileStringA(&g_0x005fb6b4, "TrackSortType", "DISTANCE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060ca54; 0x0060ca6c
                goto LAB_ui;
            }
        }
        g_TrackSortType = zero;
        message_text = g_pStringTable->getString(STR_TRACK_SORT_TYPE_SET_TO_NORMAL, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(message_text); // 0x005380fd
        WritePrivateProfileStringA(&g_0x005fb6b4, "TrackSortType", "NORMAL", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060ca54; 0x0060ca64
LAB_ui:
        if (g_bNewUI != zero) {
            g_pTrackingWnd->DoTrackSort(1); // 0x00438a9b
        }
        else {
            g_pEQMain->DoTrackSort(); // 0x004851bb
        }
    }
    else {
        message_text = g_pStringTable->getString(STR_ONLY_AVAILABLE_TO_RANGERS, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(message_text); // 0x005380fd
    }
}
