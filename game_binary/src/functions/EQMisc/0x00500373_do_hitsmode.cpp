// Left on purpose (measured): the viewport's top and bottom (g_viewport_top / g_viewport_bottom, EQMisc.h) are read here
// from 0x00798540 + 0xA / + 0xE; through those aliases (their own base symbols) the object's first code section is 2630 bytes, not 2631.
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
// 0x00500373 /hitsmode

#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <string.h>  // _stricmp (the real C runtime header)


#include "EQMisc.h"

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_hitsmode
// 0x00500373
void do_hitsmode(EQPlayer* player, char* args)
{
    int xCoord, showBg, textSize, showHeader, alwaysShow, count, yCoord, textMode, bgWidth, target;
    char scratch[64], w_mode[64], w_target[64], w_count[64], w_showHdr[64], w_y[64], w_showBg[64], w_size[64], w_bgw[64], w_x[64], w_always[64];
    xCoord = -1;
    yCoord = -1;
    count = -1;
    textSize = -1;
    showHeader = -1;
    showBg = -1;
    bgWidth = -1;
    alwaysShow = -1;
    target = 0x40;

    if (args == 0) goto help;
    if (*args == 0) goto help;

    args = g_pEverQuest->GrabFirstWord2(args, w_target, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_mode, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_x, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_y, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_count, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_size, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_showHdr, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_showBg, 0x40); // 0x00545b0f
    args = g_pEverQuest->GrabFirstWord2(args, w_bgw, 0x40); // 0x00545b0f
    g_pEverQuest->GrabFirstWord2(args, w_always, 0x40); // 0x00545b0f

    if (_stricmp(w_target, "my") == 0) {  // 0x005ca3d0; 0x0060e37c
        target = 0;
    } else if (_stricmp(w_target, "me") == 0) {  // 0x005ca3d0; 0x0060e378
        target = 1;
    } else if (_stricmp(w_target, "other") == 0) {  // 0x005ca3d0; 0x0060e370
        target = 2;
    } else {
        goto help;
    }

    if (_stricmp(w_mode, "off") == 0) {  // 0x005ca3d0; 0x005fb3a0
        textMode = 0;
    } else if (_stricmp(w_mode, "on") == 0) {  // 0x005ca3d0; 0x006016e4
        textMode = 1;
    } else {
        if (is_number((char*)(w_x)))       xCoord     = atoi(w_x);  // 0x005c67f6
        if (is_number((char*)(w_y)))       yCoord     = atoi(w_y);  // 0x005c67f6
        if (is_number((char*)(w_count)))   count      = atoi(w_count);  // 0x005c67f6
        if (is_number((char*)(w_size)))    textSize   = atoi(w_size);  // 0x005c67f6
        if (is_number((char*)(w_showHdr))) showHeader = atoi(w_showHdr);  // 0x005c67f6
        if (is_number((char*)(w_showBg)))  showBg     = atoi(w_showBg);  // 0x005c67f6
        if (is_number((char*)(w_bgw)))     bgWidth    = atoi(w_bgw);  // 0x005c67f6
        if (is_number((char*)(w_always)))  alwaysShow = atoi(w_always);  // 0x005c67f6

        if (xCoord < 0 || xCoord > (int)g_viewport_right) {
            switch (target) {
            case 0: xCoord = MyHits.X; break;
            case 1: xCoord = OtherHitsMe.X; break;
            case 2: xCoord = OtherHitsOther.X; break;
            }
        }
        if (yCoord < 0 || yCoord > (int)(*(short*)((unsigned char*)&g_0x00798540 + 0xe))) {   // g_viewport_bottom, read from 0x00798540 on purpose (the label at the top of the file)
            switch (target) {
            case 0: yCoord = MyHits.Y; break;
            case 1: yCoord = OtherHitsMe.Y; break;
            case 2: yCoord = OtherHitsOther.Y; break;
            }
        }
        if (count < 1 || count > 10) {
            switch (target) {
            case 0: count = MyHits.Count; break;
            case 1: count = OtherHitsMe.Count; break;
            case 2: count = OtherHitsOther.Count; break;
            }
        }
        if (textSize < 0 || textSize > 2) {
            switch (target) {
            case 0: textSize = MyHits.FontSize; break;
            case 1: textSize = OtherHitsMe.FontSize; break;
            case 2: textSize = OtherHitsOther.FontSize; break;
            }
        }
        if (showHeader != 0 && showHeader != 1) {
            switch (target) {
            case 0: showHeader = MyHits.ShowHeader; break;
            case 1: showHeader = OtherHitsMe.ShowHeader; break;
            case 2: showHeader = OtherHitsOther.ShowHeader; break;
            }
        }
        if (showBg != 0 && showBg != 1) {
            switch (target) {
            case 0: showBg = MyHits.ShowBG; break;
            case 1: showBg = OtherHitsMe.ShowBG; break;
            case 2: showBg = OtherHitsOther.ShowBG; break;
            }
        }
        if (bgWidth < 1 && bgWidth > (int)g_viewport_right - xCoord) {
            switch (target) {
            case 0: showBg = MyHits.BGWidth; break;
            case 1: showBg = OtherHitsMe.BGWidth; break;
            case 2: showBg = OtherHitsOther.BGWidth; break;
            }
        }
        if (alwaysShow != 0 && alwaysShow != 1) {
            switch (target) {
            case 0: alwaysShow = MyHits.AlwaysDraw; break;
            case 1: alwaysShow = OtherHitsMe.AlwaysDraw; break;
            case 2: alwaysShow = OtherHitsOther.AlwaysDraw; break;
            }
        }

        if (_stricmp(w_mode, "M2") == 0) {  // 0x005ca3d0; 0x0060e36c
            textMode = 2;
        } else if (_stricmp(w_mode, "M3") == 0) {  // 0x005ca3d0; 0x0060e368
            textMode = 3;
        } else if (_stricmp(w_mode, "M4") == 0) {  // 0x005ca3d0; 0x0060e364
            textMode = 4;
        } else if (_stricmp(w_mode, "M5") == 0) {  // 0x005ca3d0; 0x0060e360
            textMode = target ? 4 : 5;
        } else {
            goto help;
        }
    }

    switch (target) {
    case 0:
        MyHits.Mode = textMode;
        sprintf(scratch, "%d", textMode);  // 0x005c5f6c; 0x005fb348
        WritePrivateProfileStringA("HitsMode", "MyHitsMode", scratch, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060e354; 0x0060e324
        break;
    case 1:
        OtherHitsMe.Mode = textMode;
        sprintf(scratch, "%d", textMode);  // 0x005c5f6c; 0x005fb348
        WritePrivateProfileStringA("HitsMode", "OtherHitsMeMode", scratch, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060e354; 0x0060e330
        break;
    case 2:
        OtherHitsOther.Mode = textMode;
        sprintf(scratch, "%d", textMode);  // 0x005c5f6c; 0x005fb348
        WritePrivateProfileStringA("HitsMode", "OtherHitsOtherMode", scratch, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060e354; 0x0060e340
        break;
    }
skip_mode:
    if (textMode > 1) {
        switch (target) {
        case 1:
            OtherHitsMe.X = xCoord;     sprintf(scratch, "%d", xCoord);     WritePrivateProfileStringA("HitsMode", "OtherHitsMeX", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e260
            OtherHitsMe.Y = yCoord;     sprintf(scratch, "%d", yCoord);     WritePrivateProfileStringA("HitsMode", "OtherHitsMeY", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e250
            OtherHitsMe.Count = count;      sprintf(scratch, "%d", count);      WritePrivateProfileStringA("HitsMode", "OtherHitsMeCount", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e23c
            OtherHitsMe.FontSize = textSize;   sprintf(scratch, "%d", textSize);   WritePrivateProfileStringA("HitsMode", "OtherHitsMeFontSize", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e228
            OtherHitsMe.ShowHeader = showHeader; sprintf(scratch, "%d", showHeader); WritePrivateProfileStringA("HitsMode", "OtherHitsMeShowHeader", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e210
            OtherHitsMe.ShowBG = showBg;     sprintf(scratch, "%d", showBg);     WritePrivateProfileStringA("HitsMode", "OtherHitsMeShowBG", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e1fc
            OtherHitsMe.BGWidth = bgWidth;    sprintf(scratch, "%d", bgWidth);    WritePrivateProfileStringA("HitsMode", "OtherHitsMeBGWidth", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e1e8
            OtherHitsMe.AlwaysDraw = alwaysShow; sprintf(scratch, "%d", alwaysShow);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA("HitsMode", "OtherHitsMeAlwaysDraw", scratch, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060e354; 0x0060e1d0
            return;
        case 2:
            OtherHitsOther.X = xCoord;     sprintf(scratch, "%d", xCoord);     WritePrivateProfileStringA("HitsMode", "OtherHitsOtherX", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e314
            OtherHitsOther.Y = yCoord;     sprintf(scratch, "%d", yCoord);     WritePrivateProfileStringA("HitsMode", "OtherHitsOtherY", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e304
            OtherHitsOther.Count = count;      sprintf(scratch, "%d", count);      WritePrivateProfileStringA("HitsMode", "OtherHitsOtherCount", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e2f0
            OtherHitsOther.FontSize = textSize;   sprintf(scratch, "%d", textSize);   WritePrivateProfileStringA("HitsMode", "OtherHitsOtherFontSize", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e2d8
            OtherHitsOther.ShowHeader = showHeader; sprintf(scratch, "%d", showHeader); WritePrivateProfileStringA("HitsMode", "OtherHitsOtherShowHeader", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e2bc
            OtherHitsOther.ShowBG = showBg;     sprintf(scratch, "%d", showBg);     WritePrivateProfileStringA("HitsMode", "OtherHitsOtherShowBG", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e2a4
            OtherHitsOther.BGWidth = bgWidth;    sprintf(scratch, "%d", bgWidth);    WritePrivateProfileStringA("HitsMode", "OtherHitsOtherBGWidth", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e28c
            OtherHitsOther.AlwaysDraw = alwaysShow; sprintf(scratch, "%d", alwaysShow);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA("HitsMode", "OtherHitsOtherAlwaysDraw", scratch, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060e354; 0x0060e270
            return;
        case 0:
            MyHits.X = xCoord;     sprintf(scratch, "%d", xCoord);     WritePrivateProfileStringA("HitsMode", "MyHitsX", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e1c8
            MyHits.Y = yCoord;     sprintf(scratch, "%d", yCoord);     WritePrivateProfileStringA("HitsMode", "MyHitsY", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e1c0
            MyHits.Count = count;      sprintf(scratch, "%d", count);      WritePrivateProfileStringA("HitsMode", "MyHitsCount", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e1b4
            MyHits.FontSize = textSize;   sprintf(scratch, "%d", textSize);   WritePrivateProfileStringA("HitsMode", "MyHitsFontSize", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e1a4
            MyHits.ShowHeader = showHeader; sprintf(scratch, "%d", showHeader); WritePrivateProfileStringA("HitsMode", "MyHitsShowHeader", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e190
            MyHits.ShowBG = showBg;     sprintf(scratch, "%d", showBg);     WritePrivateProfileStringA("HitsMode", "MyHitsShowBG", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e180
            MyHits.BGWidth = bgWidth;    sprintf(scratch, "%d", bgWidth);    WritePrivateProfileStringA("HitsMode", "MyHitsBGWidth", scratch, ".\\eqclient.ini");  // 0x005c5f6c; 0x005e3224; 0x005fb348, 0x005fb6d8; 0x0060e354; 0x0060e170
            MyHits.AlwaysDraw = alwaysShow; sprintf(scratch, "%d", alwaysShow);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA("HitsMode", "MyHitsAlwaysDraw", scratch, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060e354; 0x0060e15c
            return;
        }
    }
    return;

help:
    g_pEverQuest->dsp_chat("Usage: /hitsmode <my|me|other> <on|off|m2|m3|m4|m5> <X> <Y> <COUNT> <FONTSIZE> <HEADER> <BG> <WIDTH> <FORCEDRAW>", 0x111, 1); // 0x00537f99; 0x0060e0e8
    g_pEverQuest->dsp_chat(" my = My Attacks, me = Me Getting Hit, other = Others Attacks", 0x111, 1); // 0x00537f99; 0x0060e0a8
    g_pEverQuest->dsp_chat("   on = the messages go to the chat window", 0x111, 1); // 0x00537f99; 0x0060e07c
    g_pEverQuest->dsp_chat("   off = the messages are filtered out completely", 0x111, 1); // 0x00537f99; 0x0060e048
    g_pEverQuest->dsp_chat("   m2-m5 = the messages go to a seperate window", 0x111, 1); // 0x00537f99; 0x0060e018
    g_pEverQuest->dsp_chat(" If you choose M2 through M5, then:", 0x111, 1); // 0x00537f99; 0x0060dff4
    g_pEverQuest->dsp_chat("   <X> and <Y> are the screen location.", 0x111, 1); // 0x00537f99; 0x0060dfcc
    g_pEverQuest->dsp_chat("   <COUNT> is how many lines from 1 to 10", 0x111, 1); // 0x00537f99; 0x0060dfa0
    g_pEverQuest->dsp_chat("   <FONTSIZE> is a font size of 0, 1, or 2.", 0x111, 1); // 0x00537f99; 0x0060df74
    g_pEverQuest->dsp_chat("   <HEADER> is 1 or 0 to turn on or off the header.", 0x111, 1); // 0x00537f99; 0x0060df40
    g_pEverQuest->dsp_chat("   <BG> is 1 or 0 to turn on or off the background poly.", 0x111, 1); // 0x00537f99; 0x0060df04
    g_pEverQuest->dsp_chat("   <WIDTH> is the width of the background poly.", 0x111, 1); // 0x00537f99; 0x0060ded4
    g_pEverQuest->dsp_chat("   <FORCEDRAW> is 1 to force the window to draw even if empty.", 0x111, 1); // 0x00537f99; 0x0060de94
    g_pEverQuest->dsp_chat("   note: m5 is only valid for My Attacks. It's ignored for other types and m4 is used instead.", 0x111, 1); // 0x00537f99; 0x0060de34
}
