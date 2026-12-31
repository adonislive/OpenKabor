#include "EqSoundManager.h"
#include "CMusicPlayerWnd.h"
#include "Mp3Manager.h"
#include "CButtonWnd.h"
#include "CComboWnd.h"
// 0x00428f69 CMusicPlayerWnd_UpdateButtons
// MMOBUGS's list's name only (EQClasses.h:2912, void UpdateButtons(void), protected); Mac and PPC have no
// CMusicPlayerWnd. Ours: UpdateMusicPlayerControlsState. From the playlist count, the streaming status and
// FileDialogOpen it enables or disables the Play, Pause, Stop, Back, Next, Delete, Clear, Random, Save and Add buttons
// and SongSelector, then sets RandomButton's check from the shuffle setting (GetSort 0x005500f1).
// Callers: OnProcessFrame 0x00428933, WndNotification 0x0042898d (three calls).
// t5 - two distinct call sites, let tail-merger merge only CALL+cleanup



void CMusicPlayerWnd::UpdateButtons()   // 0x00428f69
{
    Mp3Manager* mp3Mgr = g_pEqSoundManager->Mp3Mgr;
    if (mp3Mgr == 0) return;

    int streamStatus = g_pEqSoundManager->Mp3Mgr->GetMusicPlaylistCount(); // 0x00550309
    int playbackState = g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status();   // 0x0055022c
    char isPlaying = (char)((playbackState == 1) ? 1 : 0);
    int status = g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status();   // 0x0055022c
    char isPaused = (char)((status == 2) ? 1 : 0);
    int loopState = g_pEqSoundManager->Mp3Mgr->GetStreamingMp3Status();   // 0x0055022c
    char notLoop = (char)((loopState == 0) ? 1 : 0);

    CXWnd* btn;
    int v;

    btn = PlayButton;
    if (btn != 0) {
        if (streamStatus > 0 && !isPlaying) v = 1; else v = 0;
        btn->IsEnabled = (char)v;
    }

    btn = PauseButton;
    if (btn != 0) {
        if (!isPlaying && isPaused == 0) v = 0; else v = 1;
        btn->IsEnabled = (char)v;
    }

    btn = StopButton;
    if (btn != 0) {
        btn->IsEnabled = (char)((notLoop == 0) ? 1 : 0);
    }

    btn = BackButton;
    if (btn != 0) {
        btn->IsEnabled = (char)((streamStatus > 0) ? 1 : 0);
    }

    btn = NextButton;
    if (btn != 0) {
        btn->IsEnabled = (char)((streamStatus > 0) ? 1 : 0);
    }

    btn = DeleteButton;
    if (btn != 0) {
        if (streamStatus > 0 && FileDialogOpen == 0) v = 1; else v = 0;
        btn->IsEnabled = (char)v;
    }

    btn = ClearButton;
    if (btn != 0) {
        if (streamStatus > 0 && FileDialogOpen == 0) v = 1; else v = 0;
        btn->IsEnabled = (char)v;
    }

    btn = RandomButton;
    if (btn != 0) {
        if (streamStatus > 0 && FileDialogOpen == 0) v = 1; else v = 0;
        btn->IsEnabled = (char)v;
    }

    btn = SaveButton;
    if (btn != 0) {
        if (streamStatus > 0 && FileDialogOpen == 0) v = 1; else v = 0;
        btn->IsEnabled = (char)v;
    }

    btn = SongSelector;
    if (btn != 0) {
        if (streamStatus > 0 && FileDialogOpen == 0) v = 1; else v = 0;
        btn->IsEnabled = (char)v;
    }

    btn = AddButton;
    if (btn != 0) {
        btn->IsEnabled = (char)((FileDialogOpen == 0) ? 1 : 0);
    }

    if (streamStatus == 0) {
        CButtonWnd* pb = RandomButton;
        if (pb == 0) return;
        pb->SetCheck((char)streamStatus); // 0x00595790
    } else {
        if (RandomButton == 0) return;
        int s = g_pEqSoundManager->Mp3Mgr->GetSort();   // 0x005500f1
        RandomButton->SetCheck(!(s - 1)); // 0x00595790
    }
}
