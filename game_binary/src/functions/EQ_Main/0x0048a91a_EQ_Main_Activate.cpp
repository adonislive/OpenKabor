#include "EQ_Main5.h"
#include "EQ_Main9.h"
#include "EQ_TextIO.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EQPlayer.h"
#include "EQ_PC.h"   // the real class
extern "C" unsigned char g_0x007f6b64[];   // container of the data around 0x007f6b64
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include "Packets.h"   // Feedback_Struct (message 0x413C), cleared below
// 0x0048a91a EQ_Main_Activate
// Mac (__ZN7EQ_Main8ActivateEv) and PPC (Activate__7EQ_MainFv) name it as our code does, the slot-1 override of
// EQ_Overlay::Activate 0x0046a4ef; the file name and this note said EQ_Main::draw, which is 0x00454aa1.

#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "SkillManager.h"
extern "C" int g_0x007989d4;   // currentTime
extern "C" int g_0x00809448;
extern "C" char g_0x0062ffe0;  // EmptyStringValue

#include "EQMisc.h"   // EqGetTime 0x004f35e0

#include "EQ_Overlay.h"
#include "EQ_Main.h"


extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);  // 0x005e32b0 SetRect
extern int g_0x007989dc;   // trackingFlags
extern int g_0x007cf230;   // hide player
extern int g_0x007cf234;   // hide group
extern int g_0x007cf238;   // hide target
extern int g_0x007cf23c;   // hide spells
extern int g_0x007cf240;   // hide buff
extern int g_0x007cf244;   // hide hotbutton
extern int g_0x007cf248;   // hide chat
extern int g_0x007cf24c;   // hide mainmenu
extern int g_0x007cf250;   // water effects
extern int g_0x007cf258;   // smoke effects
extern int g_0x00809440;   // best guess: null_00000000h_00809440


extern "C" int* g_0x0079596c;


