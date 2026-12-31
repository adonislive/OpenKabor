#include "EQ_Main2.h"
#include "EQ_Main3.h"
#include "EQ_Main10.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x00453e94 EQ_Main_drawAltAdvance


extern "C" int g_0x0080944c;   // glyph width table
extern "C" int g_0x007959b0;   // CImage
extern "C" int g_0x007957dc;   // CImage
extern "C" int g_0x00795a10;   // CImage
extern "C" int g_0x00795a14;   // CImage
extern "C" int g_0x00795928;   // CImage
extern "C" int g_0x00795584;   // CImage (reused, has srcRect)

extern "C" __declspec(dllimport) int __stdcall SetRect(void* rect, int left, int top, int right, int bottom);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* buf, char* fmt, ...);
extern "C" __declspec(dllimport) int __stdcall lstrlenA(char* s);  // 0x005e316c lstrlenA
#include "EQMisc.h"   // g_FontArial12, g_FontArial14
extern int g_0x0063d3ac;   // FontArial12
extern int g_0x0063d3b0;   // FontArial14

#include "EQ_TextO.h"
#include "EQ_Overlay.h"
#include "EQ_Main.h"
struct Img_aa {
};



#include "StringTable.h"


#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPMInfo.h"
void EQ_Main::drawAltAdvance()   // 0x00453e94
{
    if (g_pCharInfo == 0)
        return;
    if (g_pCharInfo->SpawnInfo == 0)
        return;
    if ((int)((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo == 0)
        return;
    if (!((char)g_pCharInfo->Expansions & 4) && (char)g_pSelf->IsGameMaster == 0)
        return;

    int tempValue;
    struct FRC_aa {
        short* abilityListPtr; // -0x24
        int leftMargin;        // -0x20
        char* abilityName;     // -0x1c
        int textColor;         // -0x18
    };
    struct TWA_aa {
        int textWidth;         // -0x14
    };
    struct TWB_aa {
        int currentY;          // -0x10
    };
    struct FRB_aa {
        int maxRank;           // -0x28
    };
    struct FRA_LO_aa {
        int xRight;            // -0x48
        int height;             // -0x44
        int tabIndex;             // -0x40
        int rank;             // -0x3c
        int highlightTextColor;// -0x38
    };
    struct FRA_HI_aa {
        int selectedAbilityId; // -0x30
        int defaultTextColor;  // -0x2c
    };
    FRC_aa frc;
    FRB_aa frb;
    FRA_LO_aa fra_lo;
    FRA_HI_aa fra_hi;
    int startY;
    unsigned int width;
    int loopCounter;
    struct RC_aa {
        int header[4];    // -0x88
        int bottom[4];    // -0x78
        int button[4];    // -0x68
        int progress[4];  // -0x58
    };
    RC_aa rc;
    int value;
    char textBuffer[256];
    char statusBuffer[256];

    FRC_aa* pfr = &frc;
    FRC_aa** ppfr = &pfr;
    FRA_LO_aa* pfl = &fra_lo;
    FRA_LO_aa** ppfl = &pfl;
    int zero = 0;
    int one = 1;
    InitializeOverlayProperties_t* fd = &AltAdvWin;
    InitializeOverlayProperties_t** qq = &fd;
    InitializeOverlayProperties_t* gd = &AltAdvWin;
    InitializeOverlayProperties_t** rr = &gd;
    int t0 = (*qq)->X;
    (*qq)->Changed = zero;
    int t1 = (*qq)->Y;
    (*qq)->Changed = zero;
    width = (unsigned int)(*qq)->Width;
    (*qq)->Changed = zero;
    (*rr)->Changed = zero;
    int t3 = (*qq)->Height;

    value = t1;
    startY = t1;
    fra_lo.height = t3;
    frc.leftMargin = t0 + 0xf;
    g_pTextO->WriteTextHD("Show Ability Type:", frc.leftMargin, value + 0xa, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x006001ec

    ((EQ_Image*)(((Img_aa*)g_0x007959b0)))->draw(
        (tagRECT*)ScreenRects[CurrentScreen][0x191], 1);
    ((EQ_Image*)(((Img_aa*)g_0x007959b0)))->draw(
        (tagRECT*)ScreenRects[CurrentScreen][0x192], 1);
    ((EQ_Image*)(((Img_aa*)g_0x007959b0)))->draw(
        (tagRECT*)ScreenRects[CurrentScreen][0x193], 1);

    tempValue = PressedAction;
    char screen;
    int iv4;
    if (tempValue < 0x191 || tempValue > 0x193) {
        if (AltAdvTab != 0) {
            screen = CurrentScreen;
            tempValue = AltAdvTab;
            ((EQ_Image*)(((Img_aa*)g_0x007957dc)))->draw(
                (tagRECT*)ScreenRects[screen][tempValue], 1);
        }
        iv4 = CurrentScreen;
        g_pTextO->WriteTextHD("General", // 0x0049bf8c; 0x006001e4
            ScreenRects[iv4][0x191][0] + 7,
            ScreenRects[iv4][0x191][1] + 3, 0x14, g_FontArial12, 1);   // 0x0063d3ac
        iv4 = CurrentScreen;
        g_pTextO->WriteTextHD("Arch.", // 0x0049bf8c; 0x006001dc
            ScreenRects[iv4][0x192][0] + 0xc,
            ScreenRects[iv4][0x192][1] + 3, 0x14, g_FontArial12, 1);   // 0x0063d3ac
        iv4 = CurrentScreen;
        g_pTextO->WriteTextHD("Class",  // 0x0049bf8c; 0x005fdd90
            ScreenRects[iv4][0x193][0] + 0xb,
            ScreenRects[iv4][0x193][1] + 3, 0x14, g_FontArial12, 1);   // 0x0063d3ac
    } else {
        screen = CurrentScreen;
        ((EQ_Image*)(((Img_aa*)g_0x007957dc)))->draw(
            (tagRECT*)ScreenRects[screen][tempValue], 1);
        iv4 = CurrentScreen;
        g_pTextO->WriteTextHD("General", // 0x0049bf8c; 0x006001e4
            ScreenRects[iv4][0x191][0] + 7,
            ScreenRects[iv4][0x191][1] + 3, 0x14, g_FontArial12, 1);   // 0x0063d3ac
        iv4 = CurrentScreen;
        g_pTextO->WriteTextHD("Arch.", // 0x0049bf8c; 0x006001dc
            ScreenRects[iv4][0x192][0] + 0xc,
            ScreenRects[iv4][0x192][1] + 3, 0x14, g_FontArial12, 1);   // 0x0063d3ac
        iv4 = CurrentScreen;
        g_pTextO->WriteTextHD("Class",  // 0x0049bf8c; 0x005fdd90
            ScreenRects[iv4][0x193][0] + 0xb,
            ScreenRects[iv4][0x193][1] + 3, 0x14, g_FontArial12, 1);   // 0x0063d3ac
    }

    fra_lo.tabIndex = AltAdvTab - 0x191;
    g_pTextO->WriteTextHD(AltAdvTitle, frc.leftMargin, value + 0x21, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
    g_pTextO->WriteTextHD("Cur / Max", t0 + 0xbf, value + 0x21, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x006001d0
    g_pTextO->WriteTextHD("Cost", t0 + 0xf1, value + 0x21, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x006001c8

    fra_lo.xRight = width + t0;
    int headerBottom = value + 0x32;
    value += 0x1e;
    SetRect(&rc.header, t0, value, fra_lo.xRight, headerBottom);
    drawRectangle((int*)(&rc.header)); // 0x00485a97

    fra_hi.selectedAbilityId = 0;
    loopCounter = 0;
    int xText;
    {
    TWB_aa twb;
    TWB_aa* ptwb = &twb;
    TWB_aa** pptwb = &ptwb;
    int yPosition;
    {
    TWA_aa twa;
    TWA_aa* ptwa = &twa;
    TWA_aa** pptwa = &ptwa;
    twb.currentY = startY + 0x37;
    frc.abilityListPtr = AltAdvList[fra_lo.tabIndex][0];
    do {
        short listAbility = *frc.abilityListPtr;
        if (listAbility != 0x8d) {
        width = 0xf;
        fra_lo.highlightTextColor = 0xa;
        fra_hi.defaultTextColor = 0xa;
        if (-1 < fra_lo.tabIndex && listAbility > 0) {
            frc.textColor = (int)listAbility;
            frb.maxRank = (short)frc.textColor * 4;
            int strId = (*(AltAdvEntry**)((char*)g_pAltAdvManager->Abilities + frb.maxRank))->LabelId;   // on purpose: frb.maxRank holds the id * 4 (Abilities[id] as indexes grow the frame by 4, measured)
            goto L_str;
L_str:
            frc.abilityName = g_pStringTable->getString(strId, 0); // 0x007f9490; 0x00550efe
            unsigned char rankByte = ((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo->AltAdvAbilities[frc.textColor];
            fra_lo.rank = rankByte;
            frb.maxRank = (*(AltAdvEntry**)((char*)g_pAltAdvManager->Abilities + frb.maxRank))->MaxRank;   // on purpose: the byte offset id * 4, as the line above
            twa.textWidth = g_pAltAdvManager->GetNextAbilityCost((unsigned short)rankByte, (short)frc.textColor); // 0x004b7802
            if (frc.abilityListPtr[1] == 0) {
                fra_lo.highlightTextColor = 0xc;
                fra_hi.defaultTextColor = 0xc;
                width = 0xc;
            }
            if (loopCounter == AltAdvSelected) {
                int selAb = *frc.abilityListPtr;
                fra_lo.highlightTextColor = 0xf;
                fra_hi.selectedAbilityId = selAb;
            }
            if (fra_lo.rank != 0)
                frc.textColor = 0xe;
            else
                frc.textColor = fra_hi.defaultTextColor;
            g_pTextO->WriteTextHD(frc.abilityName, frc.leftMargin, twb.currentY, fra_lo.highlightTextColor, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            wsprintfA(textBuffer, "%d", fra_lo.rank);   // 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, t0 + 0xc8, twb.currentY, frc.textColor, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            g_pTextO->WriteTextHD("/", t0 + 0xd2, twb.currentY, fra_hi.defaultTextColor, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x006001c4
            wsprintfA(textBuffer, "%d", frb.maxRank);   // 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, t0 + 0xdc, twb.currentY, fra_hi.defaultTextColor, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            if (fra_lo.rank < frb.maxRank) {
                wsprintfA(textBuffer, "%d", twa.textWidth);   // 0x005fb348
                g_pTextO->WriteTextHD(textBuffer, t0 + 0xfa, twb.currentY, width, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            }
        }
        }
        loopCounter++;
        twb.currentY += 0xf;
        frc.abilityListPtr += 2;
    } while (loopCounter < 0x11);

    yPosition = t0 + 0x113;
    int topY = startY + 0x82;
    width = (unsigned int)g_pCharInfo->AlternateAdvancementExperience;
    twa.textWidth = topY + 0x6e;
    SetRect(&rc.progress, yPosition, topY, yPosition + 0x37, twa.textWidth);
    *(int*)g_0x00795584 = g_pMain10->OverlayHandle;
    SetRect((int*)g_0x00795584 + 1, 0x91, 0x145, 0xd2, 0x14a);
    ((EQ_Image*)(((Img_aa*)g_0x00795584)))->draw((tagRECT*)((int*)(&rc.progress)), 1);
    SetRect(&rc.progress, yPosition, startY + 0x82, yPosition + 0x37, twa.textWidth);
    }
    *(int*)g_0x00795584 = g_pMain10->OverlayHandle;
    SetRect((int*)g_0x00795584 + 1, 0x91, 0x14c, width / 5 + 0x91, 0x151);
    ((EQ_Image*)(((Img_aa*)g_0x00795584)))->draw((tagRECT*)((int*)(&rc.progress)), 1);
    int base3 = startY + 0x82;
    if (!base3) base3 = startY + 0x82;


    SetRect(&rc.progress, yPosition, base3 + 2, yPosition + 0x37, base3 + 0x6b);
    *(int*)g_0x00795584 = g_pMain10->OverlayHandle;
    SetRect((int*)g_0x00795584 + 1, 0xd2, 0x124, width % 0x42 + 0xd2, 0x125);
    ((EQ_Image*)(((Img_aa*)g_0x00795584)))->draw((tagRECT*)((int*)(&rc.progress)), 1);

    int y73 = startY + 0x73;
    g_pTextO->WriteTextHD("Next Ability Pt.", yPosition, y73, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x006001b0
    int y3a = startY + 0x3a;
    if (y3a) goto L_y3a;
L_y3a:;
    g_pTextO->WriteTextHD("Exp. Going To", yPosition - 3, y3a, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x006001a0
    int y49 = startY + 0x49;
    g_pTextO->WriteTextHD("Special Abilities:", yPosition - 3, y49, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x0060018c

    wsprintfA(textBuffer, "%d%%", (int)AltAdvExpPercent);   // 0x005fb354
    frc.abilityName = (char*)(yPosition + 0x13);
    {
    TWA_aa twa2;
    TWA_aa* ptwa2 = &twa2;
    TWA_aa** pptwa2 = &ptwa2;
    twa2.textWidth = (yPosition - (int)frc.abilityName) + 0x32;
    int xPosition = lstrlenA(textBuffer); // 0x005e316c
    value = 0;
    loopCounter = 0;
    if (xPosition > 0) {
        do {
            value += *(int*)((char*)g_0x0080944c + textBuffer[loopCounter] * 4);
            loopCounter++;
        } while (loopCounter < xPosition);
    }
    xText = (int)(frc.abilityName + (twa2.textWidth - value) / 2);
    }
    }
    int abilityId = 0xf;
    if (g_pCharInfo->AlternateAdvancementShareOfExpPercent == 0)
        abilityId = 0xc;
    g_pTextO->WriteTextHD(textBuffer, xText, startY + 0x57, abilityId, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

    if (g_pCharInfo->Level >= 0x33) {
        DrawArrowPair(0x196, 0x197); // 0x00453856
        if (PressedAction == 0x198) {
            ((EQ_Image*)(((Img_aa*)g_0x00795928)))->draw(
                (tagRECT*)ScreenRects[CurrentScreen][0x198], 1);
        } else {
            SetRect(&rc.button, 0x9d, 0x1c3, 0xcc, 0x1d5);
            ((EQ_Overlay*)this)->drawPartial(g_pMain3->OverlayHandle, (int)(// 0x0046a173
                &rc.button),
                (int)ScreenRects[CurrentScreen][0x198], 1);
        }    } else {
        ((EQ_Image*)(((Img_aa*)g_0x00795a10)))->draw(
            (tagRECT*)ScreenRects[CurrentScreen][0x196], 1);
        ((EQ_Image*)(((Img_aa*)g_0x00795a14)))->draw(
            (tagRECT*)ScreenRects[CurrentScreen][0x197], 1);
        if (g_pTextO) {
        if (PressedAction == 0x198) {
            ((EQ_Image*)(((Img_aa*)g_0x00795928)))->draw(
                (tagRECT*)ScreenRects[CurrentScreen][0x198], 1);
        } else {
            SetRect(&rc.button, 0x9d, 0x1c3, 0xcc, 0x1d5);
            ((EQ_Overlay*)this)->drawPartial(g_pMain3->OverlayHandle, (int)(// 0x0046a173
                &rc.button),
                (int)ScreenRects[CurrentScreen][0x198], 1);
        }
        } else {
        if (PressedAction == 0x198) {
            ((EQ_Image*)(((Img_aa*)g_0x00795928)))->draw(
                (tagRECT*)ScreenRects[CurrentScreen][0x198], 1);
        } else {
            SetRect(&rc.button, 0x9d, 0x1c3, 0xcc, 0x1d5);
            ((EQ_Overlay*)this)->drawPartial(g_pMain3->OverlayHandle, (int)(// 0x0046a173
                &rc.button),
                (int)ScreenRects[CurrentScreen][0x198], 1);
        }
        }
    }

    int y8b = startY + 0x8b;
    int tw46 = t0 + 0x110;
    g_pTextO->WriteTextHD("Ability Points:", tw46, y8b, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x0060017c
    wsprintfA(textBuffer, "%d", (int)g_pCharInfo->AlternateAdvancementUnspent);   // 0x005fb348
    width = t0 + 0x153;
    g_pTextO->WriteTextHD(textBuffer, width, y8b, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
    frc.abilityName = (char*)(startY + 0x9c);
    g_pTextO->WriteTextHD("Total Spent:", tw46, (int)frc.abilityName, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x0060016c
    wsprintfA(textBuffer, "%d", AltAdvPointsSpent);   // 0x005fb348
    g_pTextO->WriteTextHD(textBuffer, width, (int)frc.abilityName, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c

    if (width != 0) { if (PressedAction == 0x194) goto L_c343; } else { if (PressedAction == 0x194) goto L_c343; }
    if (AltAdvTrainDisabled == 0) goto L_s343;
L_c343:
        *(int*)g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((int*)g_0x00795584 + 1, 0x24b, 0x30, 0x273, 0x58);
        goto L_e343;
L_s343:
        *(int*)g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((int*)g_0x00795584 + 1, 0x223, 0x30, 0x24b, 0x58);
L_e343:
    ((EQ_Image*)(((Img_aa*)g_0x00795584)))->draw(
        (tagRECT*)ScreenRects[CurrentScreen][0x194], 1);

    if (PressedAction == 0x195 || AltAdvHotkeyEnabled == 0) {
        *(int*)g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((int*)g_0x00795584 + 1, 0x24b, 0x30, 0x273, 0x58);
        ((EQ_Image*)(((Img_aa*)g_0x00795584)))->draw(
            (tagRECT*)ScreenRects[CurrentScreen][0x195], 1);
        value = CurrentScreen;
        g_pTextO->WriteTextHD("Train", // 0x0049bf8c; 0x00600164
            ScreenRects[value][0x194][0] + 0xa,
            ScreenRects[value][0x194][1] + 0xe, 0x14, g_FontArial12, 1);   // 0x0063d3ac
    } else {
        *(int*)g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((int*)g_0x00795584 + 1, 0x223, 0x30, 0x24b, 0x58);
        ((EQ_Image*)(((Img_aa*)g_0x00795584)))->draw(
            (tagRECT*)ScreenRects[CurrentScreen][0x195], 1);
        value = CurrentScreen;
        g_pTextO->WriteTextHD("Train", // 0x0049bf8c; 0x00600164
            ScreenRects[value][0x194][0] + 0xa,
            ScreenRects[value][0x194][1] + 0xe, 0x14, g_FontArial12, 1);   // 0x0063d3ac
    }
    value = CurrentScreen;
    g_pTextO->WriteTextHD("Make", // 0x0049bf8c; 0x0060015c
        ScreenRects[value][0x195][0] + 0xa,
        ScreenRects[value][0x195][1] + 7, 0x14, g_FontArial12, 1);   // 0x0063d3ac
    value = CurrentScreen;
    g_pTextO->WriteTextHD("Hotkey", // 0x0049bf8c; 0x00600154
        ScreenRects[value][0x195][0] + 5,
        ScreenRects[value][0x195][1] + 0x13, 0x14, g_FontArial12, 1);   // 0x0063d3ac

    int iv5 = (*ppfl)->height;
    goto L_bottom;
L_bottom:
    int bottom = iv5 + startY;
    int bottomTop = bottom - 0x7f;
    value = bottomTop + 4;
    SetRect(&rc.bottom, t0, bottomTop, fra_lo.xRight, bottom);
    drawRectangle((int*)(&rc.bottom)); // 0x00485a97

    if (fra_hi.selectedAbilityId <= 0 ||
        g_pAltAdvManager->Abilities[(short)fra_hi.selectedAbilityId]->ReuseTimer <= 0 ||
        ((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo->AltAdvAbilities[fra_hi.selectedAbilityId] <= 0) {
        if (AltAdvText[0][0] != 0)
            g_pTextO->WriteTextHD(AltAdvText[0], frc.leftMargin, value, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
    } else {
        loopCounter = 0;
        g_pAltAdvManager->IsAbilityReady(g_pCharInfo, &fra_hi.selectedAbilityId, &loopCounter); // 0x004b755b
        int remaining = loopCounter;
        if (remaining <= 0) {
            sprintf(statusBuffer, "%s   (READY)",AltAdvText[0]);  // 0x005c5f6c; 0x00600144
        } else {
            width = 0;
            int minutes = 0;
            int hours = remaining / 0xe10;
            loopCounter = loopCounter - hours * 0xe10;
            if (loopCounter > 0) {
                minutes = loopCounter / 0x3c;
                loopCounter = loopCounter - minutes * 0x3c;
                width = loopCounter;
            }
            sprintf(statusBuffer, "%s (%02d:%02d:%02d)",AltAdvText[0], hours, minutes,  // 0x005c5f6c; 0x00600130
                width);
        }
        g_pTextO->WriteTextHD(statusBuffer, frc.leftMargin, value, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
    }
    int yPositionb = 7;
    value += 0xf;
    char* descriptionText = AltAdvText[1];
    do {
        if (*descriptionText != 0)
            g_pTextO->WriteTextHD(descriptionText, frc.leftMargin, value, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        value += 0xf;
        descriptionText += 0x100;
        yPositionb--;
    } while (yPositionb != 0);
}
