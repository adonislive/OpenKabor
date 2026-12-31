#include "EQ_Main10.h"
#include "EQ_Main18.h"
#include <string.h>  // strcmp, strcpy, strlen (the real C runtime header)
extern int g_0x00602240; // chat loop index store
extern int g_0x006256e8; // uiWindowWidth
extern int g_0x007986b0; // maxHotbarButtons
extern int g_0x007986b4; // chatLineSpacing
extern int g_0x007b9190; // chat line array base (take address); one name for all four blocks
extern int g_0x00809430; // width accumulator scratch
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0049a6e7 EQ_TextIO_draw

#include "EQ_Overlay.h"
#include "EQ_TextO.h"
#include "EQ_TextIO.h"
struct RECT_t { int left, top, right, bottom; };

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_t*, int, int, int, int);

#include "EQ_Main.h"
extern "C" unsigned char g_0x00798598;   // defaultChatChannel
extern "C" char g_0x0079856c;   // InChatMode
extern int  g_0x0063d3ac, g_0x0063d3b0, g_0x0063d3b4, g_0x0063d3b8, g_0x0063d3bc; // fonts
extern "C" int  g_0x00809448, g_0x0080944c, g_0x00809450, g_0x00809454, g_0x00809458; // width tables
extern "C" char g_0x0079859c[64]; // input text buffer

extern "C" void  DrawHits();                       // 0x00501483; DrawHits

struct EQ_Image_v { int handle; RECT_t rect; };   // the image fields as this function writes them (EQ_Image.h has Unknown000 only)
extern "C" EQ_Image_v* g_0x00795584;
extern "C" EQ_Image_v* g_0x007957a8;
extern "C" EQ_Image_v* g_0x007957a0;
extern "C" EQ_Image_v* g_0x007957a4;
extern "C" EQ_Image_v* g_0x00795754;
extern "C" EQ_Image_v* g_0x00795758;
extern "C" EQ_Image_v* g_0x0079575c;

       // GetLangDesc, thiscall
#include "CEverQuest.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b



