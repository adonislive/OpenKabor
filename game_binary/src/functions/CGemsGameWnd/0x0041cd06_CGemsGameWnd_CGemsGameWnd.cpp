#include "CXWnd.h"
#include "CLabel.h"
#include "CGemsGameWnd.h"
#include "CSpellGemWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSidlManager.h"
// 0x0041cd06 CGemsGameWnd_CGemsGameWnd __thiscall RET 4, __EH_prolog SEH, this=ESI
// Twin: CSpellBookWnd_CSpellBookWnd (573B), CLootWnd_CLootWnd (320B)



#include "CXStr.h"

#include "CTextureAnimation.h"


#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0041cd06 CGemsGameWnd::CGemsGameWnd
CGemsGameWnd::CGemsGameWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("GemsGameWnd"))   // 0x005fd154
{
    GameActive = 0;
    // (the compiler's vptr store, ??_7CGemsGameWnd 0x005e5260; was the raw number *(int*)this = 0x5e5260 here)
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        StartButton = (CButtonWnd*)GetChildItem(CXStr("GGW_StartButton"));   // 0x005fd144
        DoneButton = (CButtonWnd*)GetChildItem(CXStr("GGW_DoneButton"));   // 0x005fd134
        Instructions = (CLabel*)GetChildItem(CXStr("GGW_Instructions"));   // 0x005fd120
        Instructions2 = (CLabel*)GetChildItem(CXStr("GGW_Instructions2"));   // 0x005fd10c
        Instructions3 = (CLabel*)GetChildItem(CXStr("GGW_Instructions3"));   // 0x005fd0f8
        Paused = (CLabel*)GetChildItem(CXStr("GGW_Paused"));   // 0x005fd0ec
        LargeWave = (CLabel*)GetChildItem(CXStr("GGW_LargeWave"));   // 0x005fd0dc
        LargeWaveNbr = (CLabel*)GetChildItem(CXStr("GGW_LargeWaveNbr"));   // 0x005fd0c8
        Score = (CLabel*)GetChildItem(CXStr("GGW_Score"));   // 0x005fd0bc
        ScoreNbr = (CLabel*)GetChildItem(CXStr("GGW_ScoreNbr"));   // 0x005fd0ac
        Wave = (CLabel*)GetChildItem(CXStr("GGW_Wave"));   // 0x005fd0a0
        WaveNbr = (CLabel*)GetChildItem(CXStr("GGW_WaveNbr"));   // 0x005fd094
        GameOver = (CLabel*)GetChildItem(CXStr("GGW_GameOver"));   // 0x005fd084
        HighScores = (CLabel*)GetChildItem(CXStr("GGW_HighScores"));   // 0x005fd074
        ScoreHeader = (CLabel*)GetChildItem(CXStr("GGW_ScoreHeader"));   // 0x005fd064
        WaveHeader = (CLabel*)GetChildItem(CXStr("GGW_WaveHeader"));   // 0x005fd054
        Next = (CLabel*)GetChildItem(CXStr("GGW_Next"));   // 0x005fd048
        Special = (CLabel*)GetChildItem(CXStr("GGW_Special"));   // 0x005fd03c

        int i = 0;
        do {
            char buf[0x200];
            sprintf(buf, "GGW_HighName%d", i);  // 0x005c5f6c; 0x005fd02c
            HighName[i] = (CLabel*)GetChildItem(CXStr(buf));
            sprintf(buf, "GGW_HighScore%d", i);  // 0x005c5f6c; 0x005fd01c
            HighScore[i] = (CLabel*)GetChildItem(CXStr(buf));
            sprintf(buf, "GGW_HighWave%d", i);  // 0x005c5f6c; 0x005fd00c
            HighWave[i] = (CLabel*)GetChildItem(CXStr(buf));
            i++;
        } while (i < 10);

        int gv = GetChildItem(CXStr("GGW_GameView"));   // 0x005fcffc
        GameView = (CSidlScreenWnd*)gv;
        if (gv != 0) {
            GameView->WindowStyleFlags &= ~0x800;
            GameView->Fades = 0;
            if ((int)HighScores != 0) {
                HighScores->ParentWnd = GameView;
                HighScores->ClipToParent = 1;
            }
        }

        CTextureAnimation* found = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr("A_SpellGems")));   // 0x00809dbc; 0x005fcff0
        GemAnim = new CTextureAnimation();
        *GemAnim = *found;

        int gem = GetChildItem(CXStr("GGW_SpellGem"));   // 0x005fcfe0
        BgFrameAnim = ((CSpellGemWnd*)gem)->GemTemplate.Background;
        HighlightAnim = ((CSpellGemWnd*)gem)->GemTemplate.Highlight;
        GemOffsetX = ((CSpellGemWnd*)gem)->spellIconOffsetX;
        GemOffsetY = ((CSpellGemWnd*)gem)->spellIconOffsetY;
        GemWidth = ((CXWnd*)gem)->Location.right - ((CXWnd*)gem)->Location.left;
        GemHeight = ((CXWnd*)gem)->Location.bottom - ((CXWnd*)gem)->Location.top;
        ColorAlpha[0] = 0xff;
        ColorBg[0] = 0xff5242de;

        int k = 1;
        int v = 0xea;
        do {
            ColorBg[k] = 0xffde2121;
            ColorAlpha[k] = v;
            v -= 0x15;
            k++;
        } while (v > 0x18);

        Init();   // 0x0041d1bf
    }
}
