#include <stdlib.h>  // _itoa (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x0063d3ac; // FontArial12
extern int g_0x0063d3b0; // FontArial14
extern int g_0x0063d3b8; // FontArial16
extern int g_0x00798748; // transparentPolygonsEnabled
// 0x00501483 DrawHits

#include "EQ_TextO.h"
#include "CDisplay.h"





#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


#include "EQ_Main.h"
extern "C" int g_0x00806154;      // itoa numbuffer

char __cdecl IsHitsArrayEmpty(ahit* hits, int currentIndex, int entryCount, int maxEntries);   // definer's C++ declaration; 0x00501434

extern "C" void DrawHits()   // 0x00501483
{
    if (g_ScreenMode != 2)
        return;

    char myDmgDisp;
    char otherMeDisp;
    char otherOtherDisp;

    if (MyHits.AlwaysDraw == 1)
        myDmgDisp = 0;
    else
        myDmgDisp = IsHitsArrayEmpty(s_aMyHits, s_iCurrMyHit, MyHits.Count, 0xf);   // 0x00501434

    if (OtherHitsMe.AlwaysDraw == 1)
        otherMeDisp = 0;
    else
        otherMeDisp = IsHitsArrayEmpty(s_aOtherHitsMe, s_iCurrOtherHitsMe, OtherHitsMe.Count, 0xf);   // 0x00501434

    if (OtherHitsOther.AlwaysDraw == 1)
        otherOtherDisp = 0;
    else
        otherOtherDisp = IsHitsArrayEmpty(s_aOtherHitsOther, s_iCurrOtherHitsOther, OtherHitsOther.Count, 0xf);   // 0x00501434

    // ---- Section 1: myDamage ----
    if (MyHits.Mode > 1 && g_pTextO != 0 && myDmgDisp == 0) {
        int font = g_FontArial14;   // 0x0063d3b0
        switch (MyHits.FontSize) {
        case 0:
            font = g_FontArial12;   // 0x0063d3ac
            break;
        case 1:
            font = g_FontArial14;   // 0x0063d3b0
            break;
        case 2:
            font = g_FontArial16;   // 0x0063d3b8
            break;
        }
        if (MyHits.ShowBG == 1 && g_pEQMain != 0 && g_pDisplay != 0) {
            unsigned int uiColor = g_pEQMain->ChatWinColor;
            unsigned char alpha = (unsigned char)((uiColor >> 0x18) & 7);
            unsigned char green;
            unsigned char blue;
            unsigned char red;
            red   = (unsigned char)(uiColor >> 0x10);
            green = (unsigned char)(uiColor >> 8);
            blue  = (unsigned char)g_pEQMain->ChatWinColor;
            int rect[4];
            if (MyHits.ShowHeader == 1)
                rect[1] = MyHits.Y + MyHits.Count * -0xc + -4;
            else
                rect[1] = MyHits.Y + MyHits.Count * -0xc + 8;
            rect[3] = MyHits.Y + 0x10;
            rect[0] = MyHits.X + -4;
            rect[2] = MyHits.BGWidth + MyHits.X;
            if (g_0x00798748 == 0)
                g_pDisplay->DoPoly(red, green, blue, alpha, 0, rect); // 0x004a2f89
        }
        if (MyHits.ShowHeader == 1) {
            g_pTextO->WriteTextHD( // 0x0049bf8c
                g_pStringTable->getString(STR_MY_ATTACKS, 0), MyHits.X, // 0x007f9490; 0x00550efe
                MyHits.Y + MyHits.Count * -0xc, 0x109, font, 1);
        }
        if (MyHits.Mode == 2) {
            int i = 0;
            if (MyHits.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrMyHit - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aMyHits[idx].Damage > -0x29)
                        g_pTextO->WriteTextHD(s_aMyHits[idx].Message, // 0x0049bf8c
                            MyHits.X, MyHits.Y - yOff, 0x109, font, 1);
                    i++;
                    yOff += 0xc;
                } while (i < MyHits.Count);
            }
        } else if (MyHits.Mode == 3) {
            int i = 0;
            if (MyHits.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrMyHit - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aMyHits[idx].Damage > 0) {
                        char buf[256];
                        build_token_string_PARAM((char*)(buf), (int)(STR_HIT_FOR_MY_HITS), (char*)(s_aMyHits[idx].AttackType), (char*)(s_aMyHits[idx].Target), (char*)(_itoa(s_aMyHits[idx].Damage, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                        g_pTextO->WriteTextHD(buf, MyHits.X, // 0x0049bf8c
                            MyHits.Y - yOff, 0x109, font, 1);
                    }
                    i++;
                    yOff += 0xc;
                } while (i < MyHits.Count);
            }
        } else if (MyHits.Mode == 4) {
            int i = 0;
            if (MyHits.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrMyHit - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aMyHits[idx].Damage > 0) {
                        char fbuf[64];
                        sprintf(fbuf, "%d", s_aMyHits[idx].Damage);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(fbuf, MyHits.X, // 0x0049bf8c
                            MyHits.Y - yOff, 0x109, font, 1);
                    }
                    i++;
                    yOff += 0xc;
                } while (i < MyHits.Count);
            }
        } else if (MyHits.Mode == 5) {
            int i = 0;
            if (MyHits.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrMyHit - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aMyHits[idx].Damage > 0) {
                        char buf[256];
                        sprintf(buf, "%s %d", s_aMyHits[idx].AttackType, s_aMyHits[idx].Damage);  // 0x005c5f6c; 0x0060da4c
                        g_pTextO->WriteTextHD(buf, MyHits.X, // 0x0049bf8c
                            MyHits.Y - yOff, 0x109, font, 1);
                    }
                    i++;
                    yOff += 0xc;
                } while (i < MyHits.Count);
            }
        }
    }

    // ---- Section 2: otherHitsMe ----
    if (OtherHitsMe.Mode > 1 && g_pTextO != 0 && otherMeDisp == 0) {
        int font = g_FontArial14;   // 0x0063d3b0
        switch (OtherHitsMe.FontSize) {
        case 0:
            font = g_FontArial12;   // 0x0063d3ac
            break;
        case 1:
            font = g_FontArial14;   // 0x0063d3b0
            break;
        case 2:
            font = g_FontArial16;   // 0x0063d3b8
            break;
        }
        if (OtherHitsMe.ShowBG == 1 && g_pEQMain != 0 && g_pDisplay != 0) {
            unsigned int uiColor = g_pEQMain->ChatWinColor;
            unsigned char alpha = (unsigned char)((uiColor >> 0x18) & 7);
            unsigned char green;
            unsigned char blue;
            unsigned char red;
            red   = (unsigned char)(uiColor >> 0x10);
            green = (unsigned char)(uiColor >> 8);
            blue  = (unsigned char)g_pEQMain->ChatWinColor;
            int rect[4];
            if (OtherHitsMe.ShowHeader == 1)
                rect[1] = OtherHitsMe.Y + OtherHitsMe.Count * -0xc + -4;
            else
                rect[1] = OtherHitsMe.Y + OtherHitsMe.Count * -0xc + 8;
            rect[3] = OtherHitsMe.Y + 0x10;
            rect[0] = OtherHitsMe.X + -4;
            rect[2] = OtherHitsMe.BGWidth + OtherHitsMe.X;
            if (g_0x00798748 == 0)
                g_pDisplay->DoPoly(red, green, blue, alpha, 0, rect); // 0x004a2f89
        }
        if (OtherHitsMe.ShowHeader == 1) {
            g_pTextO->WriteTextHD( // 0x0049bf8c
                g_pStringTable->getString(STR_ME_GETTING_HIT, 0), OtherHitsMe.X, // 0x007f9490; 0x00550efe
                OtherHitsMe.Y + OtherHitsMe.Count * -0xc, 0x10a, font, 1);
        }
        if (OtherHitsMe.Mode == 2) {
            int i = 0;
            if (OtherHitsMe.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrOtherHitsMe - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aOtherHitsMe[idx].Damage > -0x29)
                        g_pTextO->WriteTextHD(s_aOtherHitsMe[idx].Message, // 0x0049bf8c
                            OtherHitsMe.X, OtherHitsMe.Y - yOff, 0x10a, font, 1);
                    i++;
                    yOff += 0xc;
                } while (i < OtherHitsMe.Count);
            }
        } else if (OtherHitsMe.Mode == 3) {
            int i = 0;
            if (OtherHitsMe.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrOtherHitsMe - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aOtherHitsMe[idx].Damage > 0) {
                        char buf[256];
                        build_token_string_PARAM((char*)(buf), (int)(STR_HIT_FOR_OTHER_HITS_ME), (char*)(s_aOtherHitsMe[idx].Source), (char*)(s_aOtherHitsMe[idx].AttackType), (char*)(_itoa(s_aOtherHitsMe[idx].Damage, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                        g_pTextO->WriteTextHD(buf, OtherHitsMe.X, // 0x0049bf8c
                            OtherHitsMe.Y - yOff, 0x10a, font, 1);
                    }
                    i++;
                    yOff += 0xc;
                } while (i < OtherHitsMe.Count);
            }
        } else if (OtherHitsMe.Mode == 4) {
            int i = 0;
            if (OtherHitsMe.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrOtherHitsMe - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aOtherHitsMe[idx].Damage > 0) {
                        char fbuf[64];
                        sprintf(fbuf, "%d", s_aOtherHitsMe[idx].Damage);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(fbuf, OtherHitsMe.X, // 0x0049bf8c
                            OtherHitsMe.Y - yOff, 0x10a, font, 1);
                    }
                    i++;
                    yOff += 0xc;
                } while (i < OtherHitsMe.Count);
            }
        }
    }

    // ---- Section 3: otherHitsOther ----
    if (OtherHitsOther.Mode > 1 && g_pTextO != 0 && otherOtherDisp == 0) {
        int font = g_FontArial14;   // 0x0063d3b0
        switch (OtherHitsOther.FontSize) {
        case 0:
            font = g_FontArial12;   // 0x0063d3ac
            break;
        case 1:
            font = g_FontArial14;   // 0x0063d3b0
            break;
        case 2:
            font = g_FontArial16;   // 0x0063d3b8
            break;
        }
        if (OtherHitsOther.ShowBG == 1 && g_pEQMain != 0 && g_pDisplay != 0) {
            unsigned int uiColor = g_pEQMain->ChatWinColor;
            unsigned char alpha = (unsigned char)((uiColor >> 0x18) & 7);
            unsigned char green;
            unsigned char blue;
            unsigned char red;
            red   = (unsigned char)(uiColor >> 0x10);
            green = (unsigned char)(uiColor >> 8);
            blue  = (unsigned char)g_pEQMain->ChatWinColor;
            int rect[4];
            if (OtherHitsOther.ShowHeader == 1)
                rect[1] = OtherHitsOther.Y + OtherHitsOther.Count * -0xc + -4;
            else
                rect[1] = OtherHitsOther.Y + OtherHitsOther.Count * -0xc + 8;
            rect[3] = OtherHitsOther.Y + 0x10;
            rect[0] = OtherHitsOther.X + -4;
            rect[2] = OtherHitsOther.BGWidth + OtherHitsOther.X;
            if (g_0x00798748 == 0)
                g_pDisplay->DoPoly(red, green, blue, alpha, 0, rect); // 0x004a2f89
        }
        if (OtherHitsOther.ShowHeader == 1) {
            g_pTextO->WriteTextHD( // 0x0049bf8c
                g_pStringTable->getString(STR_OTHERS_ATTACKS, 0), OtherHitsOther.X, // 0x007f9490; 0x00550efe
                OtherHitsOther.Y + OtherHitsOther.Count * -0xc, 0x117, font, 1);
        }
        if (OtherHitsOther.Mode == 2) {
            int i = 0;
            if (OtherHitsOther.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrOtherHitsOther - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aOtherHitsOther[idx].Damage > -0x29)
                        g_pTextO->WriteTextHD(s_aOtherHitsOther[idx].Message, // 0x0049bf8c
                            OtherHitsOther.X, OtherHitsOther.Y - yOff, 0x117, font, 1);
                    i++;
                    yOff += 0xc;
                } while (i < OtherHitsOther.Count);
            }
        } else if (OtherHitsOther.Mode == 3) {
            int i = 0;
            if (OtherHitsOther.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrOtherHitsOther - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aOtherHitsOther[idx].Damage > 0) {
                        char buf[256];
                        build_token_string_PARAM((char*)(buf), (int)(STR_HIT_FOR_OTHER_HITS_OTHER), (char*)(s_aOtherHitsOther[idx].Source), (char*)(s_aOtherHitsOther[idx].AttackType), (char*)(s_aOtherHitsOther[idx].Target), (char*)(_itoa(s_aOtherHitsOther[idx].Damage, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0);  // 0x005d65ab
                        g_pTextO->WriteTextHD(buf, OtherHitsOther.X, // 0x0049bf8c
                            OtherHitsOther.Y - yOff, 0x117, font, 1);
                    }
                    i++;
                    yOff += 0xc;
                } while (i < OtherHitsOther.Count);
            }
        } else if (OtherHitsOther.Mode == 4) {
            int i = 0;
            if (OtherHitsOther.Count > 0) {
                int yOff = 0;
                do {
                    int idx = s_iCurrOtherHitsOther - i - 1;
                    if (idx < 0) idx += 15;
                    if (s_aOtherHitsOther[idx].Damage > 0) {
                        char fbuf[64];
                        sprintf(fbuf, "%d", s_aOtherHitsOther[idx].Damage);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(fbuf, OtherHitsOther.X, // 0x0049bf8c
                            OtherHitsOther.Y - yOff, 0x117, font, 1);
                    }
                    i++;
                    yOff += 0xc;
                } while (i < OtherHitsOther.Count);
            }
        }
    }
}
