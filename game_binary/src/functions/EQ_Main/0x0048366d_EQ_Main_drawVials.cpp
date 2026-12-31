extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "EQ_Main2.h"
#include "EQ_Main10.h"
#include "EQ_TextIO.h"
#include <string.h>  // strcmp, strcpy (the real C runtime header)
#include "EQ_Character.h"
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0048366d EQ_Main_drawVials  (monster, 5071B)
// this = ESI (/Os base). 

#include "EQ_TextO.h"
#include "EQ_Main.h"
typedef long LONG;
#include "EQ_Overlay.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_GroupLeader
struct RECT_g { LONG left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_g*, int, int, int, int);  // 0x005e32b0 SetRect
extern int  g_0x0063d3b0;   // FontArial14


// --- globals ---
extern "C" int  g_0x00795584;   // _0795584 (EQ_Image*)
extern "C" int  g_0x00795778;   // image (EQ_Image*)
extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h)


void EQ_Main::drawVials()   // 0x0048366d
{
    

    int index;
    RECT_g destRect, srcRect;
    char nameBuffer[60];
    char flag;
    char* groupName;
    int value, value2;
    short drawnHpBar, bar, bar2;
    short healthBarValue, vitalBarValue, manaBarValue;
    unsigned short currentMana, maxMana, maxManaValue;
    int* groupMemberPtr;
    int* partyIdSrc;
    int step1;
    int* partyIds;
    short* partyVitalFlags;
    char* partyNameDest;



    flag = 0;
    if (g_pCharInfo != 0) {
    if (FrameFlip == 0) {
        RectDirty[CurrentScreen][0xe2] = 0;
        RectDirty[CurrentScreen][0xfc] = 0;
        int tempValue = 0;
        do {
            RectDirty[CurrentScreen][tempValue + 0xfe] = 0;
            tempValue = tempValue + 1;
        } while (tempValue < 5);
    }
    index = 0;
    partyIdSrc = (int*)g_GroupMembers;
    step1 = 1;
    groupName = g_GroupNames[0];   // 0x007912b5
    partyIds = PartyIds;
    partyVitalFlags = DrawnPartyBars;
    partyNameDest = PartyNames[0];

    do {
        value = strcmp(partyNameDest, groupName);  // 0x005c6940
        if ((value != 0) && (FrameFlip == 0)) {
            *partyVitalFlags |= -1;
            flag = 1;
            RectDirty[CurrentScreen][index + 0xfe] = 1;
            strcpy(partyNameDest, groupName);  // 0x005c63c0
        }
        if ((*partyIds != *partyIdSrc) && (FrameFlip == 0)) {
            *partyVitalFlags |= -1;
            RectDirty[CurrentScreen][index + 0xfe] = 1;
            flag = 1;
            *partyIds = *partyIdSrc;
        }
        index = index + 1;
        groupName = groupName + 0x40;
        partyVitalFlags = partyVitalFlags + 1;
        partyNameDest = partyNameDest + 0x1e;
        partyIdSrc = partyIdSrc + step1;
        partyIds = partyIds + 1;
        step1 = 1;
    } while ((int)groupName < (int)g_GroupNames[5]);
    value = 0;
    do {
        if (flag != 0) {
            RectDirty[CurrentScreen][value + 0xfe] = 1;
        }
        value = value + 1;
    } while (value < 5);
    if (((int)g_pTarget != DrawnTarget) && (FrameFlip == 0)) {
        DrawnTarget = (int)g_pTarget;
        RectDirty[CurrentScreen][0xe2] = 1;
        DrawnTargetHpBar |= -1;
    }
    value = g_pCharInfo->Cur_HP(0); // 0x004b912f
    currentMana = g_pCharInfo->Cur_Mana(); // 0x004b9450
    healthBarValue = (short)value;
    vitalBarValue = (short)g_pCharInfo->Fatigue;
    if (healthBarValue <= 0) {
        healthBarValue = healthBarValue + 0xb;
        if (healthBarValue < 0) {
            healthBarValue = 0;
        }
    }
    if ((short)currentMana < 0) {
        currentMana = 0;
    }
    if (vitalBarValue < 0) {
        vitalBarValue = 0;
    }
    value = g_pCharInfo->Max_HP(0); // 0x004b92ec
    if (value <= 0) {
        bar = 0;
    }
    else {
        value = g_pCharInfo->Cur_HP(0); // 0x004b912f
        if (value <= 0) {
            value = 0xb;
            bar = (short)((healthBarValue * 0x42) / value);
        }
        else {
            value = g_pCharInfo->Max_HP(0); // 0x004b92ec
            bar = (short)((healthBarValue * 0x42) / value);
        }
    }
    maxMana = g_pCharInfo->Max_Mana(); // 0x004b9483
    if ((short)maxMana <= 0) {
        manaBarValue = 0;
    }
    else {
        maxManaValue = g_pCharInfo->Max_Mana(); // 0x004b9483
        manaBarValue = (short)(((short)currentMana * 0x42) / (int)(short)maxManaValue);
    }
    if (g_pCharInfo->Fatigue <= 0) {
        bar2 = 0;
    }
    else {
        bar2 = (short)((vitalBarValue * 0x42) / 100);
    }
    bar2 = 0x42 - bar2;
    if (bar < 0) bar = 0;
    if (manaBarValue < 0) manaBarValue = 0;
    if (bar2 < 0) bar2 = 0;
    if (0x42 < bar) bar = 0x42;
    if (0x42 < manaBarValue) manaBarValue = 0x42;
    if (0x42 < bar2) bar2 = 0x42;

    drawnHpBar = DrawnHpBar;
    if ((unsigned short)drawnHpBar == 0xffff) {
        if (FrameFlip == 0) {
            DrawnHpBar = bar;

            RectDirty[CurrentScreen][0xfc] = 1;
        }
    }
    else if (bar > drawnHpBar) {
        if (FrameFlip == 0) {
            RectDirty[CurrentScreen][0xfc] = 1;
            if (7 < (int)bar - (int)DrawnHpBar) {
                DrawnHpBar = DrawnHpBar + 3;
            }
            DrawnHpBar = DrawnHpBar + 1;
        }
    }
    else if ((bar < drawnHpBar) && (FrameFlip == 0)) {
        if (7 < (int)drawnHpBar - (int)bar) {
            DrawnHpBar = drawnHpBar - 3;
        }
        DrawnHpBar = DrawnHpBar - 1;
        RectDirty[CurrentScreen][0xfc] = 1;
    }

    bar = DrawnManaBar;
    if (bar == -1) {
        if (FrameFlip != 0) goto LAB_004839fc;
        DrawnManaBar = manaBarValue;

        RectDirty[CurrentScreen][0xfc] = 1;
    }
    else if (manaBarValue > bar) {
        if (FrameFlip == 0) {
            bar = bar + 1;
            DrawnManaBar = bar;
            RectDirty[CurrentScreen][0xfc] = 1;
        }
    }
    else if ((manaBarValue < bar) && (FrameFlip == 0)) {
        bar = bar - 1;
        DrawnManaBar = bar;
        RectDirty[CurrentScreen][0xfc] = 1;
    }
LAB_004839fc:
    bar = DrawnStaminaBar;
    if (bar == -1) {
        if (FrameFlip != 0) goto LAB_00483a47;
        DrawnStaminaBar = bar2;

        RectDirty[CurrentScreen][0xfc] = 1;
    }
    else if (bar2 > bar) {
        if (FrameFlip == 0) {
            bar = bar + 1;
            DrawnStaminaBar = bar;
            RectDirty[CurrentScreen][0xfc] = 1;
        }
    }
    else if ((bar2 < bar) && (FrameFlip == 0)) {
        bar = bar - 1;
        DrawnStaminaBar = bar;
        RectDirty[CurrentScreen][0xfc] = 1;
    }
LAB_00483a47:
    if (((RectUnderCursor[CurrentScreen][0xfc] != 0) ||
         (NeedsFullRedraw != 0)) ||
        (RectDirty[CurrentScreen][0xfc] != 0)) {
        if (g_ScreenMode == 2) {
LAB_00483b36:
            InitializeOverlayProperties_t* playerWin = &PlayerWin;
            playerWin->Changed = 0;
            if (playerWin->Visible != 0) {
                {
                InitializeOverlayProperties_t* pr = &PlayerWin;
                playerWin->Changed = 0;
                int vLeft = pr->X + 0xf;
                pr->Changed = 0;
                int vTop  = pr->Y + 0x24;
                SetRect(&destRect, vLeft, vTop, vLeft + 0x42, vTop + 5); // 0x005e32b0
                }
                SetRect(&srcRect, 0x91, 0x145, 0xd2, 0x14b); // 0x005e32b0
                ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                value = g_pCharInfo->Cur_HP(0); // 0x004b912f
                if (value <= 0) {
                    value = DrawnHpBar + 0xd3;
                    if (0x113 < value) value = 0x113;
                    SetRect(&srcRect, 0xd2, 0x129, value, 0x12f); // 0x005e32b0
                    ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                }
                else {
                    value = DrawnHpBar + 0x92;
                    if (0xd2 < value) value = 0xd2;
                    SetRect(&srcRect, 0x91, 0x122, value, 0x128); // 0x005e32b0
                    ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                }
            }
        }
        else {
            value = g_pCharInfo->Cur_HP(0); // 0x004b912f
            if (value <= 0) {
                SetRect(&destRect, 0x1da, 0x103, 0x230, 0x108); // 0x005e32b0
                SetRect(&srcRect, 0x219, 0x2c, 0x26f, 0x32); // 0x005e32b0
                ((EQ_Overlay*)(this))->drawPartial(g_pTextIO->OverlayHandle, (int)(&destRect), (int)(&srcRect), 1); // 0x0046a173
            }
            else {
                SetRect(&destRect, 0x21c, 0x2a, 0x26c, 0x4a); // 0x005e32b0
                SetRect(&srcRect, 0x21c, 0x2a, 0x26c, 0x4a); // 0x005e32b0
                ((EQ_Overlay*)(this))->UpdatePartyVitals((int)(&destRect), (int)(&srcRect), 1); // 0x0046a14b
            }
            if (g_ScreenMode == 2) goto LAB_00483b36;
            SetRect(&destRect, 0x223, 0x2c, 0x265, 0x31); // 0x005e32b0
            ((EQ_Image*)g_0x00795778)->draw((tagRECT*)((int*)(&destRect)), 1);
            *(int*)g_0x00795584 = g_pEQMain->OverlayHandle;
            value = g_pCharInfo->Cur_HP(0); // 0x004b912f
            if (value <= 0) {
                SetRect(&srcRect, 0x1e2, 0x103, DrawnHpBar + 0x1e3, 0x108); // 0x005e32b0
                ((EQ_Overlay*)(this))->drawPartial(g_pTextIO->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
            }
            else {
            SetRect((RECT_g*)(g_0x00795584 + 4), 0x222, 0x2c, DrawnHpBar + 0x223, 0x31); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&destRect)), 1);
            }
        }
        if (g_ScreenMode == 2) {
            InitializeOverlayProperties_t* playerWin = &PlayerWin;
            playerWin->Changed = 0;
            if (playerWin->Visible != 0) {
                {
                InitializeOverlayProperties_t* pr = &PlayerWin;
                playerWin->Changed = 0;
                int vLeft = pr->X + 0xf;
                pr->Changed = 0;
                int vTop  = pr->Y + 0x2f;
                SetRect(&destRect, vLeft, vTop, vLeft + 0x42, vTop + 5); // 0x005e32b0
                }
                SetRect(&srcRect, 0x91, 0x145, 0xd2, 0x14b); // 0x005e32b0
                ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                value = DrawnManaBar + 0xd3;
                if (0x113 < value) value = 0x113;
                SetRect(&srcRect, 0xd2, 0x122, value, 0x128); // 0x005e32b0
                ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
            }
        }
        else {
            SetRect(&destRect, 0x223, 0x37, 0x265, 0x3c); // 0x005e32b0
            ((EQ_Image*)g_0x00795778)->draw((tagRECT*)((int*)(&destRect)), 1);
            SetRect((RECT_g*)(g_0x00795584 + 4), 0x222, 0x37, DrawnManaBar + 0x223, 0x3c); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&destRect)), 1);
        }
        if (g_ScreenMode == 2) {
            InitializeOverlayProperties_t* playerWin = &PlayerWin;
            playerWin->Changed = 0;
            if (playerWin->Visible != 0) {
                {
                InitializeOverlayProperties_t* pr = &PlayerWin;
                playerWin->Changed = 0;
                int vLeft = pr->X + 0xf;
                pr->Changed = 0;
                int vTop  = pr->Y + 0x3a;
                SetRect(&destRect, vLeft, vTop, vLeft + 0x42, vTop + 5); // 0x005e32b0
                }
                SetRect(&srcRect, 0x91, 0x145, 0xd2, 0x14b); // 0x005e32b0
                ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                value = DrawnStaminaBar + 0x92;
                if (0xd2 < value) value = 0xd2;
                SetRect(&srcRect, 0x91, 0x129, value, 0x12f); // 0x005e32b0
                ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
            }
        }
        else {
            SetRect(&destRect, 0x223, 0x42, 0x265, 0x47); // 0x005e32b0
            ((EQ_Image*)g_0x00795778)->draw((tagRECT*)((int*)(&destRect)), 1);
            SetRect((RECT_g*)(g_0x00795584 + 4), 0x222, 0x42, DrawnStaminaBar + 0x223, 0x47); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&destRect)), 1);
        }
    }
    if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
        if (FrameFlip == 0) {
            PlayerWinBlink = (char)((unsigned char)PlayerWinBlink ^ 1);
        }
        InitializeOverlayProperties_t* playerWin = &PlayerWin;
        playerWin->Changed = 0;
        if (playerWin->Visible != 0) {
            if (PlayerWinBlink != 0) {
                SetRect(&destRect, 0, 0x188, 0x5e, 0x1cd); // 0x005e32b0
            }
            else {
                SetRect(&destRect, 0x5e, 0x188, 0xbc, 0x1cd); // 0x005e32b0
            }
            {
            int vX = PlayerWin.X;
            playerWin->Changed = 0;
            int vY = PlayerWin.Y;
            PlayerWin.Changed = 0;
            SetRect(&srcRect, vX + 1, vY + 1, g_mouse_screen_res_x, g_mouse_screen_res_y); // 0x005e32b0
            }
            ((EQ_Overlay*)(this))->drawPartial(g_pTextIO->OverlayHandle, (int)(&destRect), (int)(&srcRect), 1); // 0x0046a173
        }
    }
    index = 0;
    groupMemberPtr = (int*)g_GroupMembers;
    do {
        if (*groupMemberPtr != 0) {
            int hpCur = ((EQPlayer*)*groupMemberPtr)->HpCurrent;
            if (((0 < hpCur) && (DrawnPartyHp[index] <= 0)) ||
                ((hpCur <= 0) && (0 < DrawnPartyHp[index]))) {
                DrawnPartyBars[index] = -1;
                DrawnPartyHp[index] = (short)((EQPlayer*)*groupMemberPtr)->HpCurrent;
            }
            value = *groupMemberPtr;
            bar = (short)((EQPlayer*)value)->HpCurrent;   // value: the group member's spawn
            if (bar <= 0) {
                bar = bar + 0xb;
                if (bar < 0) {
                bar = 0;
                }
            }
            value2 = ((EQPlayer*)value)->HpMax;
            if (value2 <= 0) {
                bar = 0;
            }
            else {
                if (((EQPlayer*)value)->HpCurrent <= 0) {
                    value2 = 0xb;
                    bar = (short)((bar * 0x42) / value2);
                }
                else {
                    bar = (short)((bar * 0x42) / value2);
                }
                if (bar < 0) bar = 0;
                if (0x42 < bar) bar = 0x42;
            }
            bar2 = DrawnPartyBars[index];
            if (bar2 == -1) {
                if (FrameFlip == 0) {
                    DrawnPartyBars[index] = bar;

                    RectDirty[CurrentScreen][index + 0xfe] = 1;
                }
            }
            else if (bar > bar2) {
                if (FrameFlip == 0) {
                    bar2 = bar2 + 1;
                    DrawnPartyBars[index] = bar2;
                    RectDirty[CurrentScreen][index + 0xfe] = 1;
                }
            }
            else if ((bar < bar2) && (FrameFlip == 0)) {
                bar2 = bar2 - 1;
                DrawnPartyBars[index] = bar2;
                RectDirty[CurrentScreen][index + 0xfe] = 1;
            }
        }
        index = index + 1;
        groupMemberPtr = groupMemberPtr + 1;
    } while ((int)groupMemberPtr < (int)(g_GroupMembers + 5));
    index = 0;
    do {
        if (((NeedsFullRedraw != 0) ||
             (RectUnderCursor[CurrentScreen][index + 0xfe] != 0))
            || (RectDirty[CurrentScreen][index + 0xfe] != 0)) {
            if (g_ScreenMode == 1) {
                ((EQ_Overlay*)(this))->UpdatePartyVitals((int)((RECT_g*)ScreenRects[CurrentScreen][index + 0xfe]), (int)(// 0x0046a14b
                                   (RECT_g*)ScreenRects[CurrentScreen][index + 0xfe]), 1);
            }
            if (g_GroupNames[index][0] != 0) {   // 0x007912b5
                if (g_GroupMembers[index] != 0) {
                    if (g_ScreenMode == 2) {
                        InitializeOverlayProperties_t* pr = &PartyWin;
                        InitializeOverlayProperties_t* ps = &PartyWin;
                        InitializeOverlayProperties_t* pt = &PartyWin;
                        pr->Changed = 0;
                        if (pr->Visible == 0) goto LAB_004845e5;
                        {
                        ps->Changed = 0;
                        int vX = ps->X;
                        pt->Changed = 0;
                        int vLeft = vX + 0x19;
                        int top = pt->Y + 0xd;
                        SetRect(&destRect, vLeft, top + index * 0x16, vLeft + 0x42, top + index * 0x16 + 5); // 0x005e32b0
                        }
                        SetRect(&srcRect, 0x91, 0x145, 0xd2, 0x14b); // 0x005e32b0
                        ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                        if (g_GroupMembers[index]->HpCurrent <= 0) {
                            value = DrawnPartyBars[index] + 0xd3;
                            if (0x113 < value) value = 0x113;
                            SetRect(&srcRect, 0xd2, 0x129, value, 0x12f); // 0x005e32b0
                            ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                        }
                        else {
                            value = DrawnPartyBars[index] + 0x92;
                            if (0xd2 < value) value = 0xd2;
                            SetRect(&srcRect, 0x91, 0x122, value, 0x128); // 0x005e32b0
                            ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                        }
                    }
                    else {
                        switch (index) {
                        case 0:
                            SetRect(&destRect, 0x18e, 0x108, 0x1ec, 0x123); // 0x005e32b0
                            SetRect(&srcRect, 0x215, 0x68, 0x272, 0x83); // 0x005e32b0
                            break;
                        case 1:
                            SetRect(&destRect, 0x18e, 0x123, 0x1ec, 0x139); // 0x005e32b0
                            SetRect(&srcRect, 0x215, 0x83, 0x272, 0x99); // 0x005e32b0
                            break;
                        case 2:
                            SetRect(&destRect, 0x18e, 0x139, 0x1ec, 0x14f); // 0x005e32b0
                            SetRect(&srcRect, 0x215, 0x99, 0x272, 0xaf); // 0x005e32b0
                            break;
                        case 3:
                            SetRect(&destRect, 0x18e, 0x14f, 0x1ec, 0x165); // 0x005e32b0
                            SetRect(&srcRect, 0x215, 0xaf, 0x272, 0xc5); // 0x005e32b0
                            break;
                        case 4:
                            SetRect(&destRect, 0x18e, 0x165, 0x1ec, 0x17f); // 0x005e32b0
                            SetRect(&srcRect, 0x215, 0xc5, 0x272, 0xe1); // 0x005e32b0
                            break;
                        }
                        ((EQ_Overlay*)(this))->drawPartial(g_pTextIO->OverlayHandle, (int)(&destRect), (int)(&srcRect), 1); // 0x0046a173
                        if (g_GroupMembers[index]->HpCurrent <= 0) {
                            SetRect(&destRect, 0x1da, 0x103, 0x230, 0x108); // 0x005e32b0
                            SetRect(&srcRect, 0x21a, index * 0x16 + 0x79, 0x26f, index * 0x16 + 0x7e); // 0x005e32b0
                            ((EQ_Overlay*)(this))->drawPartial(g_pTextIO->OverlayHandle, (int)(&destRect), (int)(&srcRect), 1); // 0x0046a173
                        }
                        SetRect(&destRect, 0x223, index * 0x16 + 0x79, 0x265, index * 0x16 + 0x7e); // 0x005e32b0
                        ((EQ_Image*)g_0x00795778)->draw((tagRECT*)((int*)(&destRect)), 1);
                        *(int*)g_0x00795584 = g_pTextIO->OverlayHandle;
                        if (g_GroupMembers[index]->HpCurrent <= 0) {
                            SetRect(&srcRect, 0x1e3, 0x103, DrawnPartyBars[index] + 0x1e3, 0x108); // 0x005e32b0
                            ((EQ_Overlay*)(this))->drawPartial(g_pTextIO->OverlayHandle, (int)(&srcRect), (int)(&destRect), 1); // 0x0046a173
                        }
                        else {
                            SetRect((RECT_g*)(g_0x00795584 + 4), 0x19d, 0x119, // 0x005e32b0
                                    DrawnPartyBars[index] + 0x19e, 0x11e);
                            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&destRect)), 1);
                        }
                        goto LAB_004845e5;
                    }
                }
                else {
                    if (g_ScreenMode == 2) {
                        InitializeOverlayProperties_t* pr = &PartyWin;
                        InitializeOverlayProperties_t* ps = &PartyWin;
                        InitializeOverlayProperties_t* pt = &PartyWin;
                        pr->Changed = 0;
                        if (pr->Visible != 0) {
                            {
                            ps->Changed = 0;
                            int vX = ps->X;
                            pt->Changed = 0;
                            int vLeft = vX + 0x19;
                            int top = pt->Y + 0xd;
                            SetRect(&srcRect, vLeft, top + index * 0x16, vLeft + 0x42, top + index * 0x16 + 5); // 0x005e32b0
                            }
                            SetRect(&destRect, 0x91, 0x130, 0xd2, 0x136); // 0x005e32b0
                            ((EQ_Overlay*)(this))->drawPartial(g_pMain10->OverlayHandle, (int)(&destRect), (int)(&srcRect), 1); // 0x0046a173
                            goto LAB_004845e5;
                        }
                        goto LAB_004845e5;
                    }
                    switch (index) {
                    case 0:
                        SetRect(&destRect, 0x1ed, 0x108, 0x24b, 0x123); // 0x005e32b0
                        SetRect(&srcRect, 0x215, 0x68, 0x272, 0x83); // 0x005e32b0
                        break;
                    case 1:
                        SetRect(&destRect, 0x1ed, 0x123, 0x24b, 0x139); // 0x005e32b0
                        SetRect(&srcRect, 0x215, 0x83, 0x272, 0x99); // 0x005e32b0
                        break;
                    case 2:
                        SetRect(&destRect, 0x1ed, 0x139, 0x24b, 0x14f); // 0x005e32b0
                        SetRect(&srcRect, 0x215, 0x99, 0x272, 0xaf); // 0x005e32b0
                        break;
                    case 3:
                        SetRect(&destRect, 0x1ed, 0x14f, 0x24b, 0x165); // 0x005e32b0
                        SetRect(&srcRect, 0x215, 0xaf, 0x272, 199); // 0x005e32b0
                        break;
                    case 4:
                        SetRect(&destRect, 0x1ed, 0x165, 0x24b, 0x17f); // 0x005e32b0
                        SetRect(&srcRect, 0x215, 199, 0x272, 0xe1); // 0x005e32b0
                        break;
                    }
                    ((EQ_Overlay*)(this))->drawPartial(g_pTextIO->OverlayHandle, (int)(&destRect), (int)(&srcRect), 1); // 0x0046a173
                }
            }
        }
