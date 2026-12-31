#include "EqSoundManager.h"
#include "CButtonWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern const double g_0x005e5fc0;   // 0x005e5fc0 .rdata 0.05 (volume multiplier (double); const: the binary holds it in .rdata; defined in CMusicPlayerWnd_data.cpp)
#include "CSidlScreenWnd.h"
#include "CMusicPlayerWnd.h"
#include "CFileSelectionWnd.h"
#include "CSliderWnd.h"
#include "Mp3Manager.h"
#include "CComboWnd.h"
// 0x0042898d CMusicPlayerWnd_WndNotification
// __thiscall, this=ESI, RET 0xc (3 params), __EH_prolog SEH via CXStr dtors

class CEverQuest;
extern "C" char g_0x0062ffe0[];   // EmptyStringValue

extern "C" int   UTF8_stricmp(const char* a, const char* b);   // 0x00555d15; UTF8_stricmp

#include "CXStr.h"



#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
  // getString

#define VF virtual void
#undef VF



#pragma optimize("s", on)
int CMusicPlayerWnd::WndNotification(CXWnd* sender, unsigned int message, void* data)   // 0x0042898d
{
    
    if (message == 1) {
        if ((int)sender == (int)AddButton) {
            if (g_pFileSelectionWnd == 0) return 0;   // 0x0063d698
            FileDialogMode = 0;
            FileDialogOpen = 1;
            g_pFileSelectionWnd->Activate((int)(this), 0);   // 0x0063d698; 0x0041b276
            UpdateButtons(); // 0x00428f69
            return 0;
        } else if ((int)sender == (int)SaveButton) {
            if (g_pFileSelectionWnd == 0) return 0;   // 0x0063d698
            FileDialogMode = 1;
            FileDialogOpen = 1;
            g_pFileSelectionWnd->Activate((int)(this), 0);   // 0x0063d698; 0x0041b276
            UpdateButtons(); // 0x00428f69
            return 0;
        } else if ((int)sender == (int)SongSelector) {
            int choice = SongSelector->GetCurChoice();
            g_pEqSoundManager->Mp3Mgr->SetPosition(choice); // 0x0055030d
            UpdateMusicPlayerComboBox(); // 0x00428ed2
            return 0;
        } else if ((int)sender == (int)RandomButton) {
            if (RandomButton->Checked != 0)
                g_pEqSoundManager->Mp3Mgr->SetPlaylistShuffleMode((enum Mp3Manager::SortOrder)1); // 0x005500f5
            else
                g_pEqSoundManager->Mp3Mgr->SetPlaylistShuffleMode((enum Mp3Manager::SortOrder)0); // 0x005500f5
            g_pEqSoundManager->Mp3Mgr->Play(); // 0x005501b8
            StoreIniInfo();
            UpdateMusicPlayerComboBox(); // 0x00428ed2
            return 0;
        } else if ((int)sender == (int)PlayButton) {
            g_pEqSoundManager->Mp3Mgr->Play(); // 0x005501b8
            StoreIniInfo();
            return 0;
        } else if ((int)sender == (int)StopButton) {
            g_pEqSoundManager->Mp3Mgr->StopMusicAndUpdatePlayerState(); // 0x00550199
            StoreIniInfo();
            return 0;
        } else if ((int)sender == (int)PauseButton) {
            g_pEqSoundManager->Mp3Mgr->ToggleStreamPause(); // 0x00550224
            return 0;
        } else if ((int)sender == (int)BackButton) {
            g_pEqSoundManager->Mp3Mgr->SkipToPreviousTrack(); // 0x00550294
            return 0;
        } else if ((int)sender == (int)NextButton) {
            g_pEqSoundManager->Mp3Mgr->SkipToNextTrack(); // 0x0055027d
            return 0;
        } else if ((int)sender == (int)DeleteButton) {
            g_pEqSoundManager->Mp3Mgr->RemovePlaylistItem(CurrentSongIndex); // 0x0055039b
            UpdateMusicPlayerComboBox(); // 0x00428ed2
            return 0;
        } else if ((int)sender == (int)ClearButton) {
            g_pEqSoundManager->Mp3Mgr->StopMusicAndUpdatePlayerState(); // 0x00550199
            g_pEqSoundManager->Mp3Mgr->ClearMusicPlaylist(); // 0x0055035c
            strcpy(LastM3U, "***");  // 0x005c63c0; 0x005fd680
            StoreIniInfo();
            UpdateMusicPlayerComboBox(); // 0x00428ed2
            return 0;
        } else if ((int)sender == (int)SongTimer) {
            CXRect range = ((CMusicPlayerWnd*)(int)SongTimer)->GetClientRect();
            int* q = &range.right;
            if (range.right - range.left != 0) {
                float fnum = (float)(*(int*)(int)data - range.left);
                float fden = (float)(q[0] - range.left);
                float ratio = fnum / fden;
                if (g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status() == 0) {   // 0x0055022c
                    int dur = g_pEqSoundManager->Mp3Mgr->GetSongLength();   // 0x005502d0
                    g_pEqSoundManager->Mp3Mgr->SetSongPosition((int)((float)dur * ratio)); // 0x005502e0
                    g_pEqSoundManager->Mp3Mgr->Play(); // 0x005501b8
                    g_pEqSoundManager->Mp3Mgr->ToggleStreamPause(); // 0x00550224
                } else {
                    int dur = g_pEqSoundManager->Mp3Mgr->GetSongLength();   // 0x005502d0
                    g_pEqSoundManager->Mp3Mgr->SetSongPosition((int)((float)dur * ratio)); // 0x005502e0
                }
            }
        }
    } else if (message == 0xd) {
        if ((int)sender == (int)Volume) {
            g_pEqSoundManager->Mp3Mgr->SetVolumeLevel((float)(((CSliderWnd*)(((CSliderWnd*)(int)Volume)))->GetValue() * g_0x005e5fc0)); // 0x00550340 ; 0x005a6d80
        }
    } else if (message == 0x20) {
        FileDialogOpen = 0;
        UpdateButtons(); // 0x00428f69
        if ((int)data == 1) {
            if (FileDialogMode == 0) {
                CXStr path = g_pFileSelectionWnd->GetSelectedFile(0);   // 0x0063d698; 0x0041c1ac (CFileSelectionWnd.h, by value)
                int findPos;
                if (path.Find('.', findPos) == 0) {   // 0x00578250
                    path += ".*";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd690
                }
                int count = g_pEqSoundManager->Mp3Mgr->loadMusicPlaylist(path.operator char*()); // 0x005504da
                if (count > 0) {
                    char buf_2c[16];
                    sprintf(buf_2c, "%d", count);  // 0x005c5f6c; 0x005fb348
                    char msgbuf[256];
                    build_token_string_PARAM((char*)(msgbuf), (int)(STR_SONG_S_HAVE_BEEN_ADDED_TO), (char*)(buf_2c), 0, 0, 0, 0, 0, 0, 0, 0);
                    g_pEverQuest->dsp_chat((char*)((int)msgbuf)); // 0x005380fd
                    {
                        CXStr sub = path.Right(4);
                        if (sub.GetUnicode(0) == 0x2e) {
                            sub.Delete(0, 1);
                            if (UTF8_stricmp(sub.operator char*(), "M3U") == 0) {   // 0x00555d15; 0x005fd68c
                                strcpy(LastM3U, path.operator char*());  // 0x005c63c0
                                StoreIniInfo();
                            }
                        }
                    }
                } else {
                    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_COULD_NOT_FIND_THE_SPECIFIED_FILE, 0))); // 0x007f9490; 0x00550efe ; 0x005380fd
                }
                UpdateMusicPlayerComboBox(); // 0x00428ed2
            } else if (FileDialogMode == 1) {
                CXStr result = g_0x0062ffe0;
                {
                    CXStr path = g_pFileSelectionWnd->GetSelectedFile(0);   // 0x0063d698; 0x0041c1ac (CFileSelectionWnd.h, by value)
                    int lastPos;
                    if (path.FindLast('.', lastPos) != 0) {   // 0x005781d0
                        path.Delete(lastPos, 0xffff);
                    }
                    result = path + ".m3u";   // 0x00408208; 0x005fd684
                    g_pEqSoundManager->Mp3Mgr->ExportPlaylistToM3U(result.operator char*()); // 0x0055041f
                    strcpy(LastM3U, result.operator char*());  // 0x005c63c0
                    StoreIniInfo();
                    UpdateMusicPlayerComboBox(); // 0x00428ed2
                }
            }
        }
        return 0;
    } else if (message == 9) {
        ((CSidlScreenWnd*)(this))->StoreIniVis(); // 0x005701e0
        return 0;
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, message, data); // 0x0056e920
}
#pragma optimize("", on)
