#include "EQ_Main2.h"
#include "EQ_Main3.h"
#include "EQ_TextIO.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" short g_0x007d0268;   // g_DoAbilityList[2] (0x007D0268), its own container: see the label at the ability lists below
extern "C" short g_0x007d0270;   // g_AbilityList[2] (0x007D0270), its own container: see the label at the ability lists below
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" short g_0x007d0274;   // g_AbilityList[4] (0x007D0274), its own container: see the label at the ability lists below
// colorpick cost array -- a function-wide CHAR web penalises EBX by its weight for every
// long callee-saved web, because EBX is the only callee-saved register with a byte subregister, so a
// byte-needing web loses one of its 4 options when a long web takes EBX. Measured on 0x004932bf:
// char type = hb->type; -> colorpick slot0/slot2 EBX cost=3800 (esi/edi/ebp=0); changing it to
// char type = hb->type; -> EBX cost=0, byte_diffs 5912->5737. A corpus twin whose stack param
// DOES land in EBX (0x0049d9da CRaid_RenameMember) shows EBX cost=0 at the same slots.
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x004932bf EQ_Main_drawHotButton
// Mac (__ZN7EQ_Main13drawHotButtonEi) and PPC (drawHotButton__7EQ_MainFi) name it; ours: drawHotButton_AA. It draws one
// hot button. Caller: EQ_Main::draw 0x00454aa1 (twice).
// member function (ECX=this=ESI), EBP frame 0xa0, RET 4. MONSTER (1580 instrs, dense type dispatch).

#include "EQ_TextO.h"
#include "EQ_Main.h"
struct EQ_Image_v {                  // the image fields as this function writes them (EQ_Image.h has Unknown000 only)
    int  desc;                       // +0
    int  left, top, right, bottom;   // +4..+0x13 (used only for the _0795584 static)
};



#include "StringTable.h"


#include "CHotButtonWnd.h"   // HotButtonSlot (the hot-button slots)