LAB_004845e5:
        index = index + 1;
    } while (index < 5);
    int* vclr = &PartyWin.Changed;
    PartyWin.Changed = 0;
    if ((PartyWin.Visible != 0) || (g_ScreenMode != 2)) {
        index = 0;
        do {
            if ((((NeedsFullRedraw != 0) ||
                  (
                   RectUnderCursor[CurrentScreen][index + 0xfe] != 0)) ||
                 (
                  RectDirty[CurrentScreen][index + 0xfe] != 0)) && (g_GroupNames[index][0] != 0)) {   // 0x007912b5
                value = PartyWin.X;
                *vclr = 0;
                value2 = PartyWin.Y;
                PartyWin.Changed = 0;
                switch (index) {
                case 0:
                    strcpy(nameBuffer, g_GroupNames[0]);  // 0x005c63c0
                    SetRect(&destRect, value + 0x12, value2, g_mouse_screen_res_x, g_mouse_screen_res_y); // 0x005e32b0
                    if (g_pSelf->ActorInfo->GroupIndex == 0) {
                        g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    }
                    else {
                        value = strcmp(g_GroupLeader, g_GroupNames[0]);  // 0x005c6940
                        if (value == 0) {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                        else {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                    }
                    break;
                case 1:
                    strcpy(nameBuffer, g_GroupNames[1]);  // 0x005c63c0
                    SetRect(&destRect, value + 0x12, value2 + 0x16, g_mouse_screen_res_x, g_mouse_screen_res_y); // 0x005e32b0
                    if (g_pSelf->ActorInfo->GroupIndex == 1) {
                        g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    }
                    else {
                        value = strcmp(g_GroupLeader, g_GroupNames[1]);  // 0x005c6940
                        if (value == 0) {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                        else {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                    }
                    break;
                case 2:
                    strcpy(nameBuffer, g_GroupNames[2]);  // 0x005c63c0
                    SetRect(&destRect, value + 0x12, value2 + 0x2c, g_mouse_screen_res_x, g_mouse_screen_res_y); // 0x005e32b0
                    if (g_pSelf->ActorInfo->GroupIndex == 2) {
                        g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    }
                    else {
                        value = strcmp(g_GroupLeader, g_GroupNames[2]);  // 0x005c6940
                        if (value == 0) {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                        else {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                    }
                    break;
                case 3:
                    strcpy(nameBuffer, g_GroupNames[3]);  // 0x005c63c0
                    SetRect(&destRect, value + 0x12, value2 + 0x42, g_mouse_screen_res_x, g_mouse_screen_res_y); // 0x005e32b0
                    if (g_pSelf->ActorInfo->GroupIndex == 3) {
                        g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    }
                    else {
                        value = strcmp(g_GroupLeader, g_GroupNames[3]);  // 0x005c6940
                        if (value == 0) {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                        else {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                    }
                    break;
                case 4:
                    strcpy(nameBuffer, g_GroupNames[4]);  // 0x005c63c0
                    SetRect(&destRect, value + 0x12, value2 + 0x58, g_mouse_screen_res_x, g_mouse_screen_res_y); // 0x005e32b0
                    if (g_pSelf->ActorInfo->GroupIndex == 4) {
                        g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                    }
                    else {
                        value = strcmp(g_GroupLeader, g_GroupNames[4]);  // 0x005c6940
                        if (value == 0) {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 0xf, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                        else {
                            g_pTextO->WriteTextHD(nameBuffer, destRect.left, destRect.top, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                        }
                    }
                    break;
                default:
                    goto LAB_0048485a;
                }
            }
LAB_0048485a:
            index = index + 1;
        } while (index < 5);
    }
    EQPlayer* tgt;
    if (g_ScreenMode != 1) {
        RectUnderCursor[CurrentScreen][0xe2] = 1;
        tgt = g_pTarget;
    }
    else {
        tgt = g_pTarget;
    }
    if (tgt != 0) {
        bar = (short)g_pTarget->HpCurrent;
        if (bar < 0) bar = 0;
        value = g_pTarget->HpMax;
        int* pa = &tgt->HpMax;
        int hpi = bar;
        if (hpi > value) bar = (short)tgt->HpMax;
        if ((char*)tgt != (char*)this) {
            if (value <= 0) {
                bar = 0;
                if (pa == 0) goto LAB_DIVJOIN;
                if (hpi == 0) goto LAB_DIVJOIN;
                goto LAB_DIVJOIN;
            }
        }
        else {
            if (value <= 0) {
                bar = 0;
                goto LAB_DIVJOIN;
            }
        }
        bar = (short)((bar * 0x62) / value);
LAB_DIVJOIN:
        if (DrawnTargetHpBar == -1) {
            if (1 < (unsigned char)(tgt)->Type) {
                bar = 0;
            }
            if (FrameFlip != 0) goto LAB_00484944;
            DrawnTargetHpBar = bar;
            RectDirty[CurrentScreen][0xe2] = 1;
        }
        else {
            if ((char*)tgt != (char*)this) {
                if ((unsigned char)(tgt)->Type <= 1) goto LAB_S2J;
                DrawnTargetHpBar = 0;
            }
            else {
                if ((unsigned char)(tgt)->Type <= 1) goto LAB_S2J;
                DrawnTargetHpBar = 0;
            }
            bar = 0;
LAB_S2J:
            bar2 = DrawnTargetHpBar;
            if (bar > bar2) {
                if (FrameFlip != 0) goto LAB_00484944;
                bar2 = bar2 + 1;
            }
            else {
                if ((bar >= bar2) || (FrameFlip != 0)) goto LAB_00484944;
                bar2 = bar2 - 1;
            }
            DrawnTargetHpBar = bar2;
            RectDirty[CurrentScreen][0xe2] = 1;
        }
    }
LAB_00484944:
    if (((NeedsFullRedraw != 0) ||
         (RectUnderCursor[CurrentScreen][0xe2] != 0)) ||
        (RectDirty[CurrentScreen][0xe2] != 0)) {
        if (g_ScreenMode == 1) {
            ((EQ_Overlay*)(this))->drawPartial(g_pEQMain->OverlayHandle, (int)(// 0x0046a173
                               (RECT_g*)ScreenRects[CurrentScreen][0xe2]),
                               (int)((RECT_g*)ScreenRects[CurrentScreen][0xe2]), 1);
        }
        if (g_pTarget != 0) {
            int* cclr = &TargetWin.Changed;
            TargetWin.Changed = 0;
            if (TargetWin.Visible != 0 || g_ScreenMode != 2) {
                int rTop = 0;
                int rLeft = TargetWin.X + 0xa;
                *cclr = 0;
                rTop = TargetWin.Y + 0x14;
                TargetWin.Changed = 0;
                SetRect(&destRect, rLeft, rTop, rLeft + 0x62, rTop + 0xa); // 0x005e32b0
                *(int*)g_0x00795584 = g_pMain2->OverlayHandle;
                SetRect((RECT_g*)(g_0x00795584 + 4), 0, 0x1b0, (int)DrawnTargetHpBar, 0x1ba); // 0x005e32b0
                ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&destRect)), 1);
            }
        }
    }
    }
    return;
}