#define RCI(i) ((void*)ScreenRects[CurrentScreen][i])
#include "EQ_3DView.h"
#include "EQ_Bag.h"
#include "EQ_Button.h"
void EQ_Main::Activate()   // 0x0048a91a
{
    int screenModeIndex;
    int value;
    int rectBase;
    int counter;
    int loopCount;
    int xPosition;
    int yPosition;
    int gridRow;
    int leftF, winY, rightP, topF, winX, xJ, rightP2, yA, xC, widthD, rightE, rightF, xI, xP, bottomF, rightI, yJ, yP;
    int loopIndex;
    int loopIndexB;
    int loopIndexC;
    int loopIndexD; int loopIndexD_01, loopIndexD_02, loopIndexD_03, loopIndexD_04, loopIndexD_05, loopIndexD_06, loopIndexD_07, loopIndexD_08, loopIndexD_09, loopIndexD_10, loopIndexD_11, loopIndexD_12, loopIndexD_13, loopIndexD_14, xPosition_01, xPosition_02, xPosition_03, xPosition_04, xPosition_05, xPosition_06, xPosition_07, xPosition_08, xPosition_09, xPosition_10, xPosition_11, xPosition_12, xPosition_13, xPosition_14, xPosition_15, xPosition_16, xPosition_17, loopIndexB_01, loopIndexB_02, loopIndexB_03, loopIndexB_04, loopIndexB_05, loopIndexC_01, loopIndexC_02, loopIndexC_03, loopIndexC_04, loopIndexC_05, loopIndexC_06, loopIndexC_07, loopIndexC_08, loopIndexC_09, rectBase_01, rectBase_02, rectBase_03, (*rectBase_04)[4], (*rectBase_05)[4], (*rectBase_06)[4], (*rectBase_07)[4], rectBase_08, (*rectBase_09)[4], rectBase_10, rectBase_11, rectBase_12, rectBase_13; int winXF, topA, topC, topB; int loopIndex_01, loopIndex_02; SkillManager** loopIndex_03; int loopIndex_04, loopIndex_05; SkillManager** loopIndex_06; int loopIndex_07;
    InitializeOverlayProperties_t* pw;
    int* pr;   // the layout-row base: this + screenModeIndex * 0x20 as int*, so pr + 0x263c2 is PartyWinLayout[screenModeIndex] and pr + 0x263f2 TargetWinLayout[screenModeIndex]; later it holds InventoryWin / AltAdvWin. Kept: measured 0 of 4 as PartyWinLayout[screenModeIndex], as (int*)rectBase_01 + 0x263c2, and as a typed pr = &PlayerWinLayout[screenModeIndex] read pr[PartyWinLayout - PlayerWinLayout]
    InitializeOverlayProperties_t* pq;
    InitializeOverlayProperties_t* winProps;
    EQ_Button* button;
    InitializeOverlayProperties_t* win;   // the window read for setRect: each read clears its Changed flag   // the Buttons walks that find a scroll thumb's / spell slot's button by Id
    int temp;
    int coordA;
    int coordB;
    char code;
    short skill;
    short skill2;
    short hasIt;
    char skillCount;
    int (__stdcall* setRect)(void*, int, int, int, int);

    gridRow = 0;
    yPosition = 0;

    if (g_pCharInfo == 0)
        return;
    if (g_pSelf == 0)
        return;

    Unknown63F84 = 0;

    do {
    if (g_ScreenMode == 2) {
        if (g_mouse_screen_res_x != 0x320) {
            if (g_mouse_screen_res_x == 0x400) {
                screenModeIndex = 3;
                goto W1JOIN;
            }
            if (g_mouse_screen_res_x == 0x500) {
                screenModeIndex = 4;
            } else {
                screenModeIndex = (((g_mouse_screen_res_x != 0x640) - 1) & 4) + 1;
            }
        } else {
            screenModeIndex = 2;
        }

W1JOIN:
        pq = &PartyWin;
        PlayerWin.Changed = 0;
        int f8v = PlayerWin.IsMoving;
        if (f8v != 0) {
            rectBase_01 = (int)((int*)this + screenModeIndex * 8);
            pr = (int*)rectBase_01;
            PlayerWin = PlayerWinLayout[screenModeIndex];
            PlayerWin.Changed = 1;
            PlayerWin.IsMoving = 1;
        } else {
            rectBase_01 = (int)((int*)this + screenModeIndex * 8);
            pr = (int*)rectBase_01;
            PlayerWin = PlayerWinLayout[screenModeIndex];
            goto LAB_W2;
        }
        if (f8v != 0) {
LAB_W2:

        pw = &TargetWin;
        PartyWin.Changed = 0;
        if (PartyWin.IsMoving != 0) {
            *pq = *(InitializeOverlayProperties_t*)(pr + 0x263c2);   // PartyWinLayout[screenModeIndex] through pr (see its declaration)
            PartyWin.Changed = 1;
            PartyWin.IsMoving = 1;
        } else {
            *pq = *(InitializeOverlayProperties_t*)(pr + 0x263c2);   // PartyWinLayout[screenModeIndex] through pr (see its declaration)
        }

        TargetWin.Changed = 0;
        if (TargetWin.IsMoving != 0) {
            *pw = *(InitializeOverlayProperties_t*)(pr + 0x263f2);   // TargetWinLayout[screenModeIndex] through pr
            TargetWin.Changed = 1;
            TargetWin.IsMoving = 1;
        } else {
            *pw = *(InitializeOverlayProperties_t*)(pr + 0x263f2);   // TargetWinLayout[screenModeIndex] through pr
        }

        pw = &SpellsWin;
        pw->Changed = 0;
        if (pw->IsMoving != 0) {
            *pw = SpellsWinLayout[screenModeIndex];
            pw->Changed = 1;
            pw->IsMoving = 1;
        } else {
            *pw = SpellsWinLayout[screenModeIndex];
        }
        pq = &SpellsWinLayout[screenModeIndex];

        pw->Changed = 0;
        if (pw->Height != 0xd8) {
            pw->Changed = 1;
            pw->Height = 0xd8;
            pq->Changed = 1;
            pq->Height = 0xd8;
        }
        pw->Changed = 0;
        if (pw->Width != 0x28) {
            pw->Changed = 1;
            pw->Width = 0x28;
            pq->Changed = 1;
            pq->Width = 0x28;
        }

        winProps = &HotButtonWin;
        winProps->Changed = 0;
        if (winProps->IsMoving != 0) {
            *winProps = HotButtonWinLayout[screenModeIndex];
            winProps->Changed = 1;
            winProps->IsMoving = 1;
        } else {
            *winProps = HotButtonWinLayout[screenModeIndex];
        }

        pq = &HotButtonWinLayout[screenModeIndex];
        winProps->Changed = 0;
        if (winProps->Height != 0xec) {
            winProps->Changed = 1;
            winProps->Height = 0xec;
            pq->Changed = 1;
            pq->Height = 0xec;
        }
        winProps->Changed = 0;
        if (winProps->Width != 0x5c) {
            winProps->Changed = 1;
            winProps->Width = 0x5c;
            pq->Changed = 1;
            pq->Width = 0x5c;
        }
        winProps->Changed = 0;
        yA = g_mouse_screen_res_y + -0xed;
        if (winProps->Y > yA) {
            winProps->Changed = 1;
            winProps->Y = yA;
            yA = g_mouse_screen_res_y + -0xed;
            pq->Changed = 1;
            pq->Y = yA;
        }

        winProps = &MainMenuWin;
        pw = &AffectWin;
        pq = &AffectWin;
        pw->Changed = 0;
        if ((pw->IsMoving == 0) && (pq->Changed = 0, pq->IsResizing == 0)) {
            AffectWin = AffectWinLayout[screenModeIndex];
        } else {
            pw->Changed = 0;
            if (pq->IsResizing != 0) {                 AffectWin = AffectWinLayout[screenModeIndex];                 pq->Changed = 1;                 pq->IsResizing = 1;             } else {                 AffectWin = AffectWinLayout[screenModeIndex];                 pw->Changed = 1;                 pw->IsMoving = 1;             }
        }

        pr = (int*)&InventoryWin;
        MainMenuWin.Changed = 0;
        if (MainMenuWin.IsMoving != 0) {
            *winProps = MainMenuWinLayout[screenModeIndex];
            MainMenuWin.Changed = 1;
            MainMenuWin.IsMoving = 1;
        } else {
            *winProps = MainMenuWinLayout[screenModeIndex];
        }

        winProps = &TrackWin;
        InventoryWin.Changed = 0;
        if (InventoryWin.IsMoving != 0) {
            *(InitializeOverlayProperties_t*)pr = InventoryWinLayout[screenModeIndex];
            InventoryWin.Changed = 1;
            InventoryWin.IsMoving = 1;
        } else {
            *(InitializeOverlayProperties_t*)pr = InventoryWinLayout[screenModeIndex];
        }

        pr = (int*)&AltAdvWin;
        TrackWin.Changed = 0;
        if (TrackWin.IsMoving != 0) {
            *winProps = TrackWinLayout[screenModeIndex];
            TrackWin.Changed = 1;
            TrackWin.IsMoving = 1;
        } else {
            *winProps = TrackWinLayout[screenModeIndex];
        }

        winProps = &FacePickerWin;
        AltAdvWin.Changed = 0;
        if (AltAdvWin.IsMoving != 0) {
            *(InitializeOverlayProperties_t*)pr = AltAdvWinLayout[screenModeIndex];
            AltAdvWin.Changed = 1;
            AltAdvWin.IsMoving = 1;
        } else {
            *(InitializeOverlayProperties_t*)pr = AltAdvWinLayout[screenModeIndex];
        }

        FacePickerWin.Changed = 0;
        if (FacePickerWin.IsMoving != 0) {
            *winProps = FacePickerWinLayout[screenModeIndex];
            FacePickerWin.Changed = 1;
            FacePickerWin.IsMoving = 1;
        } else {
            *winProps = FacePickerWinLayout[screenModeIndex];
        }
        break;
        }
    }
    {
        PlayerWin = PlayerWinLayout[0];
        screenModeIndex = 0;
        PartyWin = PartyWinLayout[0];
        TargetWin = TargetWinLayout[0];
        SpellsWin = SpellsWinLayout[0];
        winProps = &HotButtonWin;
        *winProps = HotButtonWinLayout[0];
        AffectWin = AffectWinLayout[0];
        MainMenuWin = MainMenuWinLayout[0];
        InventoryWin = InventoryWinLayout[0];
        TrackWin = TrackWinLayout[0];
        AltAdvWin = AltAdvWinLayout[0];
        FacePickerWin = FacePickerWinLayout[0];
        if (screenModeIndex != 0) goto W1JOIN;
    }
    } while (0);

    ChatWin = ChatWinLayout[screenModeIndex];
    ItemDataWin = ItemDataWinLayout[screenModeIndex];

    if (screenModeIndex != 0) {
        if (g_HidePlayerWin != 0) {   // 0x007cf230
            pw = &PlayerWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &PlayerWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
            { InitializeOverlayProperties_t* pz = pq; if (pz != pq) goto W1JOIN; }
        } else {
            PlayerWin.Changed = 1;
            PlayerWin.Visible = 1;
        }
        if (g_HidePartyWin != 0) {   // 0x007cf234
            pw = &PartyWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &PartyWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            PartyWin.Changed = 1;
            PartyWin.Visible = 1;
        }
        if (g_HideTargetWin != 0) {   // 0x007cf238
            pw = &TargetWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &TargetWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            TargetWin.Changed = 1;
            TargetWin.Visible = 1;
        }
        if (g_HideSpellsWin != 0) {   // 0x007cf23c
            pw = &SpellsWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &SpellsWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            SpellsWin.Changed = 1;
            SpellsWin.Visible = 1;
        }
        pq = &HotButtonWin;
        pw = &HotButtonWin;
        if (g_HideHotboxWin != 0) {   // 0x007cf244
            pw->Changed = 1;
            pq->Visible = 0;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            pw->Changed = 1;
            pq->Visible = 1;
        }
        if (g_HideBuffWin != 0) {   // 0x007cf240
            pw = &AffectWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &AffectWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            AffectWin.Changed = 1;
            AffectWin.Visible = 1;
        }
        if (g_HideChatWin != 0) {   // 0x007cf248
            pw = &ChatWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &ChatWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            ChatWin.Changed = 1;
            ChatWin.Visible = 1;
        }
        if (g_HideMainMenuWin != 0) {   // 0x007cf24c
            pw = &MainMenuWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &MainMenuWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            MainMenuWin.Changed = 1;
            MainMenuWin.Visible = 1;
        }
        if (g_0x007cf250 != 0) {
            pw = &AltAdvWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &AltAdvWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            AltAdvWin.Changed = 1;
            AltAdvWin.Visible = 1;
        }
        if (g_0x007cf258 != 0) {
            pw = &FacePickerWin;
            pw->Changed = 1;
            pw->Visible = 0;
            pq = &FacePickerWin;
            pq->Changed = 1;
            pq->X = 2000;
            pq->Y = 2000;
        } else {
            FacePickerWin.Changed = 1;
            FacePickerWin.Visible = 1;
        }
        if (TrackSelectionOpen != 0) {
            TrackWin.Changed = 1;
            TrackWin.Visible = 1;
        } else {
            TrackWin.Changed = 1;
            TrackWin.Visible = 0;
        }
    }

    g_pTextIO->Deactivate();
    g_pTextIO->Activate();
    g_0x007989dc = 0;
    g_0x007989d4 = EqGetTime();
    if (CurrentScreen == 4) {
        ShowCharacterDoll = 1;
    } else {
        ShowCharacterDoll = 0;
    }
    g_0x00809440 = 0;
    if ((g_pHSlider2 != 0) && (g_pHSlider2->Active != 0)) {
        g_pHSlider2->Deactivate();
    }
    if ((g_pHSlider != 0) && (g_pHSlider->Active != 0)) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }
    if (g_ScreenMode != 2) {
        if ((g_pBag1 != 0) && (g_pBag1->Active != 0)) {
            g_pBag1->move(g_pBag1->DestRect[0], g_pBag1->DestRect[1]); // 0x0043e04d
        }
        if ((g_pBag2 != 0) && (g_pBag2->Active != 0)) {
            g_pBag2->move(g_pBag2->DestRect[0], g_pBag2->DestRect[1]); // 0x0043e04d
        }
    }
    if ((InspectActive != 0) && (g_pTarget == g_pSelf)) {
        short skillIndex = (short)strlen(g_InspectMessage);  // 0x007F69FA; 0x005c69d0
        char* charPtr = g_InspectMessage;   // 0x007f69fa
        if (0 < skillIndex) {
            int temp;
            temp = (int)skillIndex;
            do {
                if (0 < *charPtr) {
                    g_0x00809440 = g_0x00809440 + *(int*)(g_0x00809448 + *charPtr * 4);
                }
                charPtr = charPtr + 1;
                temp = temp + -1;
            } while (temp != 0);
        }
    }
    ManualLineCount = 0;
    ManualTopLine = 0;
    g_InspectLineCount = 0;   // 0x007f69f8
    Feedback_Struct& feedback = g_Feedback;   // the feedback / bug message's global at 0x007f6afb, cleared
    strcpy(feedback.name, &g_0x0062ffe0);  // 0x005c63c0
    strcpy(feedback.Unknown040, &g_0x0062ffe0);  // 0x005c63c0
    strcpy(feedback.Unknown060, &g_0x0062ffe0);  // 0x005c63c0
    // Unknown065 .. message through their own placed symbols on purpose, as in CFeedbackWnd::WndNotification
    strcpy(feedback.Unknown065, &g_0x0062ffe0);  // feedback.Unknown065; 0x005c63c0
    feedback.canDuplicate = 0;   // 0x007f6b64
    feedback.isCrash = 0;   // 0x007f6b65
    strcpy(feedback.message, &g_0x0062ffe0);  // feedback.message; 0x005c63c0
    List0ScrollDragging = 0;
    GmTeachableScrollDragging = 0;
    GmKnownScrollDragging = 0;
    TrackScrollDragging = 0;
    if (TrackSelectionOpen == 0) {
        TrackTopIndex = 0;
        TrackCount = 0;
    }
    SkillListTop = 0;
    SelectedItem = 0;
    SelectedItemIndex = (short)0xffff;
    KeymapEditIndex = 0;
    KeymapEditAlternate = 0;
    Unknown98B84 = 0;
    LastActionCode = (short)0xffff;
    Unknown5F2E4 = 0;
    PressedAction = (short)0xffff;
    ReleasedAction = (short)0xffff;
    SpellbookOpenTime = 0;
    HoveredElementId = (short)0xffff;
    HelpHoverFrames = 0;
    NeedsRedraw = 1;
    Active = 1;
    DelButtons(); // 0x0046a4a6
    setRect = SetRect; // 0x005e32b0
    Buttons = 0;
    Unknown98B88 = (char)0xff;
    if (g_ScreenMode == 2) {
        int temp, value;
        pw = &PlayerWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x168), temp, value, temp + 8, value + 8);
        AddButton(0x168, (int*)(RCI(0x168)), -1, -1, 0, 0); // 0x0046a401
        pw = &PartyWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x169), temp, value, temp + 8, value + 8);
        AddButton(0x169, (int*)(RCI(0x169)), -1, -1, 0, 0); // 0x0046a401
        pw = &TargetWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x16a), temp, value, temp + 8, value + 8);
        AddButton(0x16a, (int*)(RCI(0x16a)), -1, -1, 0, 0); // 0x0046a401
        pw = &SpellsWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x16b), temp, value, temp + 8, value + 8);
        AddButton(0x16b, (int*)(RCI(0x16b)), -1, -1, 0, 0); // 0x0046a401
        pw = &HotButtonWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x16c), temp, value, temp + 8, value + 8);
        AddButton(0x16c, (int*)(RCI(0x16c)), -1, -1, 0, 0); // 0x0046a401
        pw = &AffectWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x16d), temp, value,
                     temp + 8, value + 8);
        AddButton(0x16d, (int*)(RCI(0x16d)), -1, -1, 0, 0); // 0x0046a401
        pw = &AffectWin;
        pw->Changed = 0;
        int pwX = pw->Width;
        pw->Changed = 0;
        int pwY = pw->Height;
        setRect(RCI(0x16e), pwX + temp + -8,
                     pwY + value + -8, pwX + temp, pwY + value);
        AddButton(0x16e, (int*)(RCI(0x16e)), -1, -1, 0, 0); // 0x0046a401
        pw = &MainMenuWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x16f), temp, value, temp + 8, value + 8);
        AddButton(0x16f, (int*)(RCI(0x16f)), -1, -1, 0, 0); // 0x0046a401
        pw = &TrackWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x171), temp, value, temp + 8, value + 8);
        AddButton(0x171, (int*)(RCI(0x171)), -1, -1, 0, 0); // 0x0046a401
        pw = &AltAdvWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x172), temp, value, temp + 8, value + 8);
        AddButton(0x172, (int*)(RCI(0x172)), -1, -1, 0, 0); // 0x0046a401
        pw = &FacePickerWin;
        pw->Changed = 0;
        temp = pw->X;
        pw->Changed = 0;
        value = pw->Y;
        setRect(RCI(0x174), temp, value, temp + 8, value + 8);
        AddButton(0x174, (int*)(RCI(0x174)), -1, -1, 0, 0); // 0x0046a401
        if (CurrentScreen == 4) {
            pq = &InventoryWin;
            pw = &InventoryWin;
            pq->Changed = 1;
            pq->Visible = 1;
            pw->Changed = 0;
            temp = pw->X;
            pw->Changed = 0;
            value = pw->Y;
            setRect(RCI(0x170), temp, value, temp + 8, value + 8);
            AddButton(0x170, (int*)(RCI(0x170)), -1, -1, 0, 0); // 0x0046a401
        } else {
            InventoryWin.Changed = 1;
            InventoryWin.Visible = 0;
        }
    }
    if ((((((char)g_pCharInfo->Expansions & 4) != 0) || ((char)g_pSelf->IsGameMaster != 0))) &&
        (g_ScreenMode == 2)) {
        pw = &AltAdvWin;
        pw->Changed = 0;
        if (pw->Visible != 0) {
            int temp, value;
            pw->Changed = 0;
            temp = pw->X;
            pw->Changed = 0;
            value = pw->Y;
            setRect(RCI(0x191), temp + 0x73, value + 9,
                         temp + 0xa0, value + 0x1d);
            setRect(RCI(0x192), temp + 0xaa, value + 9,
                         temp + 0xd7, value + 0x1d);
            setRect(RCI(0x193), temp + 0xe1, value + 9,
                         temp + 0x10e, value + 0x1d);
            setRect(RCI(0x194), temp + 0x11d, value + 0xb4,
                         temp + 0x145, value + 0xdc);
            setRect(RCI(0x195), temp + 0x11d, value + 0xe6,
                         temp + 0x145, value + 0x10e);
            setRect(RCI(0x198), temp + 0x11a, value + 0x122,
                         temp + 0x148, value + 0x133);
            setRect(RCI(0x196), temp + 0x110, value + 0x58,
                         temp + 0x124, value + 0x62);
            setRect(RCI(0x197), temp + 0x145, value + 0x58,
                         temp + 0x159, value + 0x62);
            AddButton(0x191, (int*)(RCI(0x191)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x192, (int*)(RCI(0x192)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x193, (int*)(RCI(0x193)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x194, (int*)(RCI(0x194)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x195, (int*)(RCI(0x195)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x198, (int*)(RCI(0x198)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x196, (int*)(RCI(0x196)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x197, (int*)(RCI(0x197)), -1, -1, 0, 0); // 0x0046a401
            {
                xPosition_01 = 0;
                do {
                    int yRow = value + 0x37 + xPosition_01 * 0xf;
                    setRect(RCI(xPosition_01 + 0x1f4),
                                 temp + 0xf, yRow, temp + 199, yRow + 0xe);
                    AddButton(0x1f4 + xPosition_01, (int*)(// 0x0046a401
                                 RCI(xPosition_01 + 0x1f4)),
                                 -1, -1, 0, 0);
                    xPosition_01 = xPosition_01 + 1;
                } while (xPosition_01 < 0x11);
            }
        }
    }
    if ((((((char)g_pCharInfo->Expansions & 4) != 0) || ((char)g_pSelf->IsGameMaster != 0))) &&
        (g_ScreenMode == 2)) {
        pw = &FacePickerWin;
        pw->Changed = 0;
        if (pw->Visible != 0) {
            int rectBottom, rectLeft, yBot1, coordB, coordA, temp, value;
            pw->Changed = 0;
            coordB = pw->X;
            pw->Changed = 0;
            coordA = pw->Y;
            yBot1 = coordA + 0x3c;

            temp = coordB + 0x23;
            rectBottom = coordB + 0xf;
            setRect(RCI(0x1af), rectBottom, coordA + 0x31, temp, yBot1);
            value = coordB + 0x87;
            rectLeft = coordB + 0x73;
            setRect(RCI(0x1b0), rectLeft, coordA + 0x31, value, yBot1);
            setRect(RCI(0x1b1), rectBottom, coordA + 0x45, temp, coordA + 0x50);
            setRect(RCI(0x1b2), rectLeft, coordA + 0x45, value, coordA + 0x50);
            setRect(RCI(0x1b3), rectBottom, coordA + 0x59, temp, coordA + 100);
            setRect(RCI(0x1b4), rectLeft, coordA + 0x59, value, coordA + 100);
            setRect(RCI(0x1b5), rectBottom, coordA + 0x6d, temp, coordA + 0x78);
            setRect(RCI(0x1b6), rectLeft, coordA + 0x6d, value, coordA + 0x78);
            setRect(RCI(0x1b7), rectBottom, coordA + 0x81, temp, coordA + 0x8c);
            setRect(RCI(0x1b8), rectLeft, coordA + 0x81, value, coordA + 0x8c);
            setRect(RCI(0x1b9), rectBottom, coordA + 0x95, temp, coordA + 0xa0);
            setRect(RCI(0x1ba), rectLeft, coordA + 0x95, value, coordA + 0xa0);
            setRect(RCI(0x1bc), rectBottom, coordA + 0xe1, coordB + 0x55, coordA + 0xf5);
            setRect(RCI(0x1bb), coordB + 0x5a, coordA + 0xe1, value, coordA + 0xf5);
            setRect(RCI(0x1bd), coordB + 0x34, coordA + 0xbe, coordB + 0x61, coordA + 0xd2);
            setRect(RCI(0x1be), rectBottom, coordA + 0xa9, temp, coordA + 0xb4);
            setRect(RCI(0x1bf), rectLeft, coordA + 0xa9, value, coordA + 0xb4);
            AddButton(0x1af, (int*)(RCI(0x1af)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b0, (int*)(RCI(0x1b0)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b1, (int*)(RCI(0x1b1)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b2, (int*)(RCI(0x1b2)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b3, (int*)(RCI(0x1b3)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b4, (int*)(RCI(0x1b4)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b5, (int*)(RCI(0x1b5)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b6, (int*)(RCI(0x1b6)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b7, (int*)(RCI(0x1b7)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b8, (int*)(RCI(0x1b8)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1b9, (int*)(RCI(0x1b9)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1ba, (int*)(RCI(0x1ba)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1bb, (int*)(RCI(0x1bb)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1bc, (int*)(RCI(0x1bc)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1bd, (int*)(RCI(0x1bd)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1be, (int*)(RCI(0x1be)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1bf, (int*)(RCI(0x1bf)), -1, -1, 0, 0); // 0x0046a401
        }
    }
    g_p3DView->UpdateRects(); // 0x0043bec9

    code = CurrentScreen;
    if ((code <= 3) || (code == 5)) {
LAB_0048bfa3:
        if (g_ScreenMode == 2) {
            int temp, coordB, value;
            pw = &MainMenuWin;
            pw->Changed = 0;
            temp = pw->X;
            pw->Changed = 0;
            coordB = pw->Y;
            setRect(RCI(0xe3), temp + 10, coordB + 4, temp + 0x6e, coordB + 0x18);
            setRect(RCI(0xe4), temp + 10, coordB + 0x18, temp + 0x6e, coordB + 0x2c);
            value = coordB + 0x40;
            setRect(RCI(0xe5), temp + 10, coordB + 0x2c, temp + 0x6e, value);
            setRect(RCI(0xed), temp, value, 0x280, 0x1e0);
        } else {
            setRect((void*)ScreenRects[code][0xe3], 0x212, 0xfd, 0x276, 0x10e);
            setRect(RCI(0xe4), 0x212, 0x112, 0x276, 0x123);
            setRect(RCI(0xe5), 0x212, 0x127, 0x276, 0x138);
            setRect(RCI(0xed), 0x20e, 0x141, 0x280, 0x1e0);
        }
        pw = &HotButtonWin;
        pw->Changed = 0;
        winX = pw->X;
        pw->Changed = 0;
        winY = pw->Y;
        if (g_ScreenMode == 2) {
            setRect(RCI(0xc8), winX + 4, winY + 0x10, winX + 0x2c, winY + 0x38);
            setRect(RCI(0xc9), winX + 0x30, winY + 0x10, winX + 0x58, winY + 0x38);
            setRect(RCI(0xca), winX + 4, winY + 0x3c, winX + 0x2c, winY + 100);
            setRect(RCI(0xcb), winX + 0x30, winY + 0x3c, winX + 0x58, winY + 100);
            setRect(RCI(0xcc), winX + 4, winY + 0x68, winX + 0x2c, winY + 0x90);
            setRect(RCI(0xcd), winX + 0x30, winY + 0x68, winX + 0x58, winY + 0x90);
            setRect(RCI(0xce), winX + 4, winY + 0x94, winX + 0x2c, winY + 0xbc);
            setRect(RCI(0xcf), winX + 0x30, winY + 0x94, winX + 0x58, winY + 0xbc);
            setRect(RCI(0xd0), winX + 4, winY + 0xc0, winX + 0x2c, winY + 0xec);
            setRect(RCI(0xd1), winX + 0x30, winY + 0xc0, winX + 0x58, winY + 0xec);
            setRect(RCI(0xd2), winX + 0x16, winY + 1, winX + 0x26, winY + 0xb);
            setRect(RCI(0xd3), winX + 0x36, winY + 1, winX + 0x46, winY + 0xb);
        } else {
            setRect(RCI(0xc8), winX + 8, winY + 0x10, winX + 0x31, winY + 0x39);
            setRect(RCI(0xc9), winX + 0x3a, winY + 0x10, winX + 99, winY + 0x39);
            setRect(RCI(0xca), winX + 8, winY + 0x42, winX + 0x31, winY + 0x6b);
            setRect(RCI(0xcb), winX + 0x3a, winY + 0x42, winX + 99, winY + 0x6b);
            setRect(RCI(0xcc), winX + 8, winY + 0x74, winX + 0x31, winY + 0x9d);
            setRect(RCI(0xcd), winX + 0x3a, winY + 0x74, winX + 99, winY + 0x9d);
            setRect(RCI(0xce), -0x578, -10, -0x582, -10);
            setRect(RCI(0xcf), -0x578, -10, -0x582, -10);
            setRect(RCI(0xd0), -0x578, -10, -0x582, -10);
            setRect(RCI(0xd1), -0x578, -10, -0x582, -10);
            setRect(RCI(0xd2), winX + 0x1e, winY + 1, winX + 0x36, winY + 0xb);
            setRect(RCI(0xd3), winX + 0x3e, winY + 1, winX + 0x56, winY + 0xb);
        }
        pw = &SpellsWin;
        pw->Changed = 0;
        xC = pw->X;
        pw->Changed = 0;
        loopCount = pw->Y;
        if (g_ScreenMode == 2) {
            counter = xC + 0x26;
            winY = xC + 8;
            loopCount = loopCount + 6;
            loopIndex_01 = 0;
            xPosition_02 = 8;
            do {
                int yTop = loopCount + loopIndex_01 * 0x1a;
                setRect(RCI(loopIndex_01 + 0xd4),
                             winY, yTop, counter, yTop + 0x14);
                loopIndex_01 = loopIndex_01 + 1;
                xPosition_02 = xPosition_02 + -1;
            } while (xPosition_02 != 0);
        } else {
            loopIndex_05 = xC + 0x30;
            winY = xC + 0x12;
            loopCount = loopCount + 6;
            xPosition_03 = 0;
            counter = 8;
            do {
                int yTop2 = loopCount + xPosition_03 * 0x26;
                setRect(RCI(xPosition_03 + 0xd4),
                             winY, yTop2, loopIndex_05, yTop2 + 0x18);
                xPosition_03 = xPosition_03 + 1;
                counter = counter + -1;
            } while (counter != 0);
        }
        pw = &PlayerWin;
        win = &PlayerWin; win->Changed = 0; winX = win->X;
        win = &PlayerWin; win->Changed = 0; winY = win->Y;
        win = &PlayerWin; win->Changed = 0; widthD = win->Width;
        setRect(RCI(0xfc), winX, winY, widthD + winX, (win = &PlayerWin, win->Changed = 0, win->Height) + winY);
        pw = &PartyWin;
        win = &PartyWin; win->Changed = 0; winX = win->X;
        win = &PartyWin; win->Changed = 0; winY = win->Y;
        win = &PartyWin; win->Changed = 0; rightE = win->Width;
        setRect(RCI(0xfd), winX, winY, rightE + winX, (win = &PartyWin, win->Changed = 0, win->Height) + winY);
        rightE = rightE + winX + -0x14;
        value = winX + 10;
        setRect(RCI(0xfe), value, winY, rightE, winY + 0x15);
        setRect(RCI(0xff), value, winY + 0x16, rightE, winY + 0x2b);
        setRect(RCI(0x100), value, winY + 0x2c, rightE, winY + 0x41);
        setRect(RCI(0x101), value, winY + 0x42, rightE, winY + 0x57);
        setRect(RCI(0x102), value, winY + 0x58, rightE, winY + 0x6e);
        if (g_ScreenMode != 2) {
            if ((((g_pCharInfo == 0) || (code = (char)g_pCharInfo->Class, code == CLASS_WARRIOR)) ||
                 (code == CLASS_MONK)) || (code == CLASS_ROGUE)) {
                setRect(RCI(0xde), 0xc, 0x41, 0x50, 0x100);
            } else {
                setRect(RCI(0xde), 0xc, 0x41, 0x50, 0xcd);
                setRect(RCI(0xdf), 0xc, 0xce, 0x50, 0x112);
            }
            if (g_ScreenMode != 2) goto LAB_0048c8a3;
        }
LAB_0048c993:
        pw = &MainMenuWin;
        pw->Changed = 0;
        winXF = pw->X;
        pw->Changed = 0;
        topF = pw->Y;
        rightF = winXF + 0x6e;
        leftF = winXF + 10;
        setRect(RCI(0xe6), leftF, topF + 0x4b, rightF, topF + 0x5f);
        setRect(RCI(0xe7), leftF, topF + 0x5f, rightF, topF + 0x73);
        setRect(RCI(0xe8), leftF, topF + 0x73, rightF, topF + 0x87);
        setRect(RCI(0xe9), leftF, topF + 0x87, rightF, topF + 0x9b);
        bottomF = topF + 0xaf;
        setRect(RCI(0xea), leftF, topF + 0x9b, rightF, bottomF);
        topF = topF + 0xc3;
        setRect(RCI(0xeb), leftF, bottomF, rightF, topF);
    }
    else {
        if (g_ScreenMode == 2) {
            if (code == CLASS_RANGER) goto LAB_0048bfa3;
            goto LAB_0048c993;
        }
LAB_0048c8a3:
        setRect(RCI(0xe6), 0x212, 0x14b, 0x276, 0x15c);
        setRect(RCI(0xe7), 0x212, 0x162, 0x276, 0x173);
        setRect(RCI(0xe8), 0x212, 0x179, 0x276, 0x18a);
        setRect(RCI(0xe9), 0x212, 400, 0x276, 0x1a1);
        setRect(RCI(0xea), 0x212, 0x1a7, 0x276, 0x1b8);
        setRect(RCI(0xeb), 0x212, 0x1be, 0x276, 0x1cf);
    }
    if (g_ScreenMode != 2) {
        setRect(RCI(0xf0), 0x216, 0x149, 0x23e, 0x171);
        setRect(RCI(0xf1), 0x247, 0x149, 0x26f, 0x171);
        setRect(RCI(0xf2), 0x216, 0x17a, 0x23e, 0x1a2);
        setRect(RCI(0xf3), 0x247, 0x17a, 0x26f, 0x1a2);
        setRect(RCI(0xf4), 0x216, 0x1ab, 0x23e, 0x1d2);
        setRect(RCI(0xf5), 0x247, 0x1ab, 0x26f, 0x1d2);
    } else {
        int temp, coordA, value, coordB;
        int yb;
        pw = &MainMenuWin;
        pw->Changed = 0;
        int xb = pw->X;
        pw->Changed = 0;
        topA = pw->Y;
        yb = topA + 0x6d;
        temp = xb + 0x37;
        int left = xb + 0xf;
        setRect(RCI(0xf0), left, topA + 0x45, temp, yb);
        coordA = xb + 0x73;
        value = xb + 0x41;
        setRect(RCI(0xf1), value, topA + 0x45, coordA, yb);
        setRect(RCI(0xf2), left, topA + 0x72, temp, topA + 0x9a);
        setRect(RCI(0xf3), value, topA + 0x72, coordA, topA + 0x9a);
        coordB = topA + 199;
        int yt2 = topA + 0x9f;
        setRect(RCI(0xf4), left, yt2, temp, coordB);
        setRect(RCI(0xf5), value, yt2, coordA, coordB);
    }
    if (g_ScreenMode != 2) {
        int coordB, value, coordA;
        setRect((void*)ScreenRects[2][0xf6], 0x216, 0x149, 0x23e, 0x171);
        setRect((void*)ScreenRects[2][0xf7], 0x247, 0x149, 0x26f, 0x171);
        setRect((void*)ScreenRects[2][0xf8], 0x216, 0x17a, 0x23e, 0x1a2);
        setRect((void*)ScreenRects[2][0xf9], 0x247, 0x17a, 0x26f, 0x1a2);
        setRect((void*)ScreenRects[2][0xfa], 0x216, 0x1ab, 0x23e, 0x1d2);
        coordB = 0x1d2;
        value = 0x26f;
        topC = 0x1ab;
        coordA = 0x247;
        setRect((void*)ScreenRects[2][0xfb], coordA, topC, value, coordB);
    } else {
        int temp, coordA, value, coordB;
        int yb;
        pw = &MainMenuWin;
        pw->Changed = 0;
        int xb = pw->X;
        pw->Changed = 0;
        topB = pw->Y;
        yb = topB + 0x6d;
        temp = xb + 0x37;
        int left = xb + 0xf;
        setRect(RCI(0xf6), left, topB + 0x45, temp, yb);
        coordA = xb + 0x73;
        value = xb + 0x41;
        setRect(RCI(0xf7), value, topB + 0x45, coordA, yb);
        setRect(RCI(0xf8), left, topB + 0x72, temp, topB + 0x9a);
        setRect(RCI(0xf9), value, topB + 0x72, coordA, topB + 0x9a);
        coordB = topB + 199;
        int yt2 = topB + 0x9f;
        setRect(RCI(0xfa), left, yt2, temp, coordB);
        setRect(RCI(0xfb), value, yt2, coordA, coordB);
    }
    if (g_ScreenMode != 2) {
        loopIndex_02 = 0;
        xPosition_04 = 0x14b;
        loopCount = 6;
        do {
            setRect(RCI(loopIndex_02 + 0x39),
                         0x212, xPosition_04, 0x240, xPosition_04 + 0x11);
            setRect(RCI(loopIndex_02 + 0x3f),
                         0x246, xPosition_04, 0x274, xPosition_04 + 0x11);
            loopIndex_02 = loopIndex_02 + 1;
            xPosition_04 = xPosition_04 + 0x17;
            loopCount = loopCount + -1;
        } while (loopCount != 0);
        setRect(RCI(0x45), 0xd1, 0x14a, 0x10f, 0x159);
        setRect(RCI(0x46), 0x19b, 0x149, 0x1ad, 0x15b);
        setRect(RCI(0x47), 0x75, 0x15e, 0x207, 0x170);
        setRect(RCI(0x48), 0x75, 0x172, 0x207, 0x184);
        setRect(RCI(0x49), 0x75, 0x186, 0x207, 0x198);
        setRect(RCI(0x4a), 0x75, 0x19a, 0x207, 0x1ac);
        setRect(RCI(0x4b), 0x75, 0x1ae, 0x207, 0x1c0);
        setRect(RCI(0x4c), 0x75, 0x1c4, 0xa3, 0x1d5);
        setRect(RCI(0x4d), 0x1d9, 0x1c4, 0x207, 0x1d5);
        setRect(RCI(0x4e), 0x226, 0x13d, 0x236, 0x147);
        setRect(RCI(0x4f), 0x24e, 0x13d, 0x25e, 0x147);
    } else {
            int temp, value, coordA, coordB;
        pw = &MainMenuWin;
        int loopIndexE = 0;
        loopCount = 6;
        pw->Changed = 0;
        winY = pw->X;
        pw->Changed = 0;
        winX = pw->Y;
        xPosition_05 = winX + 0x50;
        do {
            int yTop = xPosition_05 + loopIndexE * 0x14;
            setRect(RCI(loopIndexE + 0x39),
                         winY + 0xc, yTop, winY + 0x3a, yTop + 0x11);
            setRect(RCI(loopIndexE + 0x3f),
                         winY + 0x40, yTop, winY + 0x6e, yTop + 0x11);
            loopIndexE = loopIndexE + 1;
            loopCount = loopCount + -1;
        } while (loopCount != 0);
        setRect(RCI(0x4e), winY + 0x20, winX + 0x42, winY + 0x30, winX + 0x4c);
        setRect(RCI(0x4f), winY + 0x48, winX + 0x42, winY + 0x58, winX + 0x4c);
        winY = g_mouse_screen_res_x / 2 - 0xd0;
        winX = g_mouse_screen_res_y / 2 - 0x50;
        setRect(RCI(0x45), winY + 0x62, winX + 0xa, winY + 0xa0, winX + 0x19);
        setRect(RCI(0x46), winY + 0x12c, winX + 0xa, winY + 0x13e, winX + 0x19);
        rightP = winY + 0x198;
        coordB = winY + 6;
        setRect(RCI(0x47), coordB, winX + 0x1e, rightP, winX + 0x30);
        setRect(RCI(0x48), coordB, winX + 0x32, rightP, winX + 0x44);
        setRect(RCI(0x49), coordB, winX + 0x46, rightP, winX + 0x58);
        setRect(RCI(0x4a), coordB, winX + 0x5a, rightP, winX + 0x6c);
        setRect(RCI(0x4b), coordB, winX + 0x6e, rightP, winX + 0x80);
        int yBot2 = winX + 0x95;
        value = winX + 0x84;
        setRect(RCI(0x4c), coordB, value, winY + 0x34, yBot2);
        setRect(RCI(0x4d), winY + 0x16a, value, rightP, yBot2);
    }

    switch (CurrentScreen) {
    case 0:
        AddButton(0xe6, (int*)(RCI(0xe6)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xe7, (int*)(RCI(0xe7)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xe8, (int*)(RCI(0xe8)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xe9, (int*)(RCI(0xe9)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xeb, (int*)(RCI(0xeb)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xea, (int*)(RCI(0xea)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 1:
        AddButton(0xf0, (int*)((void*)ScreenRects[1][0xf0]), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf1, (int*)(RCI(0xf1)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf2, (int*)(RCI(0xf2)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf3, (int*)(RCI(0xf3)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf4, (int*)(RCI(0xf4)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf5, (int*)(RCI(0xf5)), -1, -1, 0, 0); // 0x0046a401
        SkillListCount = 0;
        for (temp = 0; temp < 100; temp = temp + 1) SkillList[temp] = -1;
        screenModeIndex = 0;
        skill2 = 0;
        loopIndex_03 = SkillDict;
        do {
            hasIt = (g_pCharInfo->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)((unsigned char)skill2);   // 0x004b9f08 (re-typed: the caller's unsigned char argument kept, as Fixed row 419)
            if ((hasIt != 0) && ((*loopIndex_03)->Unknown09 != 0)) {
                temp = (int)(short)screenModeIndex;
                screenModeIndex = screenModeIndex + 1;
                SkillList[temp] = skill2;
            }
            loopIndex_03++;
            skill2 = skill2 + 1;
        } while (skill2 < 100);
        skill2 = 0;
        loopIndex_04 = 0;
        do {
            if (g_pCharInfo->Innates[loopIndex_04] != 0xff) {
                switch (loopIndex_04) {
                case 5:
                case 7:
                case 0xb:
                    SkillList[(short)screenModeIndex++] = (short)(skill2 + 100);
                    break;
                }
            }
            skill2 = skill2 + 1;
            loopIndex_04 = loopIndex_04 + 1;
        } while (skill2 < 0x19);
        if (g_pCharInfo->Innates[2] != 0xff) {
            g_pCharInfo->Innates[2] = 0xff;
        }
        SkillListCount = (int)(char)screenModeIndex;
        if (PickingAbilitySkill != 0) {
            int gridIdx = 0;
            screenModeIndex = 0;
            xPosition_06 = g_mouse_screen_res_x / 2 + 0x85;
            loopIndex_05 = (g_mouse_screen_res_y + -0x1e0) / 2 + 0xfe;
            if (0 < SkillListCount) {
                gridIdx = 0;
                do {
                    gridRow = gridIdx / 6;
                    yPosition = gridIdx % 6;
                    if (g_ScreenMode == 2) {
                        setRect(RCI(0x145 + gridIdx), xPosition_06 - (short)yPosition * 0x42,
                                loopIndex_05 - (short)gridRow * 0x42,
                                xPosition_06 - (short)yPosition * 0x42 + 0x41,
                                loopIndex_05 - (short)gridRow * 0x42 + 0x41);
                        AddButton(screenModeIndex + 0x145, (int*)(RCI(0x145 + gridIdx)), -1, -1, 0, 0); // 0x0046a401
                    } else {
                        setRect(RCI(0x145 + gridIdx), (short)yPosition * -0x42 + 0x1c5,
                                (short)gridRow * -0x42 + 0xfe,
                                (short)yPosition * -0x42 + 0x206,
                                (short)gridRow * -0x42 + 0x13f);
                        AddButton(screenModeIndex + 0x145, (int*)(RCI(0x145 + gridIdx)), -1, -1, 0, 0); // 0x0046a401
                    }
                    screenModeIndex = screenModeIndex + 1;
                    gridIdx = (int)(short)screenModeIndex;
                } while (gridIdx < SkillListCount);
            }
            if (SkillListCount != 0) {
                if (g_ScreenMode == 2) {
                    setRect(RCI(0x163), xPosition_06 - (short)yPosition * 0x42 + -0x18,
                            loopIndex_05 - (short)gridRow * 0x42 + -0x18,
                            xPosition_06 - (short)yPosition * 0x42,
                            loopIndex_05 - (short)gridRow * 0x42);
                } else {
                    setRect(RCI(0x163), 0x1ad - (short)yPosition * 0x42,
                            0xe6 - (short)gridRow * 0x42,
                            0x1c5 - (short)yPosition * 0x42,
                            0xfe - (short)gridRow * 0x42);
                }
                AddButton(0x163, (int*)(RCI(0x163)), -1, -1, 0, 0); // 0x0046a401
            }
        }
        break;
    case 2:
        AddButton(0xf6, (int*)((void*)ScreenRects[2][0xf6]), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf7, (int*)(RCI(0xf7)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf8, (int*)(RCI(0xf8)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf9, (int*)(RCI(0xf9)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xfa, (int*)(RCI(0xfa)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xfb, (int*)(RCI(0xfb)), -1, -1, 0, 0); // 0x0046a401
        CombatSkillCount = 0;
        for (temp = 0; temp < 100; temp = temp + 1) SkillList[temp] = -1;
        screenModeIndex = 0;
        skill = 0;
        loopIndex_06 = SkillDict;
        do {
            hasIt = (g_pCharInfo->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)((unsigned char)skill);   // 0x004b9f08 (re-typed: the caller's unsigned char argument kept, as Fixed row 419)
            if (((hasIt != 0) && ((*loopIndex_06)->Unknown09 != 0)) &&
                ((*loopIndex_06)->AltTimer != 0)) {
                temp = (int)(short)screenModeIndex;
                screenModeIndex = screenModeIndex + 1;
                SkillList[temp] = skill;
            }
            loopIndex_06++;
            skill = skill + 1;
        } while (skill < 100);
        skill = 0;
        loopIndex_07 = 0;
        do {
            if (g_pCharInfo->Innates[loopIndex_07] != 0xff) {
                switch (loopIndex_07) {
                case 5:
                case 7:
                case 0xb:
                    SkillList[(short)screenModeIndex++] = (short)(skill + 100);
                    break;
                }
            }
            skill = skill + 1;
            loopIndex_07 = loopIndex_07 + 1;
        } while (skill < 0x19);
        CombatSkillCount = (int)(char)screenModeIndex;
        if (PickingCombatSkill != 0) {
            int xPosition2, loopIndex2, gridIdx2;
            screenModeIndex = 0;
            xPosition2 = g_mouse_screen_res_x / 2 + 0x85;
            loopIndex2 = (g_mouse_screen_res_y + -0x1e0) / 2 + 0xfe;
            if (0 < CombatSkillCount) {
                gridIdx2 = 0;
                do {
                    gridRow = gridIdx2 / 6;
                    yPosition = gridIdx2 % 6;
                    if (g_ScreenMode == 2) {
                        setRect(RCI(0x145 + gridIdx2), xPosition2 - (short)yPosition * 0x42,
                                loopIndex2 - (short)gridRow * 0x42,
                                xPosition2 - (short)yPosition * 0x42 + 0x41,
                                loopIndex2 - (short)gridRow * 0x42 + 0x41);
                        AddButton(screenModeIndex + 0x145, (int*)(RCI(0x145 + gridIdx2)), -1, -1, 0, 0); // 0x0046a401
                    } else {
                        setRect(RCI(0x145 + gridIdx2), (short)yPosition * -0x42 + 0x1c5,
                                (short)gridRow * -0x42 + 0xfe,
                                (short)yPosition * -0x42 + 0x206,
                                (short)gridRow * -0x42 + 0x13f);
                        AddButton(screenModeIndex + 0x145, (int*)(RCI(0x145 + gridIdx2)), -1, -1, 0, 0); // 0x0046a401
                    }
                    screenModeIndex = screenModeIndex + 1;
                    gridIdx2 = (int)(short)screenModeIndex;
                } while (gridIdx2 < CombatSkillCount);
            }
            if (CombatSkillCount != 0) {
                if (g_ScreenMode == 2) {
                    setRect(RCI(0x163), xPosition2 - (short)yPosition * 0x42 + -0x18,
                            loopIndex2 - (short)gridRow * 0x42 + -0x18,
                            xPosition2 - (short)yPosition * 0x42,
                            loopIndex2 - (short)gridRow * 0x42);
                } else {
                    setRect(RCI(0x163), 0x1ad - (short)yPosition * 0x42,
                            0xe6 - (short)gridRow * 0x42,
                            0x1c5 - (short)yPosition * 0x42,
                            0xfe - (short)gridRow * 0x42);
                }
                AddButton(0x163, (int*)(RCI(0x163)), -1, -1, 0, 0); // 0x0046a401
            }
        }
        break;
    case 3:
        short yPos01;   // 0x3f loop: ONE 0-based short counter; c2 strength-reduces (int)yPos01 -> idx IV [esp+0x2c] and yPos01+0x3f -> y IV [esp+0x28]
        yPos01 = 0;
        do {
            AddButton(yPos01 + 0x39, (int*)(RCI(0x39 + yPos01)), -1, -1, 0, 0); // 0x0046a401
            AddButton(yPos01 + 0x3f, (int*)(RCI(0x3f + yPos01)), -1, -1, 0, 0); // 0x0046a401
            yPos01 = yPos01 + 1;
        } while (yPos01 < 6);
        AddButton(0x4e, (int*)(RCI(0x4e)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x4f, (int*)(RCI(0x4f)), -1, -1, 0, 0); // 0x0046a401
        if (SocialEditOpen != 0) {
            AddButton(0x45, (int*)(RCI(0x45)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x46, (int*)(RCI(0x46)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x47, (int*)(RCI(0x47)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x48, (int*)(RCI(0x48)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x49, (int*)(RCI(0x49)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x4a, (int*)(RCI(0x4a)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x4b, (int*)(RCI(0x4b)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x4c, (int*)(RCI(0x4c)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x4d, (int*)(RCI(0x4d)), -1, -1, 0, 0); // 0x0046a401
        }
        break;
    case 4:
        if (g_ScreenMode == 2) {
            pw = &InventoryWin;
            pw->Changed = 0;
            winX = pw->X;
            pw->Changed = 0;
            winY = pw->Y;
            InventoryWin.Changed = 0;
            setRect((void*)ScreenRects[4][0x1], winX + 0x28, winY, winX + 0x50, winY + 0x28);
            setRect((void*)ScreenRects[4][0x5], winX + 0x50, winY, winX + 0x78, winY + 0x28);
            xI = winX + 0xa0;
            setRect((void*)ScreenRects[4][0x3], winX + 0x78, winY, xI, winY + 0x28);
            setRect((void*)ScreenRects[4][0x2], xI, winY, winX + 200, winY + 0x28);
            rightI = winX + 0xf0;
            setRect((void*)ScreenRects[4][0x4], winX + 200, winY, rightI, winY + 0x28);
            setRect((void*)ScreenRects[4][0xf], winX, winY + 0x28, winX + 0x28, winY + 0x50);
            setRect((void*)ScreenRects[4][0x9], winX + 0x28, winY + 0x28, winX + 0x50, winY + 0x50);
            setRect((void*)ScreenRects[4][0x7], winX + 0x50, winY + 0x28, winX + 0x78, winY + 0x50);
            setRect((void*)ScreenRects[4][0xc], winX + 0x78, winY + 0x28, xI, winY + 0x50);
            setRect((void*)ScreenRects[4][0xa], xI, winY + 0x28, winX + 200, winY + 0x50);
            setRect((void*)ScreenRects[4][0x10], winX + 200, winY + 0x28, rightI, winY + 0x50);
            setRect((void*)ScreenRects[4][0x6], winX, winY + 0x50, winX + 0x28, winY + 0x78);
            setRect((void*)ScreenRects[4][0x11], winX + 0x28, winY + 0x50, winX + 0x50, winY + 0x78);
            setRect((void*)ScreenRects[4][0x8], winX + 0x50, winY + 0x50, winX + 0x78, winY + 0x78);
            setRect((void*)ScreenRects[4][0x14], winX + 0x78, winY + 0x50, xI, winY + 0x78);
            setRect((void*)ScreenRects[4][0x12], xI, winY + 0x50, winX + 200, winY + 0x78);
            setRect((void*)ScreenRects[4][0x13], winX + 200, winY + 0x50, rightI, winY + 0x78);
            setRect((void*)ScreenRects[4][0xd], winX + 0x50, winY + 0x78, winX + 0x78, winY + 0xa0);
            setRect((void*)ScreenRects[4][0xe], winX + 0x78, winY + 0x78, xI, winY + 0xa0);
            setRect((void*)ScreenRects[4][0xb], xI, winY + 0x78, winX + 200, winY + 0xa0);
            setRect((void*)ScreenRects[4][0x15], winX + 200, winY + 0x78, rightI, winY + 0xa0);
                AddButton(0x1, (int*)(RCI(0x1)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x2, (int*)(RCI(0x2)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x3, (int*)(RCI(0x3)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x4, (int*)(RCI(0x4)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x5, (int*)(RCI(0x5)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xf, (int*)(RCI(0xf)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x9, (int*)(RCI(0x9)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x7, (int*)(RCI(0x7)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xc, (int*)(RCI(0xc)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xa, (int*)(RCI(0xa)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x10, (int*)(RCI(0x10)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x6, (int*)(RCI(0x6)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x11, (int*)(RCI(0x11)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x8, (int*)(RCI(0x8)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x14, (int*)(RCI(0x14)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x12, (int*)(RCI(0x12)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x13, (int*)(RCI(0x13)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xd, (int*)(RCI(0xd)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xe, (int*)(RCI(0xe)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xb, (int*)(RCI(0xb)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x15, (int*)(RCI(0x15)), -1, -1, 0, 0); // 0x0046a401
            counter = 4;
            int idx5 = 0;
            do {
                setRect((void*)ScreenRects[4][0x16 + idx5], xI, winY + 0xaa + idx5 * 0x28, winX + 200, winY + 0xd2 + idx5 * 0x28);
                setRect((void*)ScreenRects[4][0x1a + idx5], winX + 200, winY + 0xaa + idx5 * 0x28, rightI, winY + 0xd2 + idx5 * 0x28);
                idx5 = idx5 + 1;
                counter = counter + -1;
            } while (counter != 0);
            setRect((void*)ScreenRects[4][0x23], winX + 0x50, winY + 0xaa, winX + 0x96, winY + 0xd2);
            setRect((void*)ScreenRects[4][0x24], winX + 0x50, winY + 0xd2, winX + 0x96, winY + 0xfa);
            setRect((void*)ScreenRects[4][0x25], winX + 0x50, winY + 0xfa, winX + 0x96, winY + 0x122);
            setRect((void*)ScreenRects[4][0x26], winX + 0x50, winY + 0x122, winX + 0x96, winY + 0x14a);
            setRect((void*)ScreenRects[4][0x20], winX + 3, winY + 0xa0, winX + 0x4d, winY + 300);
            setRect((void*)ScreenRects[4][0x21], winX + 0xfa, winY + 0x17a, winX + 0x140, winY + 0x18e);
            setRect((void*)ScreenRects[4][0x22], winX + 10, winY + 0x17a, winX + 0x3c, winY + 0x18e);
            if (((InspectActive == 0) && (BankOpen == 0)) && (LootOpen == 0)) {
                setRect((void*)ScreenRects[4][0x199], winX + 0x5c, winY + 0x17a, winX + 0x89, winY + 0x18e);
                setRect((void*)ScreenRects[4][0x1c0], winX + 0xac, winY + 0x17a, winX + 0xd9, winY + 0x18e);
            } else {
                setRect((void*)ScreenRects[4][0x199], winX + 2000, winY + 2000, winX + 2000, winY + 2000);
                setRect((void*)ScreenRects[4][0x1c0], winX + 2000, winY + 2000, winX + 2000, winY + 2000);
            }
            setRect((void*)ScreenRects[4][0x1e], rightI, winY, winX + 0x122, winY + 0x14);
            setRect((void*)ScreenRects[4][0x1f], winX + 0x122, winY, winX + 0x154, winY + 0x14);
            {
                setRect((void*)ScreenRects[4][0x18b], winX + 0x100, winY + 0x1a, winX + 0x148, winY + 0x53);
                setRect((void*)ScreenRects[4][0x18c], winX + 0x100, winY + 0x53, winX + 0x148, winY + 0x8c);
                setRect((void*)ScreenRects[4][0x18d], winX + 0x100, winY + 0x8c, winX + 0x148, winY + 0xc5);
                setRect((void*)ScreenRects[4][0x18e], winX + 0x100, winY + 0xc5, winX + 0x148, winY + 0xfe);
                setRect((void*)ScreenRects[4][0x18f], winX + 0x100, winY + 0xfe, winX + 0x148, winY + 0x137);
                setRect((void*)ScreenRects[4][0x190], winX + 0x100, winY + 0x137, winX + 0x148, winY + 0x170);
            }
            setRect((void*)ScreenRects[4][0xee], 0x70, 0x147, 0x208, 0x1e0);
            setRect((void*)ScreenRects[4][0x28], 0x61, 0x23, 0x6c, 0x35);
            setRect((void*)ScreenRects[4][0x29], 0x61, 0x1c1, 0x6c, 0x1d3);
            setRect((void*)ScreenRects[4][0x2a], 0x61, 0x35, 0x6b, 0x40);
            setRect((void*)ScreenRects[4][0x123], 0x10, 0x1b2, 0x36, 0x1d2);
            setRect((void*)ScreenRects[4][0x124], 0x41, 0x1b2, 0x67, 0x1d2);
            rectBase_04 = &ScreenRects[4][0x115];
            int yPos03; yPos03 = 0x25;
            xPosition_07 = 8;
            do {
                setRect((void*)rectBase_04[-2], 0xb, yPos03, 0x39, yPos03 + 0x2e);
                setRect((void*)rectBase_04[-1], 0x3c, yPos03, 0x6a, yPos03 + 0x2e);
                yPos03 = yPos03 + 0x31;
                rectBase_04 = rectBase_04 + 2;
                xPosition_07 = xPosition_07 + -1;
            } while (xPosition_07 != 0);
            setRect((void*)ScreenRects[4][0x125], 0x1c, 0x1b, 0x5a, 0x31);
            setRect((void*)ScreenRects[4][0x126], 0x1c, 0x19b, 0x5a, 0x1b1);
            setRect((void*)ScreenRects[4][0x12c], 0xc, 0x23, 0x3a, 0x51);
            setRect((void*)ScreenRects[4][0x12d], 0x3d, 0x23, 0x6b, 0x51);
            setRect((void*)ScreenRects[4][0x12e], 0xc, 0x54, 0x3a, 0x82);
            setRect((void*)ScreenRects[4][0x12f], 0x3d, 0x54, 0x6b, 0x82);
            setRect((void*)ScreenRects[4][0x130], 0xc, 0x85, 0x3a, 0xb3);
            setRect((void*)ScreenRects[4][0x131], 0x3d, 0x85, 0x6b, 0xb3);
            setRect((void*)ScreenRects[4][0x132], 0xc, 0xb6, 0x3a, 0xe4);
            setRect((void*)ScreenRects[4][0x133], 0x3d, 0xb6, 0x6b, 0xe4);
            setRect((void*)ScreenRects[4][0x17e], 10, 0xeb, 0x6e, 0x13e);
            setRect((void*)ScreenRects[4][0x143], 0x2d, 0x164, 0x54, 0x18b);
            setRect((void*)ScreenRects[4][0x144], 0x24, 0x1ae, 0x5f, 0x1c9);
            setRect((void*)ScreenRects[4][0x136], 0x76, 0x23, 0xa4, 0x51);
            setRect((void*)ScreenRects[4][0x137], 0xa7, 0x23, 0xd5, 0x51);
            setRect((void*)ScreenRects[4][0x138], 0x76, 0x54, 0xa4, 0x82);
            setRect((void*)ScreenRects[4][0x139], 0xa7, 0x54, 0xd5, 0x82);
            setRect((void*)ScreenRects[4][0x13a], 0x76, 0x85, 0xa4, 0xb3);
            setRect((void*)ScreenRects[4][0x13b], 0xa7, 0x85, 0xd5, 0xb3);
            setRect((void*)ScreenRects[4][0x13c], 0x76, 0xb6, 0xa4, 0xe4);
            setRect((void*)ScreenRects[4][0x13d], 0xa7, 0xb6, 0xd5, 0xe4);
            setRect((void*)ScreenRects[4][0x13e], 0xc0, 0xf4, 0xcf, 0x103);
            setRect((void*)ScreenRects[4][0x13f], 0xc0, 0x105, 0xcf, 0x114);
            setRect((void*)ScreenRects[4][0x140], 0xc0, 0x115, 0xcf, 0x125);
            setRect((void*)ScreenRects[4][0x141], 0xc0, 0x126, 0xcf, 0x135);
            setRect((void*)ScreenRects[4][0x142], 0x73, 0xeb, 0xd7, 0x13e);
            setRect((void*)ScreenRects[4][0xaa], 0xc, 0x5a, 0x3a, 0x88);
            setRect((void*)ScreenRects[4][0xab], 0xc, 0x8b, 0x3a, 0xb9);
            setRect((void*)ScreenRects[4][0xac], 0xc, 0xbc, 0x3a, 0xea);
            setRect((void*)ScreenRects[4][0xad], 0xc, 0xed, 0x3a, 0x11b);
            setRect((void*)ScreenRects[4][0xae], 0x3d, 0x5a, 0x6b, 0x88);
            setRect((void*)ScreenRects[4][0xaf], 0x3d, 0x8b, 0x6b, 0xb9);
            setRect((void*)ScreenRects[4][0xb0], 0x3d, 0xbc, 0x6b, 0xea);
            setRect((void*)ScreenRects[4][0xb1], 0x3d, 0xed, 0x6b, 0x11b);
            setRect((void*)ScreenRects[4][0xb4], 7, 0x142, 0x67, 0x154);
            setRect((void*)ScreenRects[4][0xb5], 7, 0x165, 0x67, 0x177);
            setRect((void*)ScreenRects[4][0xb6], 7, 0x189, 0x67, 0x19b);
            setRect((void*)ScreenRects[4][0xb7], 7, 0x1ad, 0x67, 0x1bf);
            setRect((void*)ScreenRects[4][0xb8], 0, 0, 0x77, 0x1e0);
            setRect((void*)ScreenRects[4][0x17a], 0x111, 0, 0x20d, 0x40);
            setRect((void*)ScreenRects[4][0x17b], 0xe0, 0x41, 0x20d, 0x80);
            setRect((void*)ScreenRects[4][0x17c], 0xe0, 0x82, 0x20d, 0xc1);
            setRect((void*)ScreenRects[4][0x17d], 0x142, 0xc3, 0x20d, 0x102);
            setRect((void*)ScreenRects[4][0x175], 0, 0, 0x77, 0x1e0);
            setRect((void*)ScreenRects[4][0x176], 0, 0, 0xf0, 0x1e0);
            if (InspectActive == 0) {
                AddButton(0x23, (int*)(RCI(0x23)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x24, (int*)(RCI(0x24)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x25, (int*)(RCI(0x25)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x26, (int*)(RCI(0x26)), -1, -1, 0, 0); // 0x0046a401
            }
            if (BankOpen != 0) {
                screenModeIndex = 0;
                loopIndexB_02 = 0;
                do {
                    AddButton(screenModeIndex + 0xaa, (int*)(RCI(0xaa + loopIndexB_02)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 8) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexB_02 = loopIndexB_02 + 1;
                } while ((short)screenModeIndex < 8);
                screenModeIndex = 0;
                loopIndexB_03 = 0;
                do {
                    AddButton(screenModeIndex + 0xb4, (int*)(RCI(0xb4 + loopIndexB_03)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 4) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexB_03 = loopIndexB_03 + 1;
                } while ((short)screenModeIndex < 4);
                AddButton(0xb8, (int*)(RCI(0xb8)), -1, -1, 0, 0); // 0x0046a401
            }
            if (InspectActive != 0) {
                setRect(RCI(0x165), xI, winY + 0xaa, rightI, winY + 0xb9);
                setRect(RCI(0x166), xI, winY + 0xbe, rightI, winY + 0x186);
            } else {
                screenModeIndex = 0;
                loopIndexB_04 = 0;
                do {
                    AddButton(screenModeIndex + 0x16, (int*)(RCI(0x16 + loopIndexB_04)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 8) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexB_04 = loopIndexB_04 + 1;
                } while ((short)screenModeIndex < 8);
            }
            if (((MerchantOpen == 0) && (LootOpen == 0)) && (BankOpen == 0)) {
                AddButton(0x1e, (int*)(RCI(0x1e)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x1f, (int*)(RCI(0x1f)), -1, -1, 0, 0); // 0x0046a401
            }
            if (InspectActive == 0) {
                add_overlay_element(0x20, (int*)(RCI(0x20)), -1, -1, 0, 0, 1); // 0x0046a359
                AddButton(0x21, (int*)(RCI(0x21)), -1, -1, 0, 0); // 0x0046a401
            }
            AddButton(0x22, (int*)(RCI(0x22)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x199, (int*)(RCI(0x199)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x1c0, (int*)(RCI(0x1c0)), -1, -1, 0, 0); // 0x0046a401
            if (MerchantOpen != 0) {
                Unknown0A8 = 0;
                Unknown0AC = 0;
                *g_0x0079596c = g_pMain9->OverlayHandle;
                setRect((void*)(g_0x0079596c + 1), 0xf0, 0, 0x167, 0x1e0);
                setRect((void*)ScreenRects[4][0x110], 0xf, 0x156, 0x35, 0x176);
                AddButton(0x110, (int*)(RCI(0x110)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x111], 0x40, 0x156, 0x66, 0x176);
                AddButton(0x111, (int*)(RCI(0x111)), -1, -1, 0, 0); // 0x0046a401
                rectBase_05 = &ScreenRects[4][0x106];
                loopIndexB_05 = 0;
                xPosition_08 = 0x105;
                int yPos04; yPos04 = 0x2d;
                do {
                    setRect((void*)rectBase_05[-2], 0xb, yPos04, 0x39, yPos04 + 0x2e);
                    AddButton(xPosition_08 + -1, (int*)(RCI(0x104 + loopIndexB_05 * 2)), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)rectBase_05[-1], 0x3c, yPos04, 0x6a, yPos04 + 0x2e);
                    AddButton(xPosition_08, (int*)(RCI(0x105 + loopIndexB_05 * 2)), -1, -1, 0, 0); // 0x0046a401
                    xPosition_08 = xPosition_08 + 2;
                    loopIndexB_05 = loopIndexB_05 + 1;
                    yPos04 = yPos04 + 0x31;
                    rectBase_05 = rectBase_05 + 2;
                } while ((short)xPosition_08 < 0x111);
                setRect(RCI(0x103), 0x25, 0x18f, 0x53, 0x1bd);
                setRect(RCI(0x112), 0x16, 0x1c2, 0x63, 0x1d3);
                AddButton(0x112, (int*)(RCI(0x112)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x125], 0x1c, 0x2d, 0x5a, 0x43);
                setRect((void*)ScreenRects[4][0x126], 0x1c, 0x13b, 0x5a, 0x151);
            } else if (LootOpen != 0) {
                *g_0x0079596c = g_pMain5->OverlayHandle;
                setRect((void*)(g_0x0079596c + 1), 0x19f, 0, 0x216, 0x1e0);
                setRect((void*)ScreenRects[4][0x123], 0x10, 0x1b2, 0x36, 0x1d2);
                AddButton(0x123, (int*)(RCI(0x123)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x124], 0x41, 0x1b2, 0x67, 0x1d2);
                AddButton(0x124, (int*)(RCI(0x124)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x125], 0x1c, 0x1b, 0x5a, 0x31);
                setRect((void*)ScreenRects[4][0x126], 0x1c, 0x19b, 0x5a, 0x1b1);
                rectBase_06 = &ScreenRects[4][0x115];
                int yPos05; yPos05 = 0x25;
                xPosition_09 = 8;
                do {
                    setRect((void*)rectBase_06[-2], 0xb, yPos05, 0x39, yPos05 + 0x2e);
                    setRect((void*)rectBase_06[-1], 0x3c, yPos05, 0x6a, yPos05 + 0x2e);
                    yPos05 = yPos05 + 0x31;
                    rectBase_06 = rectBase_06 + 2;
                    xPosition_09 = xPosition_09 + -1;
                } while (xPosition_09 != 0);
                screenModeIndex = 0;
                loopIndexC_01 = 0;
                do {
                    AddButton(screenModeIndex + 0x113, (int*)(RCI(0x113 + loopIndexC_01)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 0x10) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexC_01 = loopIndexC_01 + 1;
                } while ((short)screenModeIndex < 0x10);
            } else if ((BankOpen == 0) && (SkillsSubScreen != 0)) {
                pw = &InventoryWin;
                pw->Changed = 0;
                xJ = pw->X + 0xf0;
                pw->Changed = 0;
                yJ = pw->Y;
                yJ = yJ + 0x14;
                setRect((void*)ScreenRects[4][0x28], xJ + 0x5a, yJ + 0xf, xJ + 0x64, yJ + 0x21);
                AddButton(0x28, (int*)(RCI(0x28)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x29], xJ + 0x5a, yJ + 0x168, xJ + 0x64, yJ + 0x183);
                AddButton(0x29, (int*)(RCI(0x29)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x2a], xJ + 0x5a, yJ + 0x21, xJ + 0x64, yJ + 0x2c);
                AddButton(0x2a, (int*)(RCI(0x2a)), -1, -1, 0, 0); // 0x0046a401
            }
            if (TradeOpen != 0) {
                if ((g_pTradeTarget == 0) || ((char)g_pTradeTarget->Type != 1)) {
                    setRect((void*)ScreenRects[4][0x12c], 0xc, 0x23, 0x3a, 0x51);
                    setRect((void*)ScreenRects[4][0x12d], 0x3d, 0x23, 0x6b, 0x51);
                    setRect((void*)ScreenRects[4][0x12e], 0xc, 0x54, 0x3a, 0x82);
                    setRect((void*)ScreenRects[4][0x12f], 0x3d, 0x54, 0x6b, 0x82);
                    setRect((void*)ScreenRects[4][0x130], 0xc, 0x85, 0x3a, 0xb3);
                    setRect((void*)ScreenRects[4][0x131], 0x3d, 0x85, 0x6b, 0xb3);
                    setRect((void*)ScreenRects[4][0x132], 0xc, 0xb6, 0x3a, 0xe4);
                    setRect((void*)ScreenRects[4][0x133], 0x3d, 0xb6, 0x6b, 0xe4);
                    setRect((void*)ScreenRects[4][0x17e], 10, 0xeb, 0x6e, 0x13e);
                    setRect((void*)ScreenRects[4][0x143], 0x2d, 0x164, 0x54, 0x18b);
                    setRect((void*)ScreenRects[4][0x144], 0x24, 0x1ae, 0x5f, 0x1c9);
                    setRect((void*)ScreenRects[4][0x136], 0x76, 0x23, 0xa4, 0x51);
                    setRect((void*)ScreenRects[4][0x137], 0xa7, 0x23, 0xd5, 0x51);
                    setRect((void*)ScreenRects[4][0x138], 0x76, 0x54, 0xa4, 0x82);
                    setRect((void*)ScreenRects[4][0x139], 0xa7, 0x54, 0xd5, 0x82);
                    setRect((void*)ScreenRects[4][0x13a], 0x76, 0x85, 0xa4, 0xb3);
                    setRect((void*)ScreenRects[4][0x13b], 0xa7, 0x85, 0xd5, 0xb3);
                    setRect((void*)ScreenRects[4][0x13c], 0x76, 0xb6, 0xa4, 0xe4);
                    setRect((void*)ScreenRects[4][0x13d], 0xa7, 0xb6, 0xd5, 0xe4);
                    setRect((void*)ScreenRects[4][0x13e], 0xc0, 0xf4, 0xcf, 0x103);
                    setRect((void*)ScreenRects[4][0x13f], 0xc0, 0x105, 0xcf, 0x114);
                    setRect((void*)ScreenRects[4][0x140], 0xc0, 0x115, 0xcf, 0x125);
                    setRect((void*)ScreenRects[4][0x141], 0xc0, 0x126, 0xcf, 0x135);
                    setRect((void*)ScreenRects[4][0x142], 0x73, 0xeb, 0xd7, 0x13e);
                    screenModeIndex = 300;
                    loopIndexC_02 = 300;
                    do {
                        AddButton(screenModeIndex, (int*)(RCI(loopIndexC_02)), -1, -1, 0, 0); // 0x0046a401
                        if ((short)screenModeIndex <= 0x144) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                        loopIndexC_02 = loopIndexC_02 + 1;
                    } while ((short)screenModeIndex <= 0x144);
                    AddButton(0x17e, (int*)(RCI(0x17e)), -1, -1, 0, 0); // 0x0046a401
                } else {
                    setRect((void*)ScreenRects[4][0x143], 0x26, 0x175, 0x4d, 0x19c);
                    AddButton(0x143, (int*)((void*)ScreenRects[4][0x143]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x144], 0x1c, 0x1b2, 0x58, 0x1cd);
                    AddButton(0x144, (int*)((void*)ScreenRects[4][0x144]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x136], 0x24, 0x27, 0x52, 0x55);
                    AddButton(0x136, (int*)((void*)ScreenRects[4][0x136]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x137], 0x24, 0x5d, 0x52, 0x8b);
                    AddButton(0x137, (int*)((void*)ScreenRects[4][0x137]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x138], 0x24, 0x93, 0x52, 0xc1);
                    AddButton(0x138, (int*)((void*)ScreenRects[4][0x138]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x139], 0x24, 0xc9, 0x52, 0xf7);
                    AddButton(0x139, (int*)((void*)ScreenRects[4][0x139]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x13e], 9, 0x106, 0x6d, 0x11f);
                    AddButton(0x13e, (int*)((void*)ScreenRects[4][0x13e]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x13f], 9, 0x120, 0x6d, 0x130);
                    AddButton(0x13f, (int*)((void*)ScreenRects[4][0x13f]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x140], 9, 0x131, 0x6d, 0x140);
                    AddButton(0x140, (int*)((void*)ScreenRects[4][0x140]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x141], 9, 0x141, 0x6d, 0x15a);
                    AddButton(0x141, (int*)((void*)ScreenRects[4][0x141]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x142], 9, 0x106, 0x6d, 0x15a);
                    AddButton(0x142, (int*)((void*)ScreenRects[4][0x142]), -1, -1, 0, 0); // 0x0046a401
                }
            }
        } else {
            setRect((void*)ScreenRects[4][0x1], 0x11e, 0xc, 0x146, 0x34);
            setRect((void*)ScreenRects[4][0x2], 0x1b1, 0xc, 0x1d9, 0x34);
            setRect((void*)ScreenRects[4][0x3], 0x180, 0xc, 0x1a8, 0x34);
            setRect((void*)ScreenRects[4][0x4], 0x1e2, 0xc, 0x20a, 0x34);
            setRect((void*)ScreenRects[4][0x5], 0x14f, 0xc, 0x177, 0x34);
            setRect((void*)ScreenRects[4][0xf], 0xed, 0x4d, 0x115, 0x75);
            setRect((void*)ScreenRects[4][0x9], 0x11e, 0x4d, 0x146, 0x75);
            setRect((void*)ScreenRects[4][0x7], 0x14f, 0x4d, 0x177, 0x75);
            setRect((void*)ScreenRects[4][0xc], 0x180, 0x4d, 0x1a8, 0x75);
            setRect((void*)ScreenRects[4][0xa], 0x1b1, 0x4d, 0x1d9, 0x75);
            setRect((void*)ScreenRects[4][0x10], 0x1e2, 0x4d, 0x20a, 0x75);
            setRect((void*)ScreenRects[4][0x6], 0xed, 0x8e, 0x115, 0xb6);
            setRect((void*)ScreenRects[4][0x11], 0x11e, 0x8e, 0x146, 0xb6);
            setRect((void*)ScreenRects[4][0x8], 0x14f, 0x8e, 0x177, 0xb6);
            setRect((void*)ScreenRects[4][0x14], 0x180, 0x8e, 0x1a8, 0xb6);
            setRect((void*)ScreenRects[4][0x12], 0x1b1, 0x8e, 0x1d9, 0xb6);
            setRect((void*)ScreenRects[4][0x13], 0x1e2, 0x8e, 0x20a, 0xb6);
            setRect((void*)ScreenRects[4][0xd], 0x14f, 0xcf, 0x177, 0xf7);
            setRect((void*)ScreenRects[4][0xe], 0x180, 0xcf, 0x1a8, 0xf7);
            setRect((void*)ScreenRects[4][0xb], 0x1b1, 0xcf, 0x1d9, 0xf7);
            setRect((void*)ScreenRects[4][0x15], 0x1e2, 0xcf, 0x20a, 0xf7);
            rectBase_07 = &ScreenRects[4][0x1b];
            int yPos06; yPos06 = 0x101;
            xPosition_10 = 4;
            do {
                setRect((void*)rectBase_07[-5], 0x218, yPos06, 0x240, yPos06 + 0x28);
                setRect((void*)rectBase_07[-1], 0x249, yPos06, 0x271, yPos06 + 0x28);
                yPos06 = yPos06 + 0x31;
                rectBase_07 = rectBase_07 + 1;
                xPosition_10 = xPosition_10 + -1;
            } while (xPosition_10 != 0);
            setRect((void*)ScreenRects[4][0x1e], 10, 0xc, 0x37, 0x1d);
            setRect((void*)ScreenRects[4][0x1f], 0x3e, 0xc, 0x6b, 0x1d);
            setRect((void*)ScreenRects[4][0x20], 0x211, 0x1c, 0x277, 0xe3);
            setRect((void*)ScreenRects[4][0x21], 0x21e, 0xe8, 0x26b, 0xf9);
            setRect((void*)ScreenRects[4][0x22], 0x22d, 0x1c3, 0x25b, 0x1d4);
            setRect((void*)ScreenRects[4][0x27], 0x212, 8, 0x276, 0x19);
            setRect((void*)ScreenRects[4][0xee], 0x70, 0x147, 0x208, 0x1e0);
            setRect((void*)ScreenRects[4][0x28], 0x61, 0x23, 0x6c, 0x35);
            setRect((void*)ScreenRects[4][0x29], 0x61, 0x1c1, 0x6c, 0x1d3);
            setRect((void*)ScreenRects[4][0x2a], 0x61, 0x35, 0x6b, 0x40);
            setRect((void*)ScreenRects[4][0x123], 0x10, 0x1b2, 0x36, 0x1d2);
            setRect((void*)ScreenRects[4][0x124], 0x41, 0x1b2, 0x67, 0x1d2);
            rectBase_08 = 0;
            int yPos07; yPos07 = 0x25;
            xPosition_11 = 8;
            do {
                setRect((void*)ScreenRects[4][0x113 + rectBase_08 * 2], 0xb, yPos07, 0x39, yPos07 + 0x2e);
                setRect((void*)ScreenRects[4][0x114 + rectBase_08 * 2], 0x3c, yPos07, 0x6a, yPos07 + 0x2e);
                yPos07 = yPos07 + 0x31;
                rectBase_08 = rectBase_08 + 1;
                xPosition_11 = xPosition_11 + -1;
            } while (xPosition_11 != 0);
            setRect((void*)ScreenRects[4][0x125], 0x1c, 0x1b, 0x5a, 0x31);
            setRect((void*)ScreenRects[4][0x126], 0x1c, 0x19b, 0x5a, 0x1b1);
            setRect((void*)ScreenRects[4][0x12c], 0xc, 0x23, 0x3a, 0x51);
            setRect((void*)ScreenRects[4][0x12d], 0x3d, 0x23, 0x6b, 0x51);
            setRect((void*)ScreenRects[4][0x12e], 0xc, 0x54, 0x3a, 0x82);
            setRect((void*)ScreenRects[4][0x12f], 0x3d, 0x54, 0x6b, 0x82);
            setRect((void*)ScreenRects[4][0x130], 0xc, 0x85, 0x3a, 0xb3);
            setRect((void*)ScreenRects[4][0x131], 0x3d, 0x85, 0x6b, 0xb3);
            setRect((void*)ScreenRects[4][0x132], 0xc, 0xb6, 0x3a, 0xe4);
            setRect((void*)ScreenRects[4][0x133], 0x3d, 0xb6, 0x6b, 0xe4);
            setRect((void*)ScreenRects[4][0x17e], 10, 0xeb, 0x6e, 0x13e);
            setRect((void*)ScreenRects[4][0x143], 0x2d, 0x164, 0x54, 0x18b);
            setRect((void*)ScreenRects[4][0x144], 0x24, 0x1ae, 0x5f, 0x1c9);
            setRect((void*)ScreenRects[4][0x136], 0x76, 0x23, 0xa4, 0x51);
            setRect((void*)ScreenRects[4][0x137], 0xa7, 0x23, 0xd5, 0x51);
            setRect((void*)ScreenRects[4][0x138], 0x76, 0x54, 0xa4, 0x82);
            setRect((void*)ScreenRects[4][0x139], 0xa7, 0x54, 0xd5, 0x82);
            setRect((void*)ScreenRects[4][0x13a], 0x76, 0x85, 0xa4, 0xb3);
            setRect((void*)ScreenRects[4][0x13b], 0xa7, 0x85, 0xd5, 0xb3);
            setRect((void*)ScreenRects[4][0x13c], 0x76, 0xb6, 0xa4, 0xe4);
            setRect((void*)ScreenRects[4][0x13d], 0xa7, 0xb6, 0xd5, 0xe4);
            setRect((void*)ScreenRects[4][0x13e], 0xc0, 0xf4, 0xcf, 0x103);
            setRect((void*)ScreenRects[4][0x13f], 0xc0, 0x105, 0xcf, 0x114);
            setRect((void*)ScreenRects[4][0x140], 0xc0, 0x115, 0xcf, 0x125);
            setRect((void*)ScreenRects[4][0x141], 0xc0, 0x126, 0xcf, 0x135);
            setRect((void*)ScreenRects[4][0x142], 0x73, 0xeb, 0xd7, 0x13e);
            setRect((void*)ScreenRects[4][0xaa], 0xc, 0x5a, 0x3a, 0x88);
            setRect((void*)ScreenRects[4][0xab], 0xc, 0x8b, 0x3a, 0xb9);
            setRect((void*)ScreenRects[4][0xac], 0xc, 0xbc, 0x3a, 0xea);
            setRect((void*)ScreenRects[4][0xad], 0xc, 0xed, 0x3a, 0x11b);
            setRect((void*)ScreenRects[4][0xae], 0x3d, 0x5a, 0x6b, 0x88);
            setRect((void*)ScreenRects[4][0xaf], 0x3d, 0x8b, 0x6b, 0xb9);
            setRect((void*)ScreenRects[4][0xb0], 0x3d, 0xbc, 0x6b, 0xea);
            setRect((void*)ScreenRects[4][0xb1], 0x3d, 0xed, 0x6b, 0x11b);
            setRect((void*)ScreenRects[4][0xb4], 7, 0x142, 0x67, 0x154);
            setRect((void*)ScreenRects[4][0xb5], 7, 0x165, 0x67, 0x177);
            setRect((void*)ScreenRects[4][0xb6], 7, 0x189, 0x67, 0x19b);
            setRect((void*)ScreenRects[4][0xb7], 7, 0x1ad, 0x67, 0x1bf);
            setRect((void*)ScreenRects[4][0xb8], 0, 0, 0x77, 0x1e0);
            setRect((void*)ScreenRects[4][0x66], 0xe0, 0x104, 0x20d, 0x13f);
            setRect((void*)ScreenRects[4][0x23], 0xed, 0x10b, 0x12f, 0x139);
            setRect((void*)ScreenRects[4][0x24], 0x135, 0x10b, 0x177, 0x139);
            setRect((void*)ScreenRects[4][0x25], 0x17d, 0x10b, 0x1bf, 0x139);
            setRect((void*)ScreenRects[4][0x26], 0x1c5, 0x10b, 0x207, 0x139);
            setRect((void*)ScreenRects[4][0x18b], 0x10, 0x2e, 0x58, 0x67);
            setRect((void*)ScreenRects[4][0x18c], 0x10, 0x75, 0x58, 0xae);
            setRect((void*)ScreenRects[4][0x18d], 0x10, 0xbe, 0x58, 0xf7);
            setRect((void*)ScreenRects[4][0x18e], 0x10, 0x107, 0x58, 0x140);
            setRect((void*)ScreenRects[4][0x18f], 0x10, 0x14e, 0x58, 0x187);
            setRect((void*)ScreenRects[4][0x190], 0x10, 0x192, 0x58, 0x1cb);
            setRect((void*)ScreenRects[4][0x178], 8, 0x21, 0x70, 0x1d5);
            setRect((void*)ScreenRects[4][0x179], 0, 0, 0x77, 0x1e0);
            setRect((void*)ScreenRects[4][0x17a], 0x111, 0, 0x20d, 0x40);
            setRect((void*)ScreenRects[4][0x17b], 0xe0, 0x41, 0x20d, 0x80);
            setRect((void*)ScreenRects[4][0x17c], 0xe0, 0x82, 0x20d, 0xc1);
            setRect((void*)ScreenRects[4][0x17d], 0x142, 0xc3, 0x20d, 0x102);
            setRect((void*)ScreenRects[4][0x177], 0x207, 0, 0x280, 0x1e0);
            setRect((void*)ScreenRects[4][0x175], 0, 0, 0x77, 0x1e0);
            setRect((void*)ScreenRects[4][0x176], 0, 0, 0xf0, 0x1e0);
            if (DetailedInventoryOpen != 0) {
                AddButton(0x1, (int*)(RCI(0x1)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x2, (int*)(RCI(0x2)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x3, (int*)(RCI(0x3)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x4, (int*)(RCI(0x4)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x5, (int*)(RCI(0x5)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xf, (int*)(RCI(0xf)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x9, (int*)(RCI(0x9)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x7, (int*)(RCI(0x7)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xc, (int*)(RCI(0xc)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xa, (int*)(RCI(0xa)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x10, (int*)(RCI(0x10)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x6, (int*)(RCI(0x6)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x11, (int*)(RCI(0x11)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x8, (int*)(RCI(0x8)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x14, (int*)(RCI(0x14)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x12, (int*)(RCI(0x12)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x13, (int*)(RCI(0x13)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xd, (int*)(RCI(0xd)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xe, (int*)(RCI(0xe)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xb, (int*)(RCI(0xb)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x15, (int*)(RCI(0x15)), -1, -1, 0, 0); // 0x0046a401
                if (InspectActive == 0) {
                    AddButton(0x23, (int*)(RCI(0x23)), -1, -1, 0, 0); // 0x0046a401
                    AddButton(0x24, (int*)(RCI(0x24)), -1, -1, 0, 0); // 0x0046a401
                    AddButton(0x25, (int*)(RCI(0x25)), -1, -1, 0, 0); // 0x0046a401
                    AddButton(0x26, (int*)(RCI(0x26)), -1, -1, 0, 0); // 0x0046a401
                    AddButton(0x66, (int*)(RCI(0x66)), -1, -1, 0, 0); // 0x0046a401
                }
            }
            if (BankOpen != 0) {
                screenModeIndex = 0;
                loopIndexC_03 = 0;
                do {
                    AddButton(screenModeIndex + 0xaa, (int*)(RCI(0xaa + loopIndexC_03)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 8) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexC_03 = loopIndexC_03 + 1;
                } while ((short)screenModeIndex < 8);
                screenModeIndex = 0;
                loopIndexC_04 = 0;
                do {
                    AddButton(screenModeIndex + 0xb4, (int*)(RCI(0xb4 + loopIndexC_04)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 4) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexC_04 = loopIndexC_04 + 1;
                } while ((short)screenModeIndex < 4);
                AddButton(0xb8, (int*)(RCI(0xb8)), -1, -1, 0, 0); // 0x0046a401
            }
            if (InspectActive != 0) {
                setRect(RCI(0x165), 0x211, 0xc, 0x276, 0x17);
                setRect(RCI(0x166), 0x211, 0xe7, 0x276, 0x1bd);
            } else {
                loopIndexC_05 = 0;
                int yPos08; yPos08 = 0x101;
                xPosition_12 = 4;
                do {
                    setRect(RCI(0x16 + loopIndexC_05), 0x218, yPos08, 0x240, yPos08 + 0x28);
                    setRect(RCI(0x1a + loopIndexC_05), 0x249, yPos08, 0x271, yPos08 + 0x28);
                    loopIndexC_05 = loopIndexC_05 + 1;
                    yPos08 = yPos08 + 0x31;
                    xPosition_12 = xPosition_12 + -1;
                } while (xPosition_12 != 0);
                screenModeIndex = 0;
                loopIndexC_06 = 0;
                do {
                    AddButton(screenModeIndex + 0x16, (int*)(RCI(0x16 + loopIndexC_06)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 8) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexC_06 = loopIndexC_06 + 1;
                } while ((short)screenModeIndex < 8);
            }
            if (((MerchantOpen == 0) && (LootOpen == 0)) && (BankOpen == 0)) {
                AddButton(0x1e, (int*)(RCI(0x1e)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0x1f, (int*)(RCI(0x1f)), -1, -1, 0, 0); // 0x0046a401
            }
            if (InspectActive == 0) {
                add_overlay_element(0x20, (int*)(RCI(0x20)), -1, -1, 0, 0, 1); // 0x0046a359
                AddButton(0x21, (int*)(RCI(0x21)), -1, -1, 0, 0); // 0x0046a401
            }
            AddButton(0x22, (int*)(RCI(0x22)), -1, -1, 0, 0); // 0x0046a401
            if (InspectActive == 0) {
                AddButton(0x27, (int*)(RCI(0x27)), -1, -1, 0, 0); // 0x0046a401
            }
            if (MerchantOpen != 0) {
                Unknown0A8 = 0;
                Unknown0AC = 0;
                *g_0x0079596c = g_pMain9->OverlayHandle;
                setRect((void*)(g_0x0079596c + 1), 0xf0, 0, 0x167, 0x1e0);
                setRect((void*)ScreenRects[4][0x110], 0xf, 0x156, 0x35, 0x176);
                AddButton(0x110, (int*)(RCI(0x110)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x111], 0x40, 0x156, 0x66, 0x176);
                AddButton(0x111, (int*)(RCI(0x111)), -1, -1, 0, 0); // 0x0046a401
                rectBase_09 = &ScreenRects[4][0x106];
                loopIndexC_07 = 0;
                xPosition_13 = 0x105;
                int yPos09; yPos09 = 0x2d;
                do {
                    setRect((void*)rectBase_09[-2], 0xb, yPos09, 0x39, yPos09 + 0x2e);
                    AddButton(xPosition_13 + -1, (int*)(RCI(0x104 + loopIndexC_07 * 2)), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)rectBase_09[-1], 0x3c, yPos09, 0x6a, yPos09 + 0x2e);
                    AddButton(xPosition_13, (int*)(RCI(0x105 + loopIndexC_07 * 2)), -1, -1, 0, 0); // 0x0046a401
                    xPosition_13 = xPosition_13 + 2;
                    loopIndexC_07 = loopIndexC_07 + 1;
                    yPos09 = yPos09 + 0x31;
                    rectBase_09 = rectBase_09 + 2;
                } while ((short)xPosition_13 < 0x111);
                setRect(RCI(0x103), 0x25, 0x18f, 0x53, 0x1bd);
                setRect(RCI(0x112), 0x16, 0x1c2, 0x63, 0x1d3);
                AddButton(0x112, (int*)(RCI(0x112)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x125], 0x1c, 0x2d, 0x5a, 0x43);
                setRect((void*)ScreenRects[4][0x126], 0x1c, 0x13b, 0x5a, 0x151);
            } else if (LootOpen != 0) {
                *g_0x0079596c = g_pMain5->OverlayHandle;
                setRect((void*)(g_0x0079596c + 1), 0x19f, 0, 0x216, 0x1e0);
                setRect((void*)ScreenRects[4][0x123], 0x10, 0x1b2, 0x36, 0x1d2);
                AddButton(0x123, (int*)(RCI(0x123)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x124], 0x41, 0x1b2, 0x67, 0x1d2);
                AddButton(0x124, (int*)(RCI(0x124)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x125], 0x1c, 0x1b, 0x5a, 0x31);
                setRect((void*)ScreenRects[4][0x126], 0x1c, 0x19b, 0x5a, 0x1b1);
                rectBase_10 = 0;
                int yPos10; yPos10 = 0x25;
                xPosition_14 = 8;
                do {
                    setRect((void*)ScreenRects[4][0x113 + rectBase_10 * 2], 0xb, yPos10, 0x39, yPos10 + 0x2e);
                    setRect((void*)ScreenRects[4][0x114 + rectBase_10 * 2], 0x3c, yPos10, 0x6a, yPos10 + 0x2e);
                    yPos10 = yPos10 + 0x31;
                    rectBase_10 = rectBase_10 + 1;
                    xPosition_14 = xPosition_14 + -1;
                } while (xPosition_14 != 0);
                screenModeIndex = 0;
                loopIndexC_08 = 0;
                do {
                    AddButton(screenModeIndex + 0x113, (int*)(RCI(0x113 + loopIndexC_08)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 0x10) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexC_08 = loopIndexC_08 + 1;
                } while ((short)screenModeIndex < 0x10);
            } else if ((BankOpen == 0) && (SkillsSubScreen != 0)) {
                setRect((void*)ScreenRects[4][0x28], 0x61, 0x23, 0x6c, 0x35);
                AddButton(0x28, (int*)(RCI(0x28)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x29], 0x61, 0x1c1, 0x6c, 0x1d3);
                AddButton(0x29, (int*)(RCI(0x29)), -1, -1, 0, 0); // 0x0046a401
                setRect((void*)ScreenRects[4][0x2a], 0x61, 0x35, 0x6b, 0x40);
                AddButton(0x2a, (int*)(RCI(0x2a)), -1, -1, 0, 0); // 0x0046a401
            }
            if (TradeOpen != 0) {
                if ((g_pTradeTarget == 0) || ((char)g_pTradeTarget->Type != 1)) {
                    setRect((void*)ScreenRects[4][0x12c], 0xc, 0x23, 0x3a, 0x51);
                    setRect((void*)ScreenRects[4][0x12d], 0x3d, 0x23, 0x6b, 0x51);
                    setRect((void*)ScreenRects[4][0x12e], 0xc, 0x54, 0x3a, 0x82);
                    setRect((void*)ScreenRects[4][0x12f], 0x3d, 0x54, 0x6b, 0x82);
                    setRect((void*)ScreenRects[4][0x130], 0xc, 0x85, 0x3a, 0xb3);
                    setRect((void*)ScreenRects[4][0x131], 0x3d, 0x85, 0x6b, 0xb3);
                    setRect((void*)ScreenRects[4][0x132], 0xc, 0xb6, 0x3a, 0xe4);
                    setRect((void*)ScreenRects[4][0x133], 0x3d, 0xb6, 0x6b, 0xe4);
                    setRect((void*)ScreenRects[4][0x17e], 10, 0xeb, 0x6e, 0x13e);
                    setRect((void*)ScreenRects[4][0x143], 0x2d, 0x164, 0x54, 0x18b);
                    setRect((void*)ScreenRects[4][0x144], 0x24, 0x1ae, 0x5f, 0x1c9);
                    setRect((void*)ScreenRects[4][0x136], 0x76, 0x23, 0xa4, 0x51);
                    setRect((void*)ScreenRects[4][0x137], 0xa7, 0x23, 0xd5, 0x51);
                    setRect((void*)ScreenRects[4][0x138], 0x76, 0x54, 0xa4, 0x82);
                    setRect((void*)ScreenRects[4][0x139], 0xa7, 0x54, 0xd5, 0x82);
                    setRect((void*)ScreenRects[4][0x13a], 0x76, 0x85, 0xa4, 0xb3);
                    setRect((void*)ScreenRects[4][0x13b], 0xa7, 0x85, 0xd5, 0xb3);
                    setRect((void*)ScreenRects[4][0x13c], 0x76, 0xb6, 0xa4, 0xe4);
                    setRect((void*)ScreenRects[4][0x13d], 0xa7, 0xb6, 0xd5, 0xe4);
                    setRect((void*)ScreenRects[4][0x13e], 0xc0, 0xf4, 0xcf, 0x103);
                    setRect((void*)ScreenRects[4][0x13f], 0xc0, 0x105, 0xcf, 0x114);
                    setRect((void*)ScreenRects[4][0x140], 0xc0, 0x115, 0xcf, 0x125);
                    setRect((void*)ScreenRects[4][0x141], 0xc0, 0x126, 0xcf, 0x135);
                    setRect((void*)ScreenRects[4][0x142], 0x73, 0xeb, 0xd7, 0x13e);
                    screenModeIndex = 300;
                    loopIndexC_09 = 300;
                    do {
                        AddButton(screenModeIndex, (int*)(RCI(loopIndexC_09)), -1, -1, 0, 0); // 0x0046a401
                        if ((short)screenModeIndex <= 0x144) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                        loopIndexC_09 = loopIndexC_09 + 1;
                    } while ((short)screenModeIndex <= 0x144);
                    AddButton(0x17e, (int*)(RCI(0x17e)), -1, -1, 0, 0); // 0x0046a401
                } else {
                    setRect((void*)ScreenRects[4][0x143], 0x26, 0x175, 0x4d, 0x19c);
                    AddButton(0x143, (int*)((void*)ScreenRects[4][0x143]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x144], 0x1c, 0x1b2, 0x58, 0x1cd);
                    AddButton(0x144, (int*)((void*)ScreenRects[4][0x144]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x136], 0x24, 0x27, 0x52, 0x55);
                    AddButton(0x136, (int*)((void*)ScreenRects[4][0x136]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x137], 0x24, 0x5d, 0x52, 0x8b);
                    AddButton(0x137, (int*)((void*)ScreenRects[4][0x137]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x138], 0x24, 0x93, 0x52, 0xc1);
                    AddButton(0x138, (int*)((void*)ScreenRects[4][0x138]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x139], 0x24, 0xc9, 0x52, 0xf7);
                    AddButton(0x139, (int*)((void*)ScreenRects[4][0x139]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x13e], 9, 0x106, 0x6d, 0x11f);
                    AddButton(0x13e, (int*)((void*)ScreenRects[4][0x13e]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x13f], 9, 0x120, 0x6d, 0x130);
                    AddButton(0x13f, (int*)((void*)ScreenRects[4][0x13f]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x140], 9, 0x131, 0x6d, 0x140);
                    AddButton(0x140, (int*)((void*)ScreenRects[4][0x140]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x141], 9, 0x141, 0x6d, 0x15a);
                    AddButton(0x141, (int*)((void*)ScreenRects[4][0x141]), -1, -1, 0, 0); // 0x0046a401
                    setRect((void*)ScreenRects[4][0x142], 9, 0x106, 0x6d, 0x15a);
                    AddButton(0x142, (int*)((void*)ScreenRects[4][0x142]), -1, -1, 0, 0); // 0x0046a401
                }
            }
        }
        for (temp = 0; temp < 100; temp = temp + 1) SkillList[temp] = -1;
        skill = 0;
        skill2 = 0;
        do {
            hasIt = (g_pCharInfo->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)((unsigned char)skill2);   // 0x004b9f08 (re-typed: the caller's unsigned char argument kept, as Fixed row 419)
            if (hasIt != 0) {
                temp = (int)skill;
                skill = skill + 1;
                SkillList[temp] = skill2;
            }
            skill2 = skill2 + 1;
        } while (skill2 < 100);
        skill2 = 0;
        temp = 0;
        do {
            if (g_pCharInfo->Languages[temp] > 0) {
                SkillList[skill++] = skill2 + 100;
            }
            skill2 = skill2 + 1;
            temp = temp + 1;
        } while (skill2 < 0x20);
        skillCount = (char)skill;
        SkillListCount = (int)skillCount;
        ScrollThumbRects[0] = 0;
        for (button = Buttons; button != 0; button = button->Next) {
            if (button->Id == 0x2a) {
                ScrollThumbRects[0] = button->Rect;
            }
        }
        break;
    case 5:
        if (MenuPage == 0) {
            AddButton(0xdc, (int*)((void*)ScreenRects[5][0xdc]), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xdd, (int*)(RCI(0xdd)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xde, (int*)(RCI(0xde)), -1, -1, 0, 0); // 0x0046a401
            code = (char)g_pCharInfo->Class;
            if (((code != CLASS_WARRIOR) && (code != CLASS_MONK)) && (code != CLASS_ROGUE)) {
                AddButton(0xdf, (int*)(RCI(0xdf)), -1, -1, 0, 0); // 0x0046a401
            }
            AddButton(0xe0, (int*)(RCI(0xe0)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xc8, (int*)(RCI(0xc8)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xc9, (int*)(RCI(0xc9)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xca, (int*)(RCI(0xca)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xcb, (int*)(RCI(0xcb)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xcc, (int*)(RCI(0xcc)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xcd, (int*)(RCI(0xcd)), -1, -1, 0, 0); // 0x0046a401
            if (g_ScreenMode == 2) {
                AddButton(0xce, (int*)(RCI(0xce)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xcf, (int*)(RCI(0xcf)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xd0, (int*)(RCI(0xd0)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xd1, (int*)(RCI(0xd1)), -1, -1, 0, 0); // 0x0046a401
            }
            AddButton(0xd2, (int*)(RCI(0xd2)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xd3, (int*)(RCI(0xd3)), -1, -1, 0, 0); // 0x0046a401
            screenModeIndex = 0;
            loopIndexD_01 = 0;
            do {
                AddButton(screenModeIndex + 0xd4, (int*)(RCI(0xd4 + loopIndexD_01)), -1, -1, 0, 0); // 0x0046a401
                if ((short)screenModeIndex < 8) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                loopIndexD_01 = loopIndexD_01 + 1;
            } while ((short)screenModeIndex < 8);
        }
        AddButton(0xfc, (int*)(RCI(0xfc)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xe1, (int*)(RCI(0xe1)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xe2, (int*)(RCI(0xe2)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x38, (int*)(RCI(0x38)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xfe, (int*)(RCI(0xfe)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xff, (int*)(RCI(0xff)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x100, (int*)(RCI(0x100)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x101, (int*)(RCI(0x101)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x102, (int*)(RCI(0x102)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x35, (int*)(RCI(0x35)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x36, (int*)(RCI(0x36)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x37, (int*)(RCI(0x37)), -1, -1, 0, 0); // 0x0046a401
        screenModeIndex = 0;
        loopIndexD_02 = 0;
        do {
            AddButton(screenModeIndex + 0x16, (int*)(RCI(0x16 + loopIndexD_02)), -1, -1, 0, 0); // 0x0046a401
            if ((short)screenModeIndex < 8) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
            loopIndexD_02 = loopIndexD_02 + 1;
        } while ((short)screenModeIndex < 8);
        AddButton(0x2b, (int*)(RCI(0x2b)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x2c, (int*)(RCI(0x2c)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x2d, (int*)(RCI(0x2d)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x2e, (int*)(RCI(0x2e)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x2f, (int*)(RCI(0x2f)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x30, (int*)(RCI(0x30)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x31, (int*)(RCI(0x31)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x32, (int*)(RCI(0x32)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x33, (int*)(RCI(0x33)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x34, (int*)(RCI(0x34)), -1, -1, 0, 0); // 0x0046a401
        int** slotRect; slotRect = SpellSlotRects;
        temp = 0;
        rectBase_11 = 10;
        do {
            *slotRect = 0;
            for (button = Buttons; button != 0; button = button->Next) {
                if (button->Id == temp + 0x2b) {
                    *slotRect = button->Rect;
                }
            }
            slotRect = slotRect + 1;
            temp = temp + 1;
        } while (--rectBase_11);
        SetSpellPageButtons((int)SpellbookPage); // 0x0048a21d
        break;
    case 6:
        setRect((void*)ScreenRects[4][0x66], 0xe0, 0x104, 0x20d, 0x13f);
        setRect((void*)ScreenRects[4][0x23], 0xed, 0x10b, 0x12f, 0x139);
        setRect((void*)ScreenRects[4][0x24], 0x135, 0x10b, 0x177, 0x139);
        setRect((void*)ScreenRects[4][0x25], 0x17d, 0x10b, 0x1bf, 0x139);
        setRect((void*)ScreenRects[4][0x26], 0x1c5, 0x10b, 0x207, 0x139);
        AddButton(0x3, (int*)(RCI(0x3)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x4, (int*)(RCI(0x4)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x5, (int*)(RCI(0x5)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x6, (int*)(RCI(0x6)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x7, (int*)(RCI(0x7)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x8, (int*)(RCI(0x8)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x9, (int*)(RCI(0x9)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xa, (int*)(RCI(0xa)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xb, (int*)(RCI(0xb)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xe, (int*)(RCI(0xe)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xf, (int*)(RCI(0xf)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x10, (int*)(RCI(0x10)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x11, (int*)(RCI(0x11)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x12, (int*)(RCI(0x12)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x13, (int*)(RCI(0x13)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x14, (int*)(RCI(0x14)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x15, (int*)(RCI(0x15)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x16, (int*)(RCI(0x16)), -1, -1, 0, 0); // 0x0046a401
        skill = 0;
        for (temp = 0; temp < 100; temp = temp + 1) GmKnownSkills[temp] = -1;
        skill2 = 0;
        do {
            hasIt = (g_pCharInfo->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)((unsigned char)skill2);   // 0x004b9f08 (re-typed: the caller's unsigned char argument kept, as Fixed row 419)
            if (hasIt != 0) {
                temp = (int)skill;
                skill = skill + 1;
                GmKnownSkills[temp] = skill2;
            }
            skill2 = skill2 + 1;
        } while (skill2 < 100);
        skill2 = 0;
        temp = 0;
        do {
            if (g_pCharInfo->Languages[temp] > 0) {
                GmKnownSkills[skill++] = skill2 + 100;
            }
            skill2 = skill2 + 1;
            temp = temp + 1;
        } while (skill2 < 0x20);
        skillCount = (char)skill;
        GmKnownCount = (int)skillCount;
        ScrollThumbRects[1] = 0;
        ScrollThumbRects[2] = 0;
        for (button = Buttons; button != 0; button = button->Next) {
            if (button->Id == 0x15) {
                ScrollThumbRects[1] = button->Rect;
            } else if (button->Id == 0x16) {
                ScrollThumbRects[2] = button->Rect;
            }
        }
        break;
    case 8:
        AddButton(0x0, (int*)((void*)ScreenRects[8][0x0]), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x1, (int*)(RCI(0x1)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x2, (int*)(RCI(0x2)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x3, (int*)(RCI(0x3)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 9:
        screenModeIndex = 0;
        loopIndexD_03 = 0;
        do {
            AddButton(screenModeIndex, (int*)(RCI(loopIndexD_03)), -1, -1, 0, 0); // 0x0046a401
            if ((short)screenModeIndex < 0x22) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
            loopIndexD_03 = loopIndexD_03 + 1;
        } while ((short)screenModeIndex < 0x22);
        ScrollThumbRects[0] = 0;
        for (button = Buttons; button != 0; button = button->Next) {
            if (button->Id == 6) {
                ScrollThumbRects[0] = button->Rect;
            }
        }
        break;
    case 10:
        AddButton(0x0, (int*)((void*)ScreenRects[10][0x0]), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x1, (int*)(RCI(0x1)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x2, (int*)(RCI(0x2)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 0xb:
        AddButton(0x0, (int*)((void*)ScreenRects[11][0x0]), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x1, (int*)(RCI(0x1)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x2, (int*)(RCI(0x2)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x3, (int*)(RCI(0x3)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x4, (int*)(RCI(0x4)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x5, (int*)(RCI(0x5)), -1, -1, 0, 0); // 0x0046a401
        for (temp = 0; temp < 100; temp = temp + 1) SkillList[temp] = 0;
        skill2 = 0;
        skill = 0;
        yPosition = 0;
        do {
            if (g_pCharInfo->Languages[yPosition] > 0) {
                SkillList[skill++] = skill2;
            }
            skill2 = skill2 + 1;
            yPosition = yPosition + 1;
        } while (skill2 < 0x20);
        LanguageCount = skill;
        break;
    case 0xc:
        AddButton(0x0, (int*)((void*)ScreenRects[12][0x0]), -1, -1, 0, 0); // 0x0046a401
        loadManual(); // 0x0049313f
        break;
    default:
        break;
    }

    if (3 < CurrentScreen) {
        if (g_ScreenMode != 2) {
            return;
        }
        if (CurrentScreen != 4) {
            return;
        }
    }
    if ((MenuPage == 0) && (TrackSelectionOpen == 0)) {
        if (g_ScreenMode != 2) {
            AddButton(0xdc, (int*)(RCI(0xdc)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xdd, (int*)(RCI(0xdd)), -1, -1, 0, 0); // 0x0046a401
        }
        if (((g_pCharInfo != 0) && (code = (char)g_pCharInfo->Class, code != CLASS_WARRIOR)) &&
            ((code != CLASS_MONK) && (code != CLASS_ROGUE))) {
            if (g_ScreenMode == 1) {
                AddButton(0xdf, (int*)(RCI(0xdf)), -1, -1, 0, 0); // 0x0046a401
            }
            SpellsWin.Changed = 0;
            if (SpellsWin.Visible != 0) {
                screenModeIndex = 0;
                loopIndexD_04 = 0;
                do {
                    AddButton(screenModeIndex + 0xd4, (int*)(RCI(0xd4 + loopIndexD_04)), -1, -1, 0, 0); // 0x0046a401
                    if ((short)screenModeIndex < 8) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                    loopIndexD_04 = loopIndexD_04 + 1;
                } while ((short)screenModeIndex < 8);
            }
        }
        if (g_ScreenMode == 1) {
            AddButton(0xde, (int*)(RCI(0xde)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xe0, (int*)(RCI(0xe0)), -1, -1, 0, 0); // 0x0046a401
        }
        HotButtonWin.Changed = 0;
        if (HotButtonWin.Visible != 0) {
            AddButton(0xc8, (int*)(RCI(0xc8)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xc9, (int*)(RCI(0xc9)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xca, (int*)(RCI(0xca)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xcb, (int*)(RCI(0xcb)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xcc, (int*)(RCI(0xcc)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0xcd, (int*)(RCI(0xcd)), -1, -1, 0, 0); // 0x0046a401
            if (g_ScreenMode == 2) {
                AddButton(0xce, (int*)(RCI(0xce)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xcf, (int*)(RCI(0xcf)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xd0, (int*)(RCI(0xd0)), -1, -1, 0, 0); // 0x0046a401
                AddButton(0xd1, (int*)(RCI(0xd1)), -1, -1, 0, 0); // 0x0046a401
            }
        }
    }
    AddButton(0xfc, (int*)(RCI(0xfc)), -1, -1, 0, 0); // 0x0046a401
    if ((MenuPage == 0) && (TrackSelectionOpen == 0)) {
        AddButton(0xd2, (int*)(RCI(0xd2)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xd3, (int*)(RCI(0xd3)), -1, -1, 0, 0); // 0x0046a401
    }
    if (g_ScreenMode == 1) {
        AddButton(0xe1, (int*)(RCI(0xe1)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0xe2, (int*)(RCI(0xe2)), -1, -1, 0, 0); // 0x0046a401
    }
    AddButton(0xe3, (int*)(RCI(0xe3)), -1, -1, 0, 0); // 0x0046a401
    AddButton(0xe4, (int*)(RCI(0xe4)), -1, -1, 0, 0); // 0x0046a401
    AddButton(0xe5, (int*)(RCI(0xe5)), -1, -1, 0, 0); // 0x0046a401
    AddButton(0xfe, (int*)(RCI(0xfe)), -1, -1, 0, 0); // 0x0046a401
    AddButton(0xff, (int*)(RCI(0xff)), -1, -1, 0, 0); // 0x0046a401
    AddButton(0x100, (int*)(RCI(0x100)), -1, -1, 0, 0); // 0x0046a401
    AddButton(0x101, (int*)(RCI(0x101)), -1, -1, 0, 0); // 0x0046a401
    AddButton(0x102, (int*)(RCI(0x102)), -1, -1, 0, 0); // 0x0046a401
    if (TrackSelectionOpen != 0) {
        if (g_ScreenMode != 2) {
            setRect(RCI(0x50), 0x26, 0x175, 0x4d, 0x19c);
            AddButton(0x50, (int*)(RCI(0x50)), -1, -1, 0, 0); // 0x0046a401
            setRect(RCI(0x51), 0x1d, 0x1b2, 0x58, 0x1cd);
            AddButton(0x51, (int*)(RCI(0x51)), -1, -1, 0, 0); // 0x0046a401
            setRect(RCI(0x6c), 100, 0x23, 0x6e, 0x2d);
            AddButton(0x6c, (int*)(RCI(0x6c)), -1, -1, 0, 0); // 0x0046a401
            screenModeIndex = 0;
            loopIndexD_05 = 0;
            do {
                setRect(RCI(0x52 + loopIndexD_05), 0xf, 0x23 + loopIndexD_05 * 0xf, 100, 0x32 + loopIndexD_05 * 0xf);
                AddButton(screenModeIndex + 0x52, (int*)(RCI(0x52 + loopIndexD_05)), -1, -1, 0, 0); // 0x0046a401
                if ((short)screenModeIndex < 0x13) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                loopIndexD_05 = loopIndexD_05 + 1;
            } while ((short)screenModeIndex < 0x14);
        } else {
            pq = &TrackWin;
            pq->Changed = 0;
            xP = pq->X;
            pq->Changed = 0;
            yP = pq->Y;
            setRect(RCI(0x50), xP + 0x26, yP + 0xfa, xP + 0x4d, yP + 0x121);
            AddButton(0x50, (int*)(RCI(0x50)), -1, -1, 0, 0); // 0x0046a401
            setRect(RCI(0x51), xP + 0x1d, yP + 0x126, xP + 0x58, yP + 0x141);
            AddButton(0x51, (int*)(RCI(0x51)), -1, -1, 0, 0); // 0x0046a401
            setRect(RCI(0x6c), xP + 0x6e, yP + 5, xP + 0x78, yP + 0xf);
            AddButton(0x6c, (int*)(RCI(0x6c)), -1, -1, 0, 0); // 0x0046a401
            rightP2 = xP + 100;
            rightP = xP + 10;
            screenModeIndex = 0;
            loopIndexD_06 = 0;
            do {
                setRect(RCI(0x52 + loopIndexD_06), rightP, yP + 4 + loopIndexD_06 * 0xc, rightP2, yP + 0x10 + loopIndexD_06 * 0xc);
                AddButton(screenModeIndex + 0x52, (int*)(RCI(0x52 + loopIndexD_06)), -1, -1, 0, 0); // 0x0046a401
                if ((short)screenModeIndex < 0x13) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
                loopIndexD_06 = loopIndexD_06 + 1;
            } while ((short)screenModeIndex < 0x14);
        }
        ScrollThumbRects[3] = 0;
        for (button = Buttons; button != 0; button = button->Next) {
            if (button->Id == 0x6c) {
                ScrollThumbRects[3] = button->Rect;
                return;
            }
        }
        return;
    }
    if (g_ScreenMode == 2) {
        return;
    }
    setRect(RCI(0x67), 8, 0x30, 0x6d, 0x41);
    setRect(RCI(0x68), 8, 0x56, 0x6d, 0x67);
    setRect(RCI(0x69), 8, 0x7c, 0x6d, 0x8d);
    setRect(RCI(0x6a), 8, 0xa2, 0x6d, 0xb3);
    setRect(RCI(0x6b), 8, 200, 0x6d, 0xd9);
    setRect(RCI(0x6e), 0x24, 0x1be, 0x52, 0x1cf);
    setRect(RCI(0x6f), 8, 0x1be, 0x36, 0x1cf);
    setRect(RCI(0x70), 0x3e, 0x1be, 0x6c, 0x1cf);
    switch (MenuPage) {
    case 1:
        screenModeIndex = 0x67;
        loopIndexD_07 = 0x67;
        do {
            AddButton(screenModeIndex, (int*)(RCI(loopIndexD_07)), -1, -1, 0, 0); // 0x0046a401
            if ((short)screenModeIndex <= 0x6b) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
            loopIndexD_07 = loopIndexD_07 + 1;
        } while ((short)screenModeIndex <= 0x6b);
        AddButton(0x6e, (int*)(RCI(0x6e)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 2:
        setRect(RCI(0x86), 0x2c, 0x39, 0x49, 0x46);
        setRect(RCI(0x87), 8, 99, 0x6e, 0x70);
        setRect(RCI(0x88), 0x2c, 0x8d, 0x49, 0x9a);
        setRect(RCI(0x89), 0x2c, 0xb7, 0x49, 0xc4);
        setRect(RCI(0x8a), 9, 0xe1, 0x1a, 0xee);
        setRect(RCI(0x8b), 0x5c, 0xe1, 0x6d, 0xee);
        setRect(RCI(0x8c), 0x35, 0xe2, 0x3f, 0xee);
        setRect(RCI(0x8d), 9, 0x10b, 0x1a, 0x118);
        setRect(RCI(0x8e), 0x5c, 0x10b, 0x6d, 0x118);
        setRect(RCI(0x8f), 0x35, 0x10c, 0x3f, 0x118);
        setRect(RCI(0x90), 9, 0x135, 0x1a, 0x142);
        setRect(RCI(0x91), 0x5c, 0x135, 0x6d, 0x142);
        setRect(RCI(0x92), 0x35, 0x136, 0x3f, 0x142);
        setRect(RCI(0x93), 0x2c, 0x15f, 0x49, 0x16c);
        setRect(RCI(0x94), 0x2c, 0x184, 0x49, 0x191);
        setRect(RCI(0x95), 8, 0x1a9, 0x6e, 0x1b6);
        screenModeIndex = 0x86;
        loopIndexD_08 = 0x86;
        do {
            AddButton(screenModeIndex, (int*)(RCI(loopIndexD_08)), -1, -1, 0, 0); // 0x0046a401
            if ((short)screenModeIndex <= 0x95) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
            loopIndexD_08 = loopIndexD_08 + 1;
        } while ((short)screenModeIndex <= 0x95);
        AddButton(0x6e, (int*)(RCI(0x6e)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 3:
        setRect(RCI(0x96), 9, 0x55, 0x1a, 0x5f);
        setRect(RCI(0x97), 0x5c, 0x55, 0x6d, 0x5f);
        setRect(RCI(0x98), 0x35, 0x54, 0x3f, 0x5f);
        setRect(RCI(0x99), 8, 0x7d, 0x6e, 0x89);
        setRect(RCI(0x9a), 0x2b, 0xa7, 0x48, 0xb3);
        screenModeIndex = 0x96;
        loopIndexD_09 = 0x96;
        do {
            AddButton(screenModeIndex, (int*)(RCI(loopIndexD_09)), -1, -1, 0, 0); // 0x0046a401
            if ((short)screenModeIndex <= 0x9a) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
            loopIndexD_09 = loopIndexD_09 + 1;
        } while ((short)screenModeIndex <= 0x9a);
        setRect(RCI(0x9d), 0x2b, 0xd1, 0x49, 0xde);
        AddButton(0x9d, (int*)(RCI(0x9d)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0x9e), 0x2b, 0xfb, 0x49, 0x108);
        AddButton(0x9e, (int*)(RCI(0x9e)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0x9f), 8, 0x125, 0x6e, 0x132);
        AddButton(0x9f, (int*)(RCI(0x9f)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0xa0), 0x2b, 0x14f, 0x49, 0x15c);
        AddButton(0xa0, (int*)(RCI(0xa0)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0xa1), 0x2b, 0x179, 0x49, 0x186);
        AddButton(0xa1, (int*)(RCI(0xa1)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x6f, (int*)(RCI(0x6f)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x70, (int*)(RCI(0x70)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 4:
        setRect(RCI(0xa5), 9, 0x55, 0x1a, 0x5f);
        AddButton(0xa5, (int*)(RCI(0xa5)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0xa6), 0x5c, 0x55, 0x6d, 0x5f);
        AddButton(0xa6, (int*)(RCI(0xa6)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0xa7), 0x2b, 0x7f, 0x48, 0x8b);
        AddButton(0xa7, (int*)(RCI(0xa7)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0xa8), 0x2b, 0xa7, 0x48, 0xb3);
        AddButton(0xa8, (int*)(RCI(0xa8)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0xa9), 0x2b, 0xcf, 0x48, 0xdb);
        AddButton(0xa9, (int*)(RCI(0xa9)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x6e, (int*)(RCI(0x6e)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 5:
        loopIndexD_10 = 0;
        int yPos11; yPos11 = 0x39;
        xPosition_15 = 9;
        do {
            setRect(RCI(0x7d + loopIndexD_10), 8, yPos11, 0x6e, yPos11 + 0x1e);
            loopIndexD_10 = loopIndexD_10 + 1;
            yPos11 = yPos11 + 0x2a;
            xPosition_15 = xPosition_15 + -1;
        } while (xPosition_15 != 0);
        temp = 9;
        if (MenuSubPage == 0xb) {
            temp = 1;
        }
        screenModeIndex = 0x7d;
        if (screenModeIndex < temp + 0x7d) {
            do {
                AddButton(screenModeIndex, (int*)(RCI((short)screenModeIndex)), -1, -1, 0, 0); // 0x0046a401
                screenModeIndex = screenModeIndex + 1;
            } while ((short)screenModeIndex < temp + 0x7d);
        }
        if (MenuSubPage == 0xb) {
            AddButton(0x6e, (int*)(RCI(0x6e)), -1, -1, 0, 0); // 0x0046a401
        } else {
            AddButton(0x6f, (int*)(RCI(0x6f)), -1, -1, 0, 0); // 0x0046a401
            AddButton(0x70, (int*)(RCI(0x70)), -1, -1, 0, 0); // 0x0046a401
        }
        break;
    case 6:
        loopIndexD_11 = 0;
        int yPos12; yPos12 = 0x2f;
        xPosition_16 = 10;
        do {
            setRect(RCI(0x72 + loopIndexD_11), 0x2b, yPos12, 0x49, yPos12 + 0xd);
            loopIndexD_11 = loopIndexD_11 + 1;
            yPos12 = yPos12 + 0x2a;
            xPosition_16 = xPosition_16 + -1;
        } while (xPosition_16 != 0);
        screenModeIndex = 0x72;
        loopIndexD_12 = 0x72;
        do {
            AddButton(screenModeIndex, (int*)(RCI(loopIndexD_12)), -1, -1, 0, 0); // 0x0046a401
            if ((short)screenModeIndex <= 0x7b) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
            loopIndexD_12 = loopIndexD_12 + 1;
        } while ((short)screenModeIndex <= 0x7b);
        AddButton(0x6f, (int*)(RCI(0x6f)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x70, (int*)(RCI(0x70)), -1, -1, 0, 0); // 0x0046a401
        break;
    case 7:
        setRect(RCI(0xa3), 9, 0x39, 0x1a, 0x46);
        AddButton(0xa3, (int*)(RCI(0xa3)), -1, -1, 0, 0); // 0x0046a401
        setRect(RCI(0xa4), 0x5c, 0x39, 0x6d, 0x46);
        AddButton(0xa4, (int*)(RCI(0xa4)), -1, -1, 0, 0); // 0x0046a401
        AddButton(0x6e, (int*)(RCI(0x6e)), -1, -1, 0, 0); // 0x0046a401
        break;
    default:
        return;
    case 8:
        loopIndexD_13 = 0;
        int yPos13; yPos13 = 0x2f;
        xPosition_17 = 6;
        do {
            setRect(RCI(0x72 + loopIndexD_13), 0x2b, yPos13, 0x49, yPos13 + 0xd);
            loopIndexD_13 = loopIndexD_13 + 1;
            yPos13 = yPos13 + 0x2a;
            xPosition_17 = xPosition_17 + -1;
        } while (xPosition_17 != 0);
        screenModeIndex = 0x72;
        loopIndexD_14 = 0x72;
        do {
            AddButton(screenModeIndex, (int*)(RCI(loopIndexD_14)), -1, -1, 0, 0); // 0x0046a401
            if ((short)screenModeIndex <= 0x77) { screenModeIndex = screenModeIndex + 1; } else { screenModeIndex = screenModeIndex + 1; }
            loopIndexD_14 = loopIndexD_14 + 1;
        } while ((short)screenModeIndex <= 0x77);
        AddButton(0x6e, (int*)(RCI(0x6e)), -1, -1, 0, 0); // 0x0046a401
        break;
    }
}