void EQ_TextIO::draw(char* text)   // 0x0049a6e7
{
    char langBuf[2112];
    char visBuf[2112];
    RECT_t r18, r34, local54;
    int i;

    if (IsActive() == 0) // 0x0049cdab
        return;
    int scr = g_ScreenMode;
    if (scr == 3)
        return;
    if (scr == 2) {
        InitializeOverlayProperties_t* cr = &g_pEQMain->ChatWin;
        cr->Changed = 0;
        if (cr->Visible == 0)
            return;
    }

    if (InputActive) {
        // ---- A block: image / langdesc / channel ----
        SetRect(&g_0x00795584->rect, 0x6f, 0x140, 0x20a, 0x1e0);
        g_0x00795584->handle = g_pEQMain->OverlayHandle;
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)(&g_0x00795584->rect)), 1);

        SetRect(&r18, 0, 0, 0x15c, 0xa0);
        SetRect(&r34, 0x8a, 0x140, 0x280, 0x1e0);
        drawPartial(g_pMain18->OverlayHandle, (int)(&r18), (int)(&r34), 1); // 0x0046a173

        char* s = g_pEverQuest->GetLangDesc(Languages[g_DefaultLanguage]); // 0x0052d997
        strcpy(langBuf, s);  // 0x005c63c0
        int sum = 0;
        int len = strlen(langBuf);  // 0x005c69d0
        for (i = 0; i < len; i++) {
            if (langBuf[i] > 0)
                sum += *(int*)(g_0x00809458 + langBuf[i] * 4);
        }
        int x = 0x136 - (sum >> 1);
        if (x < 0)
            x = 0;
        g_pTextO->WriteTextHD(langBuf, x, ScrollUpRect[1], 0x14, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c

        if (g_DefaultChannel != 8) {
            SetRect(&r18, 0xb7, 0x192, 0xc1, 0x19c);
            SetRect(&r34, 0x2d, 0x6e, 0x37, 0x78);
            drawPartial(g_pMain18->OverlayHandle, (int)(&r34), (int)(&r18), 1); // 0x0046a173
        }
        if (g_DefaultChannel == 2) {
            SetRect(&r18, 0x2d, 0x52, 0x37, 0x5c);
            SetRect(&r34, 0xb7, 0x1a0, 0xc1, 0x1aa);
            drawPartial(g_pMain18->OverlayHandle, (int)(&r18), (int)(&r34), 1); // 0x0046a173
        }
        if (g_DefaultChannel == 7) {
            SetRect(&r18, 0x2d, 0x52, 0x37, 0x5c);
            SetRect(&r34, 0xb7, 0x1ae, 0xc1, 0x1b8);
            drawPartial(g_pMain18->OverlayHandle, (int)(&r18), (int)(&r34), 1); // 0x0046a173
        }
        if (g_DefaultChannel == 5) {
            SetRect(&r18, 0x2d, 0x52, 0x37, 0x5c);
            SetRect(&r34, 0x1bd, 0x192, 0x1c7, 0x19c);
            drawPartial(g_pMain18->OverlayHandle, (int)(&r18), (int)(&r34), 1); // 0x0046a173
        }
        if (g_DefaultChannel == 4) {
            SetRect(&r18, 0x2d, 0x52, 0x37, 0x5c);
            SetRect(&r34, 0x1bd, 0x1a0, 0x1c7, 0x1aa);
            drawPartial(g_pMain18->OverlayHandle, (int)(&r18), (int)(&r34), 1); // 0x0046a173
        }
        if (g_DefaultChannel == 0) {
            SetRect(&r18, 0x2d, 0x52, 0x37, 0x5c);
            SetRect(&r34, 0x1bd, 0x1ae, 0x1c7, 0x1b8);
            drawPartial(g_pMain18->OverlayHandle, (int)(&r18), (int)(&r34), 1); // 0x0046a173
        }
        g_pTextO->WriteTextHD(g_DefaultChannelTell, ChannelRect[0] + 2, ChannelRect[1], 0x14, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        return;
    }

    // ---- B block ----
    ChatTextX = 0x9b;
    ChatTextY = 0x1ab;
    InputAltX = 0x9b;
    InputY = 0x1c2;

    int sm = g_ScreenMode;
    int font = g_FontArial14;   // 0x0063d3b0
    int widthTable = g_0x0080944c;
    int lineHeight = 0xc;
    int lineSpacing;
    int rectH;
    if (sm == 2) {
        switch (g_ChatFontSize) {
        case 1: widthTable = g_0x0080944c; font = g_FontArial14; lineHeight = 0xc;  break;   // 0x0063d3b0
        case 2: widthTable = g_0x00809450; font = g_FontArial15;   lineHeight = 0xd;  break;   // 0x0063d3b4
        case 3: widthTable = g_0x00809454; font = g_FontArial16;   lineHeight = 0xf;  break;   // 0x0063d3b8
        case 4: widthTable = g_0x00809458; font = g_FontArial20;   lineHeight = 0x10; break;   // 0x0063d3bc
        case 5: widthTable = g_0x00809458; font = g_FontArial20; lineHeight = 0x11; break;   // 0x0063d3bc
        case 0: widthTable = g_0x00809448; font = g_FontArial12;   lineHeight = 0xb;  break;   // 0x0063d3ac
        default: break;
        }
    }
    lineSpacing = 0xc;
    int minY = 0x118;

    if (sm == 2) {
        g_0x007986b0 = 0x19;
        NeedsRedraw = 1;
        InitializeOverlayProperties_t* cp;
        cp = &g_pEQMain->ChatWin;
        cp->Changed = 0;
        int rectL = cp->X;
        cp = &g_pEQMain->ChatWin;
        cp->Changed = 0;
        int rectT = cp->Y;
        cp = &g_pEQMain->ChatWin;
        cp->Changed = 0;
        int rectW = cp->Width;
        cp = &g_pEQMain->ChatWin;
        cp->Changed = 0;
        rectH = cp->Height;

        lineSpacing = g_ChatLineSpacing + lineHeight;   // 0x007986b4
        if (lineSpacing < lineHeight)
            lineSpacing = lineHeight;
        minY = rectT + 2;

        int right = rectW + rectL;
        SetRect((RECT_t*)&WindowRect[0], rectL, rectT, right, rectH + rectT);
        SetRect((RECT_t*)&DestRect[0], rectL, rectT, right, rectH + rectT);
        SetRect(&local54, right - 0xd, rectT, right - 0xc, rectH + rectT);

        int y82 = rectH - (lineSpacing << 1) - lineHeight;
        ChatTextX = (short)(rectL + 0x10);
        ChatTextY = (short)(y82 + rectT - 4);
        InputAltX = (short)(rectL + 0x20);
        InputY = (short)(rectH + rectT - 0x14);

        int handle;
        // loop1 (H): r18={15c,160,3e8,3e8} span=164-15c
        { int remaining = WindowRect[2] - WindowRect[0];
        r18.top = WindowRect[1]; r18.left = WindowRect[0]; r18.right = 0x3e8; r18.bottom = 0x3e8;
        while (remaining > 0) { rectH = remaining; if (remaining > 0xc8) rectH = 0xc8; SetRect(&r34, 0x70, 0x1de, rectH + 0x71, 0x1df); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.left += rectH; } } // 0x0046a109
        // loop2 (H): r18={15c,168,3e8,3e8} span=164-15c
        { int remaining = WindowRect[2] - WindowRect[0];
        r18.left = WindowRect[0]; r18.right = 0x3e8; r18.top = WindowRect[3]; r18.bottom = 0x3e8;
        while (remaining > 0) { rectH = remaining; if (remaining > 0xc8) rectH = 0xc8; SetRect(&r34, 0x70, 0x1de, rectH + 0x71, 0x1df); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.left += rectH; } } // 0x0046a109
        // loop3 (V): r18={15c,160,3e8,3e8} span=168-160
        { int remaining = WindowRect[3] - WindowRect[1];
        r18.left = WindowRect[0]; r18.right = 0x3e8; r18.top = WindowRect[1]; r18.bottom = 0x3e8;
        while (remaining > 0) { rectH = remaining; if (remaining > 0x64) rectH = 0x64; SetRect(&r34, 0x13f, 0x102, 0x140, rectH + 0x103); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.top += rectH; } } // 0x0046a109
        // loop4 (V): r18={164,160,3e8,3e8} span=168-160
        { int remaining = WindowRect[3] - WindowRect[1];
        r18.left = WindowRect[2]; r18.right = 0x3e8; r18.top = WindowRect[1]; r18.bottom = 0x3e8;
        while (remaining > 0) { rectH = remaining; if (remaining > 0x64) rectH = 0x64; SetRect(&r34, 0x13f, 0x102, 0x140, rectH + 0x103); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.top += rectH; } } // 0x0046a109
        // loop5 (V): r18={l54.left,l54.top,3e8,3e8} span=l54.bottom-l54.top
        { int remaining = local54.bottom - local54.top;
        r18.left = local54.left; r18.top = local54.top; r18.right = 0x3e8; r18.bottom = 0x3e8;
        while (remaining > 0) { rectH = remaining; if (remaining > 0x64) rectH = 0x64; SetRect(&r34, 0x13f, 0x102, 0x140, rectH + 0x103); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.top += rectH; } } // 0x0046a109
        // loop6 (V): r18={e4,e0,e4,e8} span=e8-e0
        { int b6 = MoveHandleRect[3];
        int remaining = b6 - MoveHandleRect[1];
        r18.left = MoveHandleRect[2]; r18.right = MoveHandleRect[2]; r18.bottom = b6; r18.top = MoveHandleRect[1];
        while (remaining > 0) { rectH = remaining; if (remaining > 0x64) rectH = 0x64; SetRect(&r34, 0x13f, 0x102, 0x140, rectH + 0x103); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.top += rectH; } } // 0x0046a109
        // loop7 (H): r18={dc,e8,e4,e8} span=e4-dc
        { int remaining = MoveHandleRect[2] - MoveHandleRect[0];
        r18.right = MoveHandleRect[2]; r18.left = MoveHandleRect[0]; r18.top = MoveHandleRect[3]; r18.bottom = MoveHandleRect[3];
        while (remaining > 0) { rectH = remaining; if (remaining > 0xc8) rectH = 0xc8; SetRect(&r34, 0x70, 0x1de, rectH + 0x71, 0x1df); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.left += rectH; } } // 0x0046a109
        // loop8 (V): r18={ec,f0,ec,f8} span=f8-f0
        { int b8 = ResizeHandleRect[3];
        int remaining = b8 - ResizeHandleRect[1];
        r18.left = ResizeHandleRect[0]; r18.right = ResizeHandleRect[0]; r18.bottom = b8; r18.top = ResizeHandleRect[1];
        while (remaining > 0) { rectH = remaining; if (remaining > 0x64) rectH = 0x64; SetRect(&r34, 0x13f, 0x102, 0x140, rectH + 0x103); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.top += rectH; } } // 0x0046a109
        // loop9 (H): r18={ec,f0,f4,f0} span=f4-ec
        { int remaining = ResizeHandleRect[2] - ResizeHandleRect[0];
        r18.right = ResizeHandleRect[2]; r18.left = ResizeHandleRect[0]; r18.top = ResizeHandleRect[1]; r18.bottom = ResizeHandleRect[1];
        while (remaining > 0) { rectH = remaining; if (remaining > 0xc8) rectH = 0xc8; SetRect(&r34, 0x70, 0x1de, rectH + 0x71, 0x1df); drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)(&r18)); if (rectH < 1) rectH = 1; remaining -= rectH; r18.left += rectH; } } // 0x0046a109

        SetRect(&r34, 0x124, 0xcd, 0x132, 0xe1);
        drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)((RECT_t*)&ScrollUpRect[0])); // 0x0046a109
        SetRect(&r34, 0x133, 0xcd, 0x141, 0xe1);
        drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)((RECT_t*)&ScrollDownRect[0])); // 0x0046a109
        SetRect(&r34, 0x134, 0xe6, 0x140, 0xf2);
        drawExplicit(g_pMain10->OverlayHandle, (int)(&r34), (int*)((RECT_t*)&ThumbDestRect[0])); // 0x0046a109
    } else {
        g_0x007986b0 = 0xb;
        int anim = NeedsRedraw;
        if (anim != 0) {
            if (anim > 3) NeedsRedraw = 0;
            else { NeedsFullRedraw = 1; NeedsRedraw = anim + 1; }
        }
        if (NeedsFullRedraw == 0)
            return;
        SetRect((RECT_t*)&DestRect[0], 0x78, 0x14a, 0x20a, 0x1d9);
        SetRect(&g_0x00795584->rect, 0x6f, 0x140, 0x20a, 0x1e0);
        g_0x00795584->handle = g_pEQMain->OverlayHandle;
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)(&g_0x00795584->rect)), 1);
        ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)((int*)((RECT_t*)&ThumbDestRect[0])), 1);
        if (PressedButton == 0) {
            SetRect(&r18, ScrollUpRect[0], ScrollUpRect[1] - 1, ScrollUpRect[2], ScrollUpRect[3]);
            ((EQ_Image*)(g_0x007957a0))->draw((tagRECT*)((int*)(&r18)), 1);
        }
        if (PressedButton == 1) {
            ((EQ_Image*)(g_0x007957a4))->draw((tagRECT*)((int*)((RECT_t*)&ScrollDownRect[0])), 1);
        }
    }

    // ---- shared chat-line section ----
    int* p;
    if (g_0x0079856c != 0) {
        if (InputSlide == 0) {
            /*p*/
            for (i = 0; i < g_0x007986b0; i++) {
                if (ChatTextY + (2 - i) * lineSpacing < minY) { g_0x00602240 = i; goto afterChat; }
                if ((&g_0x007b9190)[i] != 0 && strcmp((char*)(&g_0x007b9190)[i], "@") != 0) {  // 0x005c6940; 0x005fc4e8
                    if (g_ScreenMode == 2 && *(short*)(&g_0x007b9190)[i + 0x19] == 0)
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY + (2 - i) * lineSpacing, 0xa, font, 1); // 0x0049bf8c
                    else
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY + (2 - i) * lineSpacing, *(short*)(&g_0x007b9190)[i + 0x19], font, 1); // 0x0049bf8c
                }
            }
        } else {
            /*p*/
            for (i = 0; i < g_0x007986b0 - 2; i++) {
                if (ChatTextY - i * lineSpacing < minY) { g_0x00602240 = i; goto afterChat; }
                if ((&g_0x007b9190)[i] != 0 && strcmp((char*)(&g_0x007b9190)[i], "@") != 0) {  // 0x005c6940; 0x005fc4e8
                    if (g_ScreenMode == 2 && *(short*)(&g_0x007b9190)[i + 0x19] == 0)
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY - i * lineSpacing, 0xa, font, 1);  // 0x0049bf8c
                    else
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY - i * lineSpacing, *(short*)(&g_0x007b9190)[i + 0x19], font, 1);  // 0x0049bf8c
                }
            }
        }
    } else {
        if (InputSlide == 1) {
            /*p*/
            for (i = 0; i < g_0x007986b0; i++) {
                if (ChatTextY + (2 - i) * lineSpacing < minY) { g_0x00602240 = i; goto afterChat; }
                if ((&g_0x007b9190)[i] != 0 && strcmp((char*)(&g_0x007b9190)[i], "@") != 0) {  // 0x005c6940; 0x005fc4e8
                    if (g_ScreenMode == 2 && *(short*)(&g_0x007b9190)[i + 0x19] == 0)
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY + (2 - i) * lineSpacing, 0xa, font, 1);  // 0x0049bf8c
                    else
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY + (2 - i) * lineSpacing, *(short*)(&g_0x007b9190)[i + 0x19], font, 1);  // 0x0049bf8c
                }
            }
        } else {
            /*p*/
            for (i = 0; i < g_0x007986b0 - 2; i++) {
                if (ChatTextY - i * lineSpacing < minY) { g_0x00602240 = i; goto afterChat; }
                if ((&g_0x007b9190)[i] != 0 && strcmp((char*)(&g_0x007b9190)[i], "@") != 0) {  // 0x005c6940; 0x005fc4e8
                    if (g_ScreenMode == 2 && *(short*)(&g_0x007b9190)[i + 0x19] == 0)
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY - i * lineSpacing, 0xa, font, 1);  // 0x0049bf8c
                    else
                        g_pTextO->WriteTextHD((char*)(&g_0x007b9190)[i], ChatTextX - 5, ChatTextY - i * lineSpacing, *(short*)(&g_0x007b9190)[i + 0x19], font, 1);  // 0x0049bf8c
                }
            }
        }
    }
