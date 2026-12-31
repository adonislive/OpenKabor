#include "CDisplay.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x004cbe5f EQ_Columns_draw  member fn, ECX=this(ESI), void return, EBP frame

#include "EQ_TextO.h"
#include "EQ_Main.h"
struct tagRECT { int left; int top; int right; int bottom; };


extern "C" __declspec(dllimport) int __stdcall SetRect(tagRECT*, int, int, int, int); // 0x005e32b0 SetRect
extern int g_0x0063d3bc;   // FontArial20
#include "EQMisc.h"

extern int g_0x0063dc3c;       // EQ_Columns_draw_pos_mod
extern int g_0x0063d3b4;       // FontArial15
extern int g_0x0063d3b8;       // FontArial16
extern "C" EQ_Image* g_0x0079541c[]; // the image table

extern "C" char g_0x005fc66c;



#include "EQ_Columns.h"
void EQ_Columns::draw()   // 0x004cbe5f
{
    char buf[256];
    tagRECT rect;

    if (Active != 0) {
        int st = GameState;
        if (st == 1) {
            Update(); // 0x004cd581
            for (int outer = 0; outer < 0xa; outer++) {
                for (int inner = 0; inner < 0xc; inner++) {
                    int idx = Board[inner * 10 + outer].Type;
                    if (idx >= 0) {
                        SetRect(&rect, // 0x005e32b0
                            CellWidth * outer + ButtonRects[0][0] + 6,
                            CellHeight * inner + ButtonRects[0][1] + Board[inner * 10 + outer].OffsetY + 0x15,
                            0, 0);
                        g_0x0079541c[idx]->draw(&rect, 1);
                    }
                }
            }
            drawBorders(); // 0x004cc923
            sprintf(buf, "Wave: %d   Score: %d", Current.Level, Current.Score);  // 0x005c5f6c; 0x00607458
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 2, 0xa, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
            if (ActiveSpecial != 0x843) {
                g_pTextO->WriteTextHD("NEXT", ButtonRects[0][2] + 5, ButtonRects[2][3] + 5, 0xa, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c; 0x00607450
                SetRect(&rect, ButtonRects[0][2] + 5, ButtonRects[2][3] + 0x13, 0, 0); // 0x005e32b0
                g_0x0079541c[NextGem]->draw(&rect, 1);
            }
            if (ActiveSpecial != -1) {
                g_pTextO->WriteTextHD("Special", ButtonRects[0][2] + 5, ButtonRects[1][1] - CellHeight - 0x13, 0xa, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c; 0x00607448
                SetRect(&rect, ButtonRects[0][2] + 5, ButtonRects[1][1] - CellHeight - 5, 0, 0); // 0x005e32b0
                g_0x0079541c[ActiveSpecial]->draw(&rect, 1);
            }
            if (Paused != 0) {
                g_pEQMain->DisplayAutoHelpText( // 0x004891d5
                    (short)((short)ButtonRects[0][0] + 0x8c),
                    (short)((short)ButtonRects[0][1] + 0x8c),
                    "PAUSED", 0xf);   // 0x00607440
            }
        } else if (st == 0) {
            drawBorders(); // 0x004cc923
            strcpy(buf, "Welcome to EQ Gems");  // 0x005c63c0; 0x0060742c
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0xa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            strcpy(buf, "Match 3 or more blocks in a horizontal, vertical,");  // 0x005c63c0; 0x006073f8
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x19, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            strcpy(buf, "or diagonal line to score points and remove");  // 0x005c63c0; 0x006073cc
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x28, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            strcpy(buf, "those matching blocks from play.  The more");  // 0x005c63c0; 0x006073a0
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x37, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            strcpy(buf, "blocks matched at once, the higher your score.");  // 0x005c63c0; 0x00607370
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x46, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            sprintf(buf, "Match %d or more blue blocks to activate good special", 4);  // 0x005c5f6c; 0x00607338
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x69, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            sprintf(buf, "play modes, but %d or more red blocks activate bad", 3);  // 0x005c5f6c; 0x00607304
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x78, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            strcpy(buf, "special play modes.");  // 0x005c63c0; 0x006072f0
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x87, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            strcpy(buf, "Game ends when a column reaches top of playfield.");  // 0x005c63c0; 0x006072bc
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0x96, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            strcpy(buf, "Click the Start button to play.");  // 0x005c63c0; 0x0060729c
            g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 0xb4, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
        } else {
            if (st == 3) {
                sprintf(buf, "WAVE %d", Current.Level);  // 0x005c5f6c; 0x00607294
                int color3 = RandNbr() % 0x11 + 2;
                g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 0x82, ButtonRects[0][1] + 0x82, color3, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
                Update(); // 0x004cd581
            } else if (st == 4) {
                strcpy(buf, "GAME OVER");  // 0x005c63c0; 0x00607288
                int color4 = RandNbr() % 4 + 0xa;
                g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 0x73, ButtonRects[0][1] + 0x82, color4, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
                sprintf(buf, "Wave: %d   Score: %d", Current.Level, Current.Score);  // 0x005c5f6c; 0x00607458
                g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 5, ButtonRects[0][1] + 2, 0xa, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
                if (NewHighScoreIndex != -1) {
                    GameState = 2;
                    DisplayMode = 5;
                    EventTime = g_pDisplay->GameTimeMs + 0x7d0;
                }
            } else if (st == 5) {
                strcpy(buf, "HIGH SCORES");  // 0x005c63c0; 0x0060727c
                int color5 = RandNbr() % 4 + 0xa;
                g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + g_0x0063dc3c + 2, ButtonRects[0][1] + 2, color5, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
                g_0x0063dc3c++;
                if (ButtonRects[0][0] + g_0x0063dc3c + 2 > ButtonRects[0][2] - 0x5a) {
                    g_0x0063dc3c = 0;
                }
                strcpy(buf, "SCORE");  // 0x005c63c0; 0x00607274
                g_pTextO->WriteTextHD(buf, ButtonRects[0][2] - 0x8a, ButtonRects[0][1] + 0x16, 0xa, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
                strcpy(buf, "WAVE");  // 0x005c63c0; 0x0060726c
                g_pTextO->WriteTextHD(buf, ButtonRects[0][2] - 0x30, ButtonRects[0][1] + 0x16, 0xa, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
                int index = 0;
                do {
                    int color;
                    if (index == NewHighScoreIndex) {
                        color = RandNbr() % 0x11 + 2;
                    } else {
                        color = 0xa;
                    }
                    int yoff = index * 0x14 + 0x28;
                    sprintf(buf, &g_0x005fc66c, HighScores[index].Name);  // 0x005c5f6c
                    g_pTextO->WriteTextHD(buf, ButtonRects[0][0] + 2, yoff + ButtonRects[0][1], color, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
                    sprintf(buf, "%d", HighScores[index].Score);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(buf, ButtonRects[0][2] - 0x8a, yoff + ButtonRects[0][1], color, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
                    sprintf(buf, "%d", HighScores[index].Level);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(buf, ButtonRects[0][2] - 0x30, yoff + ButtonRects[0][1], color, g_FontArial15, 1); // 0x0063d3b4; 0x0049bf8c
                    index++;
                } while (index < 0xa);
            }
            if (Paused != 0) {
                g_pEQMain->DisplayAutoHelpText( // 0x004891d5
                    (short)((short)ButtonRects[0][0] + 0x8c),
                    (short)((short)ButtonRects[0][1] + 0x8c),
                    "PAUSED", 0xf);   // 0x00607440
            }
            drawBorders(); // 0x004cc923
        }
        if (GameState == 2) {
            int v = DisplayMode;
            GameState = v;
            if (v == -1) {
                GameState = 1;
            } else if (v == 3) {
                NextFrameTime = g_pDisplay->GameTimeMs + 0x7d0;
            }
        }
    }
}
