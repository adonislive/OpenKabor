#include <stdio.h>  // sprintf (the real C runtime header)
#include "CXWnd.h"
#include "CXPoint.h"
#include "CGemsGameWnd.h"
#include "CLabel.h"
// 0x0041e6f2 CGemsGameWnd_UpdateDisplay (monster) - t2
// Mac (__ZN12CGemsGameWnd13UpdateDisplayEv), PPC (UpdateDisplay__12CGemsGameWndFv) and MMOBUGS's list (EQClasses.h:2007); ours:
// UpdateGemsGameWindowUI. It writes the score and the wave, and shows or hides every label and the high-score table by the
// game state. Callers: Activate 0x0041d272, OnProcessFrame 0x0041d753, WndNotification 0x0041d7ff, SetPause
// 0x0041d88a, TogglePause 0x0041d930.
// experiment: force rect[2] (right) to materialize into a register instead of folding into cmp
// this=ESI, EBP frame, CXStr-byval SetWindowText idiom (vtable +0xEC)


#include "CXStr.h"

#define VF virtual void
#undef VF



#pragma optimize("y", off)
void CGemsGameWnd::UpdateDisplay()   // 0x0041e6f2
{
    char formatBuffer[256];
    int rectBuffer[4];
    char textBuffer[32];

    sprintf(formatBuffer, "%d", Current.Score);  // 0x005c5f6c; 0x005fb348
    if ((CXWnd*)ScoreNbr) {
        ((CXWnd*)ScoreNbr)->SetWindowTextA(CXStr((const char*)((int)formatBuffer)));
        ((CXWnd*)ScoreNbr)->Show(GameState != 0, 1); // 0x00572310
    }
    sprintf(textBuffer, "%d", Current.Level);  // 0x005c5f6c; 0x005fb348
    if ((CXWnd*)WaveNbr) {
        ((CXWnd*)WaveNbr)->SetWindowTextA(CXStr((const char*)((int)textBuffer)));
        ((CXWnd*)WaveNbr)->Show(GameState != 0, 1); // 0x00572310
    }

    CXWnd* w = (CXWnd*)Paused;
    if (GameState == 1) {
        if (w) (w)->Show(IsPaused, 1); // 0x00572310
        if ((CXWnd*)Next)
            ((CXWnd*)Next)->Show((ActiveSpecial != 0x1c) ? (GameState == 1) : 0, 1); // 0x00572310
        if ((CXWnd*)Special)
            ((CXWnd*)Special)->Show((ActiveSpecial != -1) ? (GameState == 1) : 0, 1); // 0x00572310
    } else {
        if (w) {
            if (GameState != 0) (w)->Show(IsPaused, 1); // 0x00572310
            else w->Show(0, 1); // 0x00572310
        }
        if ((CXWnd*)Next) ((CXWnd*)Next)->Show(0, 1); // 0x00572310
        if ((CXWnd*)Special) ((CXWnd*)Special)->Show(0, 1); // 0x00572310
    }

    if ((CXWnd*)LargeWave) ((CXWnd*)LargeWave)->Show(GameState == 3, 1); // 0x00572310
    if ((CXWnd*)LargeWaveNbr) {
        ((CXWnd*)LargeWaveNbr)->SetWindowTextA(CXStr((const char*)((int)textBuffer)));
        ((CXWnd*)LargeWaveNbr)->Show(GameState == 3, 1); // 0x00572310
    }
    if ((CXWnd*)GameOver) ((CXWnd*)GameOver)->Show(GameState == 4, 1); // 0x00572310
    if ((CXWnd*)Instructions) ((CXWnd*)Instructions)->Show(GameState == 0, 1); // 0x00572310
    if ((CXWnd*)Instructions2) ((CXWnd*)Instructions2)->Show(GameState == 0, 1); // 0x00572310
    if ((CXWnd*)Instructions3) ((CXWnd*)Instructions3)->Show(GameState == 0, 1); // 0x00572310

    char bFlag = (char)(GameState == 5);
    if ((CXWnd*)HighScores) {
        if (bFlag) {
            int* rect = (int*)(&((CXWnd*)GameView)->GetRelativeRect()); // 0x005750c0
            int left = rect[0];
            int top = rect[1];
            int right = rect[2];
            int f = ScrollOffset;
            if (left + f >= (right ? right : right)) ScrollOffset = -0x78;
            else ScrollOffset = f + 3;
            ((CXWnd*)(CXWnd*)HighScores)->Move(CXPoint(left + f, top + 5)); // 0x00573560
        }
        ((CXWnd*)HighScores)->Show(bFlag, 1); // 0x00572310
    }
    if ((CXWnd*)ScoreHeader) ((CXWnd*)ScoreHeader)->Show(bFlag, 1); // 0x00572310
    if ((CXWnd*)WaveHeader) ((CXWnd*)WaveHeader)->Show(bFlag, 1); // 0x00572310

    int counter = 0;
    do {
        unsigned int windowColor;
        if (counter == NewHighScoreIndex) {
            int idx = (int)Anim;
            windowColor = ((unsigned int)ColorAlpha[idx] << 24) | 0xffffff;
            float t = Anim + 0.2f;
            Anim = t;
            if (t >= 11.0f) Anim = 0.0f;
        } else {
            windowColor = 0xffffffff;
        }
        if (HighName[counter]) {
            HighName[counter]->SetWindowTextA(CXStr((const char*)((int)HighScoreEntries[counter].Name)));
            HighName[counter]->TextColor = windowColor;
            ((CXWnd*)(HighName[counter]))->Show(bFlag, 1); // 0x00572310
        }
        if (HighScore[counter]) {
            sprintf(formatBuffer, "%d", HighScoreEntries[counter].Score);  // 0x005c5f6c; 0x005fb348
            HighScore[counter]->SetWindowTextA(CXStr((const char*)((int)formatBuffer)));
            HighScore[counter]->TextColor = windowColor;
            ((CXWnd*)(HighScore[counter]))->Show(bFlag, 1); // 0x00572310
        }
        if (HighWave[counter]) {
            sprintf(formatBuffer, "%d", HighScoreEntries[counter].Level);  // 0x005c5f6c; 0x005fb348
            HighWave[counter]->SetWindowTextA(CXStr((const char*)((int)formatBuffer)));
            HighWave[counter]->TextColor = windowColor;
            ((CXWnd*)(HighWave[counter]))->Show(bFlag, 1); // 0x00572310
        }
        counter++;
    } while (counter < 10);
}
#pragma optimize("y", on)