afterChat:

    if (g_ScreenMode != 2) {
        if (InputSlide == 1)
            ((EQ_Image*)(g_0x00795754))->draw((tagRECT*)((int*)((RECT_t*)&InputSlideRect[0])), 1);
        if (InputSlide == 2)
            ((EQ_Image*)(g_0x00795758))->draw((tagRECT*)((int*)((RECT_t*)&InputSlideRect[0])), 1);
        if (InputSlide == 3)
            ((EQ_Image*)(g_0x0079575c))->draw((tagRECT*)((int*)((RECT_t*)&InputSlideRect[0])), 1);
    }

    int clampW = g_0x006256e8;
    if (clampW > 0x260)
        clampW = 0x260;

    if (g_0x0079856c == 0 && InputSlide == 3) {
        char* src = text;
        g_0x00809430 = 0;
        if (src != 0) {
            int line = CursorMax;
            int count = 0;
            int idx = line;
            if (line >= CursorPos) {
                do {
                    g_0x00809430 = 0;
                    count = 0;
                    idx = line;
                    if (line >= 0) {
                        for (;;) {
                            char c = src[idx];
                            if (c > 0) g_0x00809430 += *(int*)(widthTable + c * 4);
                            if (g_0x00809430 >= clampW) break;
                            count++;
                            idx--;
                            if (idx < 0) break;
                        }
                    }
                    if (idx <= CursorPos) { CursorMax = line; break; }
                    line += -1 - ((idx - CursorPos) / 2);
                } while (line >= 0);
            }
            if (idx < 0) idx = 0;
            else if (idx > line) idx = line;
            if (count > 0) strncpy_terminated(visBuf, src + idx, count);   // 0x004ef43b
            else visBuf[0] = 0;

            if (g_ScreenMode == 2)
                g_pTextO->WriteTextHD(visBuf, ChatTextX - 0xa, InputY, 0xa, font, 1); // 0x0049bf8c
            else
                g_pTextO->WriteTextHD(visBuf, InputAltX - 0xf, InputY, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

            int rem = CursorPos - idx;
            if (rem < 0) rem = 0;
            int vlen = strlen(visBuf);  // 0x005c69d0
            if (rem > vlen) rem = vlen;
            g_0x00809430 = 0;
            int k;
            for (k = 0; k < rem; k++) {
                char c = visBuf[k];
                if (c > 0) g_0x00809430 += *(int*)(widthTable + c * 4);
            }
        }
        if (g_ScreenMode == 2)
            g_pTextO->WriteTextHD("-", ChatTextX + g_0x00809430 - 0xa, InputY + 5, 0xa, font, 1); // 0x0049bf8c; 0x006022ac
        else
            g_pTextO->WriteTextHD("-", InputAltX + g_0x00809430 - 0xf, InputY + 5, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x006022ac
    }

    DrawHits();   // 0x00501483
}