#include "SkillManager.h"
#include "EQMisc.h"
extern "C" {
    // each "extern" line in this block that names a data file is defined there
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4 (g_HotkeyPage, EQMisc.h)
#pragma pack(push, 1)
extern "C" unsigned char g_0x007f67f8[];   // g_HotButtonSlots (EQMisc.h)
#pragma pack(pop)
    extern char g_0x007cd844;   // g_PrimaryAttackReady (EQ_Main_data.cpp)
    extern unsigned char g_0x007cd7e0[];   // DoAbility cooldown byte array (CActionsWnd_data.cpp)
/* g_0x007cd7e0_p removed: the address's definition is elsewhere */
/* g_0x007cd7e0_q removed: the address's definition is elsewhere */
/* g_0x007cd7e0_r removed: the address's definition is elsewhere */
/* g_0x007cd7e0_s removed: the address's definition is elsewhere */
/* g_0x007cd7e0_t removed: the address's definition is elsewhere */
/* g_0x007cd7e0_u removed: the address's definition is elsewhere */
/* g_0x007cd7e0_v removed: the address's definition is elsewhere */
/* g_0x007cd7e0_w removed: the address's definition is elsewhere */
/* g_0x007cd7e0_x removed: the address's definition is elsewhere */
/* g_0x007cd7e0_y removed: the address's definition is elsewhere */
#pragma bss_seg(".datz$0079541c")
extern "C" { int g_0x0079541c; }   // 0x0079541c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809448")
extern "C" { int g_0x00809448; }   // 0x00809448 zero-fill: placed by its section name
#pragma bss_seg()
// Left on purpose (measured): the ability lists g_DoAbilityList (short[4], 0x007D0264) and g_AbilityList (short[6],
// 0x007D026C) are read here one slot per base symbol. Declaring the lists as their arrays and reading every slot by index changes this
// function's code (+16 bytes; the same in EQ_DragItem::draw, +2 to +0x23 bytes there). So the even slots are read through their own
// 4-byte containers (declared short: g_0x007d0264, g_0x007d0268, g_0x007d026c, g_0x007d0270, g_0x007d0274), and the odd slots, which
// sit at +2 inside those containers, through the views below. A view's link name is only its base symbol: the datum declared there is
// not what it reads (0x007D0260 is g_SoundMixAhead, 0x007D0258 g_WaitingForNPC, 0x007D0254 g_WaitingForServerAck, 0x007D0250 /
// 0x007D024C lie inside OtherHitsOther). The two short declarations are inside the extern "C" block (C linkage).
    extern short g_0x007d0264;  // g_DoAbilityList (EQMisc.h), read as its slot [0]; short, not short[4], on purpose: see the label above
extern "C" struct { char pad[0x12]; short v; } g_0x007d0258;   // .v = g_DoAbilityList[3] (0x007D026A)
extern "C" struct { char pad[0x6]; short v; } g_0x007d0260;   // .v = g_DoAbilityList[1] (0x007D0266)
extern "C" struct { char pad[0x1a]; short v; } g_0x007d0254;   // .v = g_AbilityList[1] (0x007D026E)
    extern short g_0x007d026c;  // g_AbilityList (EQMisc.h), read as its slot [0]; short, not short[6], on purpose: see the label above
extern "C" struct { char pad[0x22]; short v; } g_0x007d0250;   // .v = g_AbilityList[3] (0x007D0272)
extern "C" struct { char pad[0x2a]; short v; } g_0x007d024c;   // .v = g_AbilityList[5] (0x007D0276)
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c (g_RunMode, EQMisc.h)
    extern char g_0x00798734;   // g_needsUIRefresh (type6 caseB) (EQ_Main_data.cpp)
#pragma bss_seg(".datz$007957fc")
extern "C" { int g_0x007957fc; }   // 0x007957fc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795800")
extern "C" { int g_0x00795800; }   // 0x00795800 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795804")
extern "C" { int g_0x00795804; }   // 0x00795804 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795808")
extern "C" { int g_0x00795808; }   // 0x00795808 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079580c")
extern "C" { int g_0x0079580c; }   // 0x0079580c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795810")
extern "C" { int g_0x00795810; }   // 0x00795810 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795814")
extern "C" { int g_0x00795814; }   // 0x00795814 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795818")
extern "C" { int g_0x00795818; }   // 0x00795818 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079581c")
extern "C" { int g_0x0079581c; }   // 0x0079581c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795820")
extern "C" { int g_0x00795820; }   // 0x00795820 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795824")
extern "C" { int g_0x00795824; }   // 0x00795824 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795828")
extern "C" { int g_0x00795828; }   // 0x00795828 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007955e4")
extern "C" { int g_0x007955e4; }   // 0x007955e4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007955e8")
extern "C" { int g_0x007955e8; }   // 0x007955e8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079564c")
extern "C" { int g_0x0079564c; }   // 0x0079564c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795650")
extern "C" { int g_0x00795650; }   // 0x00795650 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795654")
extern "C" { int g_0x00795654; }   // 0x00795654 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795658")
extern "C" { int g_0x00795658; }   // 0x00795658 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795930")
extern "C" { int g_0x00795930; }   // 0x00795930 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795934")
extern "C" { int g_0x00795934; }   // 0x00795934 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795938")
extern "C" { int g_0x00795938; }   // 0x00795938 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079593c")
extern "C" { int g_0x0079593c; }   // 0x0079593c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795940")
extern "C" { int g_0x00795940; }   // 0x00795940 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795944")
extern "C" { int g_0x00795944; }   // 0x00795944 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795948")
extern "C" { int g_0x00795948; }   // 0x00795948 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079594c")
extern "C" { int g_0x0079594c; }   // 0x0079594c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795950")
extern "C" { int g_0x00795950; }   // 0x00795950 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795954")
extern "C" { int g_0x00795954; }   // 0x00795954 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795958")
extern "C" { int g_0x00795958; }   // 0x00795958 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079595c")
extern "C" { int g_0x0079595c; }   // 0x0079595c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795964")
extern "C" { int g_0x00795964; }   // 0x00795964 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00795584")
extern "C" { int g_0x00795584; }   // 0x00795584 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f9570")
extern "C" { EQ_Main2* g_0x007f9570; }   // 0x007f9570 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f956c")
extern "C" { EQ_Main3* g_0x007f956c; }   // 0x007f956c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f9518")
extern "C" { EQ_TextIO* g_0x007f9518; }   // 0x007f9518 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f9598")
extern "C" { EQ_TextO* g_0x007f9598; }   // 0x007f9598 zero-fill: placed by its section name
#pragma bss_seg()
    extern char  g_0x0062ffe0;  // EmptyStringValue (EQ_Main_data.cpp)
    extern char  g_0x0062ffe0;  // was char g_0x0062ffe0_q; (a second definition, same address)
}

extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int); // 0x005e32b0 SetRect
extern int   g_0x0063d3a8;  // FontArial10
extern int   g_0x0063d3ac;  // FontArial12


#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPMInfo.h"
void EQ_Main::drawHotButton(int buttonIndex)   // 0x004932bf
{
    char textBuffer[128];
    struct { int textLength; int abilityId; int buttonWidth; char* buttonText; int buttonRect[4]; } layout;

    HotButtonSlot* hb = &(((HotButtonSlot*)g_HotButtonSlots))[(int)g_HotkeyPage * 10 + buttonIndex];   // 0x007F69F6; 0x007f6862
    int bcmp = buttonIndex;
    char type = hb->Type;

    int buttonImage;
    int currentButton;
    SkillManager* skill; int cdi; int item; int bi4;
    int cd, fe88;
    short sv;
    char* textPtr;
    int xPosition, yText, colorVal, fontVal;
    char ready;
    int ent;
    short a;
    int act4;

    if (type == 1) {
        switch ((int)hb->Id) {
        case 0: {
            if ((int)PressedAction == bcmp + 0xc8 || g_PrimaryAttackReady == 0)   // 0x007cd844
                ((EQ_Image*)g_0x00795814)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            else
                ((EQ_Image*)g_0x007957fc)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            item = (int)g_pCharInfo->Inventory[13];
            if (item == 0) return;
            fe88 = CurrentScreen;
            DrawImage((tagRECT*)(char*)ScreenRects[fe88][buttonIndex + 0xc8],
                         ((EQ_Item*)item)->IconID);
            return;
        }
        case 1: {
        if ((int)PressedAction == bcmp + 0xc8 || g_PrimaryAttackReady == 0)   // 0x007cd844
            ((EQ_Image*)g_0x00795818)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
        else
            ((EQ_Image*)g_0x00795800)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
        if (g_pCharInfo->Inventory[11] == 0) return;
        fe88 = CurrentScreen;
        DrawImage((tagRECT*)(char*)ScreenRects[fe88][buttonIndex + 0xc8],
                     g_pCharInfo->Inventory[11]->IconID);
        if (IsStackable(g_pCharInfo->Inventory[11]) == 0) return;   // 0x004f0bd4
        SetRect(layout.buttonRect, // 0x005e32b0
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][0] + 0x15,
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][1] + 0x1a,
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][2],
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][3]);
        ((EQ_Image*)g_0x00795964)->draw((tagRECT*)((int*)(&layout.buttonRect)), 1);
        sprintf(textBuffer, (char*)"%d", (((EQ_Equipment*)g_pCharInfo->Inventory[11])->StackCount - 1) / (int)((EQ_Equipment*)g_pCharInfo->Inventory[11])->MaxCharges + 1);  // 0x005c5f6c; 0x005fb348
        xPosition = ScreenRects[CurrentScreen][buttonIndex + 0xc8][0] + 0x1a;
        yText = ScreenRects[CurrentScreen][buttonIndex + 0xc8][1] + 0x1f;
        g_pTextO->WriteTextHD(textBuffer, xPosition, yText, 0xa, g_FontArial10, 1); // 0x0063d3a8; 0x0049bf8c
        goto L_r;
        }
        }
        return;
    }

    if (type == 2) {
        switch ((int)hb->Id) {
        case 3:
            sv = g_0x007d0258.v;   // g_DoAbilityList[3]
            if (sv != -1) {
                int s6c; if (sv > 0x64) goto L493bc5; s6c = sv + ((int)&s6c - (int)&s6c); currentButton = (int)PressedAction;
                skill = SkillDict[sv];
                if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s6c; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s6c; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; }



            }
            if ((int)PressedAction == bcmp + 0xc8)
                ((EQ_Image*)g_0x00795828)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            else
                ((EQ_Image*)g_0x00795810)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            return;
        case 0:
            sv = g_DoAbilityList;   // [0] (the label at the ability lists says why it is declared short)
            if (sv != -1) {
                int s78; if (sv > 0x64) goto L493bc5; s78 = sv + ((int)&s78 - (int)&s78); currentButton = (int)PressedAction;
                skill = SkillDict[sv];
                if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s78; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s78; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; }


            }
            if ((int)PressedAction == bcmp + 0xc8)
                ((EQ_Image*)g_0x0079581c)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            else
                ((EQ_Image*)g_0x00795804)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            return;
        case 1:
            sv = g_0x007d0260.v;   // g_DoAbilityList[1]
            if (sv != -1) {
                int s74; if (sv > 0x64) goto L493bc5; s74 = sv + ((int)&s74 - (int)&s74); currentButton = (int)PressedAction;
                skill = SkillDict[sv];
                if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s74; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s74; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; }


            }
            if ((int)PressedAction == bcmp + 0xc8)
                ((EQ_Image*)g_0x00795820)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            else
                ((EQ_Image*)g_0x00795808)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            return;
        case 2:
            sv = g_0x007d0268;   // g_DoAbilityList[2]
            if (sv != -1) {
                int s70; if (sv > 0x64) goto L493bc5; s70 = sv + ((int)&s70 - (int)&s70); currentButton = (int)PressedAction;
                skill = SkillDict[sv];
                if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s70; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s70; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; }


            }
            if ((int)PressedAction == bcmp + 0xc8)
                ((EQ_Image*)g_0x00795824)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            else
                ((EQ_Image*)g_0x0079580c)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
            return;
        }
        return;
    }

    if (type == 3) {
        switch ((int)hb->Id) {
        case 0:
            sv = g_AbilityList;   // [0] (the label at the ability lists says why it is declared short)
            if (sv == -1) {
                if ((int)PressedAction == bcmp + 0xc8)
                    ((EQ_Image*)g_0x00795948)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                else
                    ((EQ_Image*)g_0x00795930)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                return;
            }
            { int s68; if (sv > 0x64) goto L493bc5; s68 = sv + ((int)&s68 - (int)&s68); currentButton = (int)PressedAction;
            skill = SkillDict[sv];
            if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s68; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s68; } }


L493d63:
            if (g_DoAbilityAvailable[cdi] == 0) goto L493d6f; { char dk = type; if (dk != type) goto Lx; } goto L4935a5;   // 0x007cd7e0
    Lx: if (g_AltTimerReady == 0) goto L493d6f;   // 0x007cd846
    L4935a5:
            fe88 = CurrentScreen; ((EQ_Image*)(((EQ_Image*)(&g_0x0079541c)[skill->ImageIndex])))->draw((tagRECT*)((int*)(char*)ScreenRects[fe88][buttonIndex + 0xc8]), 1); { char dk = type; if ((int*)(dk != type)) goto L493d6f; } return;
        case 1:
            sv = g_0x007d0254.v;   // g_AbilityList[1]
            if (sv == -1) {
                if ((int)PressedAction == bcmp + 0xc8)
                    ((EQ_Image*)g_0x0079594c)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                else
                    ((EQ_Image*)g_0x00795934)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                return;
            }
            { int s64; if (sv > 0x64) goto L493bc5; s64 = sv + ((int)&s64 - (int)&s64); currentButton = (int)PressedAction;
            skill = SkillDict[sv];
            if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s64; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s64; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } }


        case 2:
            sv = g_0x007d0270;   // g_AbilityList[2]
            if (sv == -1) {
                if ((int)PressedAction == bcmp + 0xc8)
                    ((EQ_Image*)g_0x00795950)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                else
                    ((EQ_Image*)g_0x00795938)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                return;
            }
            { int s60; if (sv > 0x64) goto L493bc5; s60 = sv + ((int)&s60 - (int)&s60); currentButton = (int)PressedAction;
            skill = SkillDict[sv];
            if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s60; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s60; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } }


        case 3:
            sv = g_0x007d0250.v;   // g_AbilityList[3]
            if (sv == -1) {
                if ((int)PressedAction == bcmp + 0xc8)
                    ((EQ_Image*)g_0x00795954)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                else
                    ((EQ_Image*)g_0x0079593c)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                return;
            }
            { int s5c; if (sv > 0x64) goto L493bc5; s5c = sv + ((int)&s5c - (int)&s5c); currentButton = (int)PressedAction;
            skill = SkillDict[sv];
            if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s5c; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s5c; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } }


        case 4:
            sv = g_0x007d0274;   // g_AbilityList[4]
            if (sv == -1) {
                if ((int)PressedAction == bcmp + 0xc8)
                    ((EQ_Image*)g_0x00795958)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                else
                    ((EQ_Image*)g_0x00795940)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                return;
            }
            { int s58; if (sv > 0x64) goto L493bc5; s58 = sv + ((int)&s58 - (int)&s58); currentButton = (int)PressedAction;
            skill = SkillDict[sv];
            if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s58; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s58; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } }


        case 5:
            sv = g_0x007d024c.v;   // g_AbilityList[5]
            if (sv == -1) {
                if ((int)PressedAction == bcmp + 0xc8)
                    ((EQ_Image*)g_0x0079595c)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                else
                    ((EQ_Image*)g_0x00795944)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
                return;
            }
            { int s54; if (sv > 0x64) goto L493bc5; s54 = sv + ((int)&s54 - (int)&s54); currentButton = (int)PressedAction;
            skill = SkillDict[sv];
            if ((int)this < 1) { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s54; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } else { if (skill->AltTimer == 2) { if (currentButton == bcmp + 0xc8) goto L493d6f; if ((int)this == 1) goto Lx; goto Lx; } if (currentButton == bcmp + 0xc8) goto L493d6f; cdi = s54; if ((int)this == 1) goto L493d63; if (bcmp == 1) goto L493d63; goto L493d63; } }


        }
        return;


