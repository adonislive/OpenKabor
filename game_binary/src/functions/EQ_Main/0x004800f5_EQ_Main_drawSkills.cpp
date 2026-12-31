#include "EQ_Main3.h"
#include "EQ_Main10.h"
#include "EQ_TextIO.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQMisc.h"   // g_FontArial12
extern int g_0x0063d3ac; // FontArial12
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x004800f5 EQ_Main_drawSkills
// Mac (__ZN7EQ_Main10drawSkillsEv) and PPC (drawSkills__7EQ_MainFv) name it; ours was RenderSpellbookPage. It draws the skill
// list from SkillListTop to SkillListCount; nothing in it is a spell book. Caller: draw 0x00454aa1.
// thiscall, this=EDI. 6-slot spell gem render with 124-case icon switch.

#pragma optimize("y", off)

#include "EQ_TextO.h"
#include "EQ_Overlay.h"
#include "EQ_Main.h"
struct tagRECT { int left; int top; int right; int bottom; };


struct EQ_Image_rsp {
};

#include "EQ_PC.h"   // the real class


extern "C" EQ_Image_rsp* g_0x0079583c;
extern "C" EQ_Image_rsp* g_0x007958b8;
extern "C" EQ_Image_rsp* g_0x007958b0;
extern "C" EQ_Image_rsp* g_0x007958c4;
extern "C" EQ_Image_rsp* g_0x007958b4;
extern "C" EQ_Image_rsp* g_0x00795904;
extern "C" EQ_Image_rsp* g_0x007959c4;
extern "C" EQ_Image_rsp* g_0x007958f4;
extern "C" EQ_Image_rsp* g_0x007958d0;
extern "C" EQ_Image_rsp* g_0x00795880;
extern "C" EQ_Image_rsp* g_0x007958dc;
extern "C" EQ_Image_rsp* g_0x007959c8;
extern "C" EQ_Image_rsp* g_0x007959c0;
extern "C" EQ_Image_rsp* g_0x007959bc;
extern "C" EQ_Image_rsp* g_0x007958ac;
extern "C" EQ_Image_rsp* g_0x007958a0;
extern "C" EQ_Image_rsp* g_0x007959b8;
extern "C" EQ_Image_rsp* g_0x007959b4;
extern "C" EQ_Image_rsp* g_0x0079588c;
extern "C" EQ_Image_rsp* g_0x00795890;
extern "C" EQ_Image_rsp* g_0x00795914;
extern "C" EQ_Image_rsp* g_0x007982fc;
extern "C" EQ_Image_rsp* g_0x00795898;
extern "C" EQ_Image_rsp* g_0x00795910;
extern "C" EQ_Image_rsp* g_0x0079590c;
extern "C" EQ_Image_rsp* g_0x007958fc;
extern "C" EQ_Image_rsp* g_0x007958d4;
extern "C" EQ_Image_rsp* g_0x007958d8;
extern "C" EQ_Image_rsp* g_0x00795908;
extern "C" EQ_Image_rsp* g_0x007958f0;
extern "C" EQ_Image_rsp* g_0x00795884;
extern "C" EQ_Image_rsp* g_0x007958cc;
extern "C" EQ_Image_rsp* g_0x007958e4;
extern "C" EQ_Image_rsp* g_0x007958a8;
extern "C" EQ_Image_rsp* g_0x00795888;
extern "C" EQ_Image_rsp* g_0x00795894;
extern "C" EQ_Image_rsp* g_0x007958c8;
extern "C" EQ_Image_rsp* g_0x007958a4;
extern "C" EQ_Image_rsp* g_0x0079589c;
extern "C" EQ_Image_rsp* g_0x007958e0;
extern "C" EQ_Image_rsp* g_0x007958e8;
extern "C" EQ_Image_rsp* g_0x007958bc;
extern "C" EQ_Image_rsp* g_0x007958f8;
extern "C" EQ_Image_rsp* g_0x007958c0;
extern "C" EQ_Image_rsp* g_0x007958ec;
extern "C" EQ_Image_rsp* g_0x00795900;
extern "C" EQ_Image_rsp* g_0x00795850;
extern "C" EQ_Image_rsp* g_0x00795854;
extern "C" EQ_Image_rsp* g_0x00795858;
extern "C" EQ_Image_rsp* g_0x0079585c;
extern "C" EQ_Image_rsp* g_0x00795860;
extern "C" EQ_Image_rsp* g_0x00795864;
extern "C" EQ_Image_rsp* g_0x00795868;
extern "C" EQ_Image_rsp* g_0x0079586c;
extern "C" EQ_Image_rsp* g_0x00795870;
extern "C" EQ_Image_rsp* g_0x00795874;
extern "C" EQ_Image_rsp* g_0x00795878;

extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);

void EQ_Main::drawSkills()   // 0x004800f5
{
    int slotIndex;
    int spellSlotCounter;
    char gemCls;
    int pg;
    int ph;
    short* pb;
    int sel;
    int eVar;
    short gemNum;
    char textBuffer[64];
    tagRECT sourceRect;
    tagRECT iconRect;

    if (SkillListDrawnTop != SkillListTop) {
        SkillListDrawnTop = SkillListTop;
        NeedsRedraw = 1;
    }
    slotIndex = 0;
    spellSlotCounter = 6;
    do {
        if ((((NeedsFullRedraw != 0) ||
             (
              RectUnderCursor[CurrentScreen][slotIndex + 0x18b] != 0)) ||
             (RectDirty[CurrentScreen][slotIndex + 0x18b] != 0)) &&
            (SkillListTop + slotIndex < SkillListCount)) {
            ((EQ_Image*)(g_0x0079583c))->draw(
                (tagRECT*)(ScreenRects[CurrentScreen][slotIndex + 0x18b]), 1);
        }
        slotIndex = slotIndex + 1;
    } while (--spellSlotCounter != 0);

    gemNum = 0;
    do {
        if ((((NeedsFullRedraw == 0) &&
             (
              RectUnderCursor[CurrentScreen][gemNum + 0x18b] == 0)) &&
             (RectDirty[CurrentScreen][gemNum + 0x18b] == 0)) ||
            ((int)SkillListTop + (int)gemNum >=
             SkillListCount))
            goto next_slot;

        ((EQ_Image*)(g_0x0079583c))->draw(
            (tagRECT*)(ScreenRects[CurrentScreen][gemNum + 0x18b]), 1);
        RectDirty[CurrentScreen][gemNum + 0x18b] = 0;
        if (SkillList[(int)SkillListTop + (int)gemNum] == -1)
            goto next_slot;

        ph = ScreenRects[CurrentScreen][gemNum + 0x18b][1];
        pg = ScreenRects[CurrentScreen][gemNum + 0x18b][0];
        SetRect(&iconRect, pg + 7, ph + 6, pg + 200, ph + 200);

        eVar = (int)SkillListTop;
        sel = SkillList[eVar + (int)gemNum];
        switch (sel) {
        case 100: SetRect(&sourceRect, 0x1ba, 0x88, 0x1f7, 0x9e); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x65: SetRect(&sourceRect, 0x1f8, 0x88, 0x235, 0x9e); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x66: SetRect(&sourceRect, 0x1ba, 0x9e, 0x1f7, 0xb4); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x67: SetRect(&sourceRect, 0x1f8, 0x9e, 0x235, 0xb4); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x68: SetRect(&sourceRect, 0x1ba, 0xb4, 0x1f7, 0xca); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x69: SetRect(&sourceRect, 0x1f8, 0xb4, 0x235, 0xca); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x6a: SetRect(&sourceRect, 0x1ba, 0xca, 0x1f7, 0xe0); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x6b: SetRect(&sourceRect, 0x1f8, 0xca, 0x235, 0xe0); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x6c: SetRect(&sourceRect, 0x1ba, 0xe0, 0x1f7, 0xf6); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x6d: SetRect(&sourceRect, 0x1f8, 0xe0, 0x235, 0xf6); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x6e: SetRect(&sourceRect, 0x236, 0x122, 0x273, 0x138); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x6f: SetRect(&sourceRect, 0x1ba, 0x122, 0x1f7, 0x138); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x70: SetRect(&sourceRect, 0x236, 0x10c, 0x273, 0x122); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x71: SetRect(&sourceRect, 0x1ba, 0xf6, 0x1f7, 0x10c); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x72: SetRect(&sourceRect, 0x1f8, 0xf6, 0x235, 0x10c); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x73: SetRect(&sourceRect, 0x1ba, 0x10c, 0x1f7, 0x122); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x74: SetRect(&sourceRect, 0x1f8, 0x10c, 0x235, 0x122); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x75: SetRect(&sourceRect, 0x236, 0x88, 0x273, 0x9e); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x76: SetRect(&sourceRect, 0x236, 0x9e, 0x273, 0xb4); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x77: SetRect(&sourceRect, 0x236, 0xb4, 0x273, 0xca); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x78: SetRect(&sourceRect, 0x236, 0xca, 0x273, 0xe0); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x79: SetRect(&sourceRect, 0x236, 0xe0, 0x273, 0xf6); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x7a: SetRect(&sourceRect, 0x236, 0xf6, 0x273, 0x10c); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x7b: SetRect(&sourceRect, 0x1f8, 0x122, 0x235, 0x138); drawPartial(g_pMain10->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x3a: SetRect(&sourceRect, 0x218, 0xdc, 0x255, 0xf2); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x39: SetRect(&sourceRect, 0x1d9, 0xdc, 0x216, 0xf2); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x38: SetRect(&sourceRect, 0x218, 0xc6, 0x255, 0xdc); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x3b: SetRect(&sourceRect, 0x1d9, 0xc6, 0x216, 0xdc); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x49: SetRect(&sourceRect, 0x204, 0x1c7, 0x241, 0x1dd); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x37: SetRect(&sourceRect, 0x23b, 0xb0, 0x278, 0xc6); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0: ((EQ_Image*)(g_0x007958b8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 1: ((EQ_Image*)(g_0x007958b0))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 2: ((EQ_Image*)(g_0x007958c4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 3: ((EQ_Image*)(g_0x007958b4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 4: SetRect(&sourceRect, 0x17a, 0x1a2, 0x1b7, 0x1b8); drawPartial(g_pMain3->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 5: SetRect(&sourceRect, 0x17a, 0x1b8, 0x1b7, 0x1ce); drawPartial(g_pMain3->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 6: ((EQ_Image*)(g_0x00795904))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 7: ((EQ_Image*)(g_0x007959c4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 8: ((EQ_Image*)(g_0x007958f4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 9: ((EQ_Image*)(g_0x007958d0))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 10: ((EQ_Image*)(g_0x00795880))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0xb: ((EQ_Image*)(g_0x007958dc))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0xc: ((EQ_Image*)(g_0x007959c8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0xd: ((EQ_Image*)(g_0x007959c0))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0xe: ((EQ_Image*)(g_0x007959bc))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0xf: ((EQ_Image*)(g_0x007958ac))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x10: ((EQ_Image*)(g_0x007958a0))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x11: ((EQ_Image*)(g_0x007959b8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x12: ((EQ_Image*)(g_0x007959b4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x13: ((EQ_Image*)(g_0x0079588c))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x14: ((EQ_Image*)(g_0x00795890))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x15:
            if ((g_pCharInfo != 0) && (g_pCharInfo->Race == RACE_IKSAR) &&
                ((char)g_pCharInfo->Class == CLASS_MONK))
                ((EQ_Image*)(g_0x007982fc))->draw((tagRECT*)((int*)(&iconRect)), 1);
            else
                ((EQ_Image*)(g_0x00795914))->draw((tagRECT*)((int*)(&iconRect)), 1);
            break;
        case 0x16: ((EQ_Image*)(g_0x00795898))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x17: ((EQ_Image*)(g_0x00795910))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x18: ((EQ_Image*)(g_0x0079590c))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x19: ((EQ_Image*)(g_0x007958fc))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x1a: ((EQ_Image*)(g_0x007958d4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x1b: ((EQ_Image*)(g_0x007958d8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x1c: ((EQ_Image*)(g_0x00795908))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x1d: ((EQ_Image*)(g_0x007958f0))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x1e: ((EQ_Image*)(g_0x00795884))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x1f: ((EQ_Image*)(g_0x007958cc))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x20: ((EQ_Image*)(g_0x007958e4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x21: ((EQ_Image*)(g_0x007958a8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x22: ((EQ_Image*)(g_0x00795888))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x23: ((EQ_Image*)(g_0x00795894))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x24: ((EQ_Image*)(g_0x007958c8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x25: ((EQ_Image*)(g_0x007958a4))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x26: ((EQ_Image*)(g_0x0079589c))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x27: ((EQ_Image*)(g_0x007958e0))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x28: ((EQ_Image*)(g_0x007958e8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x29: ((EQ_Image*)(g_0x007958bc))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x2a: ((EQ_Image*)(g_0x007958f8))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x2b:
        case 0x2c:
        case 0x2d:
        case 0x2e:
        case 0x2f: ((EQ_Image*)(g_0x007958c0))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x30: ((EQ_Image*)(g_0x007958ec))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x31: SetRect(&sourceRect, 0x17a, 0x9a, 0x1b7, 0xb0); drawPartial(g_pMain3->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x32: SetRect(&sourceRect, 0x17a, 0xb0, 0x1b7, 0xc6); drawPartial(g_pMain3->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x33: SetRect(&sourceRect, 0x17a, 0xc6, 0x1b7, 0xdc); drawPartial(g_pMain3->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x34: SetRect(&sourceRect, 0x17a, 0xdc, 0x1b7, 0xf2); drawPartial(g_pMain3->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x35: ((EQ_Image*)(g_0x00795900))->draw((tagRECT*)((int*)(&iconRect)), 1); break;
        case 0x36: SetRect(&sourceRect, 0xf0, 0x1b7, 0x12d, 0x1cd); drawPartial(g_pMain3->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x41: SetRect(&sourceRect, 0x23c, 0x16, 0x279, 0x2c); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x40: SetRect(&sourceRect, 0x23c, 0x2c, 0x279, 0x42); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x3f: SetRect(&sourceRect, 0x23c, 0x42, 0x279, 0x58); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x3e: SetRect(&sourceRect, 0x23c, 0x58, 0x279, 0x6e); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x45: SetRect(&sourceRect, 0x23c, 0x6e, 0x279, 0x84); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x3d: SetRect(&sourceRect, 0x23c, 0x84, 0x279, 0x9a); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x3c: SetRect(&sourceRect, 0x23c, 0x9a, 0x279, 0xb0); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x44: SetRect(&sourceRect, 0x204, 0x185, 0x241, 0x19b); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x46: SetRect(&sourceRect, 0x204, 0x19b, 0x241, 0x1b1); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x48: SetRect(&sourceRect, 0x204, 0x1b1, 0x241, 0x1c7); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x43: SetRect(&sourceRect, 0x242, 0x185, 0x27f, 0x19b); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x42: SetRect(&sourceRect, 0x242, 0x19b, 0x27f, 0x1b1); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        case 0x47: SetRect(&sourceRect, 0x242, 0x1b1, 0x27f, 0x1c7); drawPartial(g_pTextIO->OverlayHandle, (int)(&sourceRect), (int)(&iconRect), 1); break; // 0x0046a173
        default: goto after_draw;
        }

    after_draw:
        SetRect(&iconRect, ScreenRects[CurrentScreen][gemNum + 0x18b][0] + 7,
                     ScreenRects[CurrentScreen][gemNum + 0x18b][1] + 0x1f,
                     ScreenRects[CurrentScreen][gemNum + 0x18b][0] + 200,
                     ScreenRects[CurrentScreen][gemNum + 0x18b][1] + 200);
    after_setrect:
        {
            short spellId = SkillList[(int)SkillListTop + (int)gemNum];
            if (spellId > 99) {
                unsigned char lvl = g_pCharInfo->Languages[spellId - 100];
                if (lvl <= 0xa) ((EQ_Image*)(g_0x00795850))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x14) ((EQ_Image*)(g_0x00795854))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x1e) ((EQ_Image*)(g_0x00795858))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x28) ((EQ_Image*)(g_0x0079585c))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x32) ((EQ_Image*)(g_0x00795860))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x3c) ((EQ_Image*)(g_0x00795864))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x46) ((EQ_Image*)(g_0x00795868))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x50) ((EQ_Image*)(g_0x0079586c))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x5a) ((EQ_Image*)(g_0x00795870))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x63) ((EQ_Image*)(g_0x00795874))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (0x64 <= lvl) ((EQ_Image*)(g_0x00795878))->draw((tagRECT*)((int*)(&iconRect)), 1);
            } else {
                short lvl = (g_pCharInfo->Skills)[spellId];
                if (lvl <= 0xa) ((EQ_Image*)(g_0x00795850))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x14) ((EQ_Image*)(g_0x00795854))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x1e) ((EQ_Image*)(g_0x00795858))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x28) ((EQ_Image*)(g_0x0079585c))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x32) ((EQ_Image*)(g_0x00795860))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x3c) ((EQ_Image*)(g_0x00795864))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x46) ((EQ_Image*)(g_0x00795868))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x50) ((EQ_Image*)(g_0x0079586c))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x5a) ((EQ_Image*)(g_0x00795870))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (lvl <= 0x64) ((EQ_Image*)(g_0x00795874))->draw((tagRECT*)((int*)(&iconRect)), 1);
                else if (0x65 <= lvl) ((EQ_Image*)(g_0x00795878))->draw((tagRECT*)((int*)(&iconRect)), 1);
                eVar = (int)gemNum + (int)SkillListTop;
                pb = &SkillList[eVar];
                sel = (int)*pb;
                if ((100 < (g_pCharInfo->Skills)[sel]) &&
                    ((g_pCharInfo->*(unsigned short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)((unsigned char)*pb) != 0)) {   // 0x004b9f08 (re-typed: the caller's unsigned short / unsigned char kept, as Fixed row 419)
                    eVar = (int)gemNum + (int)SkillListTop;
                    sprintf(textBuffer, "%d",  // 0x005c5f6c; 0x005fb348
                                 (g_pCharInfo->Skills)[SkillList[eVar]]);
                    g_pTextO->WriteTextHD(textBuffer, iconRect.left + 0x18, iconRect.top - 7, 10, // 0x0049bf8c
                                               g_FontArial12, 1);   // 0x0063d3ac
                }
            }
        }

    next_slot:
        gemNum = gemNum + 1;
    } while (gemNum < 6);
}