L493bc5:
    if (sv == 0x6f) {
        if ((int)PressedAction == bcmp + 0xc8 || g_AltTimerReady == 0)   // 0x007cd846
            ((EQ_Image*)g_0x007955e8)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
        else
            ((EQ_Image*)g_0x007955e4)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
        return;
    }
    if (sv == 0x6b) {
        if ((int)PressedAction == bcmp + 0xc8 ||
            g_pDisplay->GameTimeMs < (unsigned int)(int)g_pSelf->ActorInfo->RecastTimeout[9])
            ((EQ_Image*)g_0x00795650)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
        else
            ((EQ_Image*)g_0x0079564c)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
        return;
    }
    if (sv != 0x69) return;
    if ((int)PressedAction == bcmp + 0xc8 ||
        g_pDisplay->GameTimeMs < (unsigned int)(int)g_pSelf->ActorInfo->RecastTimeout[9])
        ((EQ_Image*)g_0x00795658)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
    else
        ((EQ_Image*)g_0x00795654)->draw((tagRECT*)(ScreenRects[CurrentScreen][buttonIndex + 0xc8]), 1);
    return;

L493d6f:
    fe88 = CurrentScreen;
    ((EQ_Image*)(((EQ_Image*)(&g_0x0079541c)[skill->ImageIndex2])))->draw(
        (tagRECT*)((int*)(char*)ScreenRects[fe88][buttonIndex + 0xc8]), 1);
    return;
    }

    if (type == 4) {

        bi4 = buttonIndex;
        ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle;
        act4 = (((HotButtonSlot*)g_HotButtonSlots))[bi4 + (int)g_HotkeyPage * 10].Id;   // 0x007F69F6; 0x007f6862
        if (act4 >= 0x78) {
        char* nameStr;
        layout.abilityId = act4 - 0x78;
        layout.textLength = 0;
        if (g_pAltAdvManager->IsAbilityReady(g_pCharInfo, &layout.abilityId, &layout.textLength) && (int)PressedAction != bi4 + 0xc8) // 0x004b755b
            SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x223, 0x30, 0x24b, 0x58); // 0x005e32b0
        else
            SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x24b, 0x30, 0x273, 0x58); // 0x005e32b0
        fe88 = CurrentScreen;
        ((EQ_Image*)g_0x00795584)->draw(
            (tagRECT*)(ScreenRects[fe88][bi4 + 0xc8]), 1);
        nameStr = &g_0x0062ffe0;
        if (g_pAltAdvManager->Abilities[(short)layout.abilityId]->ShortLabel1Id > 0)
            nameStr = g_pStringTable->getString(g_pAltAdvManager->Abilities[(short)layout.abilityId]->ShortLabel1Id, 0); // 0x007f9490; 0x00550efe
        layout.buttonText = &g_0x0062ffe0;
        if (g_pAltAdvManager->Abilities[(short)layout.abilityId]->ShortLabel2Id > 0)
            layout.buttonText = g_pStringTable->getString(g_pAltAdvManager->Abilities[(short)layout.abilityId]->ShortLabel2Id, 0); // 0x007f9490; 0x00550efe
        fe88 = CurrentScreen;
        char* br = (char*)this + (int)(bi4 + fe88 * 0x258) * 0x10;   // this + the slot's flat offset; ScreenRects[fe88][bi4 + 0xc8][0] / [2] ride as the displacements 0x64c1c / 0x64c24 -- an int* to the slot gives 0 of 4 (measured)
        int bw = *(int*)(br + 0x64c24) - *(int*)(br + 0x64c1c);
        if (*nameStr == 0) { layout.buttonWidth = bw; goto Lnm; }
        layout.buttonWidth = bw;
        if (*layout.buttonText == 0 || *layout.buttonText == ' ') {
        Lnm:
            int w = layout.buttonWidth - CtPixelWidth12(nameStr);
            w = w / 2;
            fe88 = CurrentScreen;
            yText = ScreenRects[fe88][buttonIndex + 0xc8][1] + 0xe;
            xPosition = ScreenRects[fe88][buttonIndex + 0xc8][0] + w;

            g_pTextO->WriteTextHD(nameStr, xPosition, yText, 0x14, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
            return;
        } else {
            int w = layout.buttonWidth - CtPixelWidth12(nameStr);
            w = w / 2;
            fe88 = CurrentScreen;
            g_pTextO->WriteTextHD(nameStr, // 0x0049bf8c
                ScreenRects[fe88][bi4 + 0xc8][0] + w,
                ScreenRects[fe88][bi4 + 0xc8][1] + 9,
                0x14, g_FontArial12, 1);   // 0x0063d3ac
            int w2 = layout.buttonWidth - CtPixelWidth12(layout.buttonText);
            w2 = w2 / 2;
            fe88 = CurrentScreen;
            yText = ScreenRects[fe88][buttonIndex + 0xc8][1] + 0x13;
            xPosition = ScreenRects[fe88][buttonIndex + 0xc8][0] + w2;

            g_pTextO->WriteTextHD(layout.buttonText, xPosition, yText, 0x14, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
            goto L_r;
        }
        }
        {
            if ((int)PressedAction == bi4 + 0xc8)
                SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x24b, 0x30, 0x273, 0x58); // 0x005e32b0
            else
                SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x223, 0x30, 0x24b, 0x58); // 0x005e32b0
            fe88 = CurrentScreen;
            ((EQ_Image*)g_0x00795584)->draw(
                (tagRECT*)(ScreenRects[fe88][bi4 + 0xc8]), 1);
            layout.textLength = strlen(g_Socials[((int)(((HotButtonSlot*)g_HotButtonSlots))[bi4 + (int)g_HotkeyPage * 10].Id % 0xc + ((int)(((HotButtonSlot*)g_HotButtonSlots))[bi4 + (int)g_HotkeyPage * 10].Id / 0xc) * 0xc)].Name);  // 0x007F6862, 0x007F69F6; 0x005c69d0
            short acc = 0;
            if ((short)layout.textLength > 0) {
                char* pc = g_Socials[((int)(((HotButtonSlot*)g_HotButtonSlots))[bi4 + (int)g_HotkeyPage * 10].Id % 0xc + ((int)(((HotButtonSlot*)g_HotButtonSlots))[bi4 + (int)g_HotkeyPage * 10].Id / 0xc) * 0xc)].Name;   // 0x007F69F6; 0x007f6862
                int n = (short)layout.textLength;
                do {
                    if (*pc > 0)
                        acc += *(unsigned short*)((char*)g_0x00809448 + *pc * 4);
                    pc++;
                    n--;
                } while (n != 0);
            }
            acc >>= 1;
            if (acc > 0x11) acc = 0x11;
            int socialIndex = ((int)(((HotButtonSlot*)g_HotButtonSlots))[bi4 + (int)g_HotkeyPage * 10].Id % 0xc + ((int)(((HotButtonSlot*)g_HotButtonSlots))[bi4 + (int)g_HotkeyPage * 10].Id / 0xc) * 0xc);   // 0x007F69F6; the social   // was g_0x007f6862
            textPtr = g_Socials[socialIndex].Name;
            fe88 = CurrentScreen;
            yText = ScreenRects[fe88][buttonIndex + 0xc8][1] + 0xf;
            xPosition = ScreenRects[fe88][buttonIndex + 0xc8][0] -
                        acc + 0x14;
            g_pTextO->WriteTextHD(textPtr, xPosition, yText, // 0x0049bf8c
                g_Socials[socialIndex].Color, g_FontArial12, 1);   // 0x0063d3ac
            goto L_r;
        }


    }
    if (type == 5) {

        switch ((((HotButtonSlot*)g_HotButtonSlots))[buttonIndex + (int)g_HotkeyPage * 10].Id) {   // 0x007F69F6; 0x007f6862
        case 1:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x117, 9, 0x146, 0x38); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 2:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1aa, 9, 0x1d9, 0x38); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 3:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x179, 9, 0x1a8, 0x38); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 4:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1db, 9, 0x20a, 0x38); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 5:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x148, 9, 0x177, 0x38); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 6:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x117, 0x8d, 0x146, 0xbc); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 7:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x179, 0x4b, 0x1a8, 0x7a); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 8:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x179, 0x8d, 0x1a8, 0xbc); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 9:  ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x148, 0x4b, 0x177, 0x7a); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 10: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1db, 0x4b, 0x209, 0x7a); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0xb: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x179, 0xcf, 0x1a8, 0xfe); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0xc: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1aa, 0x4b, 0x1d9, 0x7a); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0xd: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x117, 0xcf, 0x146, 0xfe); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0xe: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x148, 0xcf, 0x177, 0xfe); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0xf: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x117, 0x4b, 0x146, 0x7a); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x10: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x20c, 0x4b, 0x23b, 0x7a); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x11: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x148, 0x8d, 0x177, 0xbc); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x12: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1db, 0x8d, 0x20a, 0xbc); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x13: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x20c, 0x8d, 0x23b, 0xbc); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x14: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1aa, 0x8d, 0x1d9, 0xbc); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x15: ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1aa, 0xcf, 0x1d9, 0xfe); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x16: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x85, 0xfe, 0xb4, 0x12d); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x17: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x85, 0x12f, 0xb4, 0x15e); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x18: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x85, 0x160, 0xb4, 0x18f); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x19: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x85, 0x191, 0xb4, 0x1c0); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x1a: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xb6, 0xfe, 0xe4, 0x12d); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x1b: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xb6, 0x12f, 0xe5, 0x15e); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x1c: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xb6, 0x160, 0xe5, 0x18f); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        case 0x1d: ((EQ_Image_v*)g_0x00795584)->desc = g_pMain3->OverlayHandle;
                 SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xb6, 0x191, 0xe5, 0x1c0); if ((int)SetRect == 1) break; if ((int)SetRect == (int)this) break; break; // 0x005e32b0
        default: goto L494748tail;
        }
        SetRect(layout.buttonRect, // 0x005e32b0
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][0] - 3,
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][1] - 3,
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][2],
                     ScreenRects[CurrentScreen][buttonIndex + 0xc8][3]);
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)((int*)(&layout.buttonRect)), 1);
        goto L494748tail;
    }

    if (type != 6) { if (type == 7) return; if (type == 8) return; return; }
        int rt6, rb6;
        switch ((((HotButtonSlot*)g_HotButtonSlots))[buttonIndex + (int)g_HotkeyPage * 10].Id) {   // 0x007F69F6; 0x007f6862
        case 0: {
            rb6 = 0xa0;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xa1, 0x78, 0xc9, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x79, 0x78, 0xa1, rb6); } // 0x005e32b0
            break; }
        case 1: {
            if (g_InvitePending != 0) {   // 0x007f6afa
                rb6 = 0x1b8;
                if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbb, 400, 0xe3, rb6); } // 0x005e32b0
                else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x93, 400, 0xbb, rb6); } // 0x005e32b0
            } else {
                rb6 = 0x78;
                if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x45, 0x50, 0x6d, rb6); } // 0x005e32b0
                else { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x1d, 0x50, 0x45, rb6); } // 0x005e32b0
            }
            break; }
        case 2: {
            rb6 = 0xf0;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbb, 200, 0xe3, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x93, 200, 0xbb, rb6); } // 0x005e32b0
            break; }
        case 3: {
            rb6 = 0x118;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbb, 0xf0, 0xe3, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x93, 0xf0, 0xbb, rb6); } // 0x005e32b0
            break; }
        case 4: {
            if (g_pControlledPlayer->StandingState == 0x6e) {
                rb6 = 200;
                if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbb, 0xa0, 0xe3, rb6); } // 0x005e32b0
                else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x93, 0xa0, 0xbb, rb6); } // 0x005e32b0
            } else {
                rb6 = 0x168;
                if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbb, 0x140, 0xe3, rb6); } // 0x005e32b0
                else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x93, 0x140, 0xbb, rb6); } // 0x005e32b0
            }
            break; }
        case 5: {
            if (g_RunMode != 0) {   // 0x0079856d
                rb6 = 0x78;
                if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xa1, 0x50, 0xc9, rb6); } // 0x005e32b0
                else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x79, 0x50, 0xa1, rb6); } // 0x005e32b0
            } else {
                rb6 = 0x1e0;
                if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbb, 0x1b8, 0xe3, rb6); } // 0x005e32b0
                else { ((EQ_Image_v*)g_0x00795584)->desc = g_pMain2->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x93, 0x1b8, 0xbb, rb6); } // 0x005e32b0
            }
            break; }
        case 6: {
            rb6 = 0x50;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x95, 0x28, 0xbd, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x6d, 0x28, 0x95, rb6); } // 0x005e32b0
            break; }
        case 7: {
            rb6 = 0x78;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x95, 0x50, 0xbd, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0x6d, 0x50, 0x95, rb6); } // 0x005e32b0
            break; }
        case 8: {
            rb6 = 0x28;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xe5, 0, 0x10d, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbd, 0, 0xe5, rb6); } // 0x005e32b0
            break; }
        case 9: {
            rb6 = 0x50;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xe5, 0x28, 0x10d, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbd, 0x28, 0xe5, rb6); } // 0x005e32b0
            break; }
        case 10: {
            rb6 = 0x78;
            if ((int)PressedAction == bcmp + 0xc8) { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xe5, 0x50, 0x10d, rb6); } // 0x005e32b0
            else { ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle; SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbd, 0x50, 0xe5, rb6); } // 0x005e32b0
            break; }
        case 0xb: {
            if ((int)PressedAction != bcmp + 0xc8 && g_0x00798734 == 0) {
                rb6 = 0xa0; rt6 = 0x78; ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xbd, rt6, 0xe5, rb6); // 0x005e32b0
            } else {
                rb6 = 0xa0; rt6 = 0x78; ((EQ_Image_v*)g_0x00795584)->desc = g_pTextIO->OverlayHandle;
                SetRect(&((EQ_Image_v*)g_0x00795584)->left, 0xe5, rt6, 0x10d, rb6); // 0x005e32b0
            }
            break; }
        default:
            return;
        }
        fe88 = CurrentScreen;
        ((EQ_Image*)g_0x00795584)->draw(
            (tagRECT*)((int*)(char*)ScreenRects[fe88][buttonIndex + 0xc8]), 1);
        L_r: return;

L494748tail:
    {
        a = (((HotButtonSlot*)g_HotButtonSlots))[buttonIndex + (int)g_HotkeyPage * 10].Id;   // 0x007F69F6; 0x007f6862
        if (a != -1 && g_pCharInfo->Inventory[(int)a] != 0) {
            item = (int)g_pCharInfo->Inventory[(int)a];
            fe88 = CurrentScreen;
            DrawImage((tagRECT*)(char*)ScreenRects[fe88][buttonIndex + 0xc8],
                         ((EQ_Item*)item)->IconID);
            if (IsStackable(g_pCharInfo->Inventory[(((HotButtonSlot*)g_HotButtonSlots))[buttonIndex + (int)g_HotkeyPage * 10].Id]) != 0) {   // 0x007F69F6; 0x007f6862; 0x004f0bd4
                SetRect(layout.buttonRect, // 0x005e32b0
                             ScreenRects[CurrentScreen][buttonIndex + 0xc8][0] + 0x19,
                             ScreenRects[CurrentScreen][buttonIndex + 0xc8][1] + 0x1d,
                             ScreenRects[CurrentScreen][buttonIndex + 0xc8][2],
                             ScreenRects[CurrentScreen][buttonIndex + 0xc8][3]);
                ((EQ_Image*)g_0x00795964)->draw((tagRECT*)((int*)(&layout.buttonRect)), 1);
                item = (int)g_pCharInfo->Inventory[(((HotButtonSlot*)g_HotButtonSlots))[buttonIndex + (int)g_HotkeyPage * 10].Id];   // 0x007F69F6; 0x007f6862
                sprintf(textBuffer, (char*)"%d",  // 0x005c5f6c; 0x005fb348
                             (((EQ_Equipment*)item)->StackCount - 1) /
                             (int)((EQ_Equipment*)item)->MaxCharges + 1);
                fe88 = CurrentScreen;
                xPosition = ScreenRects[fe88][buttonIndex + 0xc8][0] + 0x1e;
                yText = ScreenRects[fe88][buttonIndex + 0xc8][1] + 0x22;
        g_pTextO->WriteTextHD(textBuffer, xPosition, yText, 0xa, g_FontArial10, 1); // 0x0063d3a8; 0x0049bf8c
        goto L_r;
            }
        }
        return;



    }
}
