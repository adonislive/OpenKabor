#include "EQ_Main3.h"
#include "EQ_Main10.h"
#include "EQ_Main7.h"
#include "EQ_TextIO.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQMisc.h"   // g_FontArial14
extern int g_0x0063d3b0; // FontArial14 (value)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x00480e35 EQ_Main_drawSkillsGm
// void EQ_Main::drawSkillsGm()  -- thiscall, no args, ret 0

#include "EQ_TextO.h"
#include "EQ_Overlay.h"
#include "EQ_Main.h"
struct RECT_ { int left; int top; int right; int bottom; };

// SetRect IAT slot (cached into ESI across the loop)
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);

// EQ_Image::draw(rect, color)  0x0044fc9b
struct EQ_Image_t { };

// CharInfo + HasSkill 0x004b9f08
#include "EQ_PC.h"   // the real class

// OptionsWnd display + WriteTextHD 0x0049bf8c

// CostToTrain 0x004ef6c7 (cdecl)
class EQ_PC;
int __cdecl CostToTrain(EQ_PC* character, int isTrainer, float costMultiplier, int skillIndex);   // 0x004ef6c7

// source objects (pointer values); param = *(int*)(obj+4)
#include "SkillManager.h"

// strings

// icons
extern "C" EQ_Image_t* g_0x0079583c;
extern "C" EQ_Image_t* g_0x00795880; extern "C" EQ_Image_t* g_0x00795884;
extern "C" EQ_Image_t* g_0x00795888; extern "C" EQ_Image_t* g_0x0079588c;
extern "C" EQ_Image_t* g_0x00795890; extern "C" EQ_Image_t* g_0x00795894;
extern "C" EQ_Image_t* g_0x00795898; extern "C" EQ_Image_t* g_0x0079589c;
extern "C" EQ_Image_t* g_0x007958a0; extern "C" EQ_Image_t* g_0x007958a4;
extern "C" EQ_Image_t* g_0x007958a8; extern "C" EQ_Image_t* g_0x007958ac;
extern "C" EQ_Image_t* g_0x007958b0; extern "C" EQ_Image_t* g_0x007958b4;
extern "C" EQ_Image_t* g_0x007958b8; extern "C" EQ_Image_t* g_0x007958bc;
extern "C" EQ_Image_t* g_0x007958c0; extern "C" EQ_Image_t* g_0x007958c4;
extern "C" EQ_Image_t* g_0x007958c8; extern "C" EQ_Image_t* g_0x007958cc;
extern "C" EQ_Image_t* g_0x007958d0; extern "C" EQ_Image_t* g_0x007958d4;
extern "C" EQ_Image_t* g_0x007958d8; extern "C" EQ_Image_t* g_0x007958dc;
extern "C" EQ_Image_t* g_0x007958e0; extern "C" EQ_Image_t* g_0x007958e4;
extern "C" EQ_Image_t* g_0x007958e8; extern "C" EQ_Image_t* g_0x007958ec;
extern "C" EQ_Image_t* g_0x007958f0; extern "C" EQ_Image_t* g_0x007958f4;
extern "C" EQ_Image_t* g_0x007958f8; extern "C" EQ_Image_t* g_0x007958fc;
extern "C" EQ_Image_t* g_0x00795900; extern "C" EQ_Image_t* g_0x00795904;
extern "C" EQ_Image_t* g_0x00795908; extern "C" EQ_Image_t* g_0x0079590c;
extern "C" EQ_Image_t* g_0x00795910; extern "C" EQ_Image_t* g_0x00795914;
extern "C" EQ_Image_t* g_0x007959b4; extern "C" EQ_Image_t* g_0x007959b8;
extern "C" EQ_Image_t* g_0x007959bc; extern "C" EQ_Image_t* g_0x007959c0;
extern "C" EQ_Image_t* g_0x007959c4; extern "C" EQ_Image_t* g_0x007959c8;
extern "C" EQ_Image_t* g_0x007982fc;
extern "C" EQ_Image_t* g_0x00795a20; extern "C" EQ_Image_t* g_0x00795a24;
extern "C" EQ_Image_t* g_0x00795a28; extern "C" EQ_Image_t* g_0x00795a2c;
extern "C" EQ_Image_t* g_0x00795a30; extern "C" EQ_Image_t* g_0x00795a34;

void EQ_Main::drawSkillsGm()   // 0x00480e35
{
    struct V_ { int costThousands, costHundreds, costTens, costOnes, costValue, skillIndex; } v;
    int currentIndex, hasSkill;
    short teachSkill;
    unsigned char skillId;
    EQ_Image_t* skillIcon;
    RECT_ costRect, iconRect;
    char textBuffer[128];

    if (GmTeachableDrawnTop != GmTeachableTop) {
        GmTeachableDrawnTop = GmTeachableTop;
        NeedsRedraw = 1;
    }
    currentIndex = 0;
    v.costValue = 5;
    do {
        if (((((NeedsFullRedraw != 0) ||
              (
               RectUnderCursor[CurrentScreen][currentIndex + 3] != 0)) ||
             (RectDirty[CurrentScreen][currentIndex + 3] != 0)) ||
            ((int)SelectedSkillIndex == (int)GmTeachableTop + currentIndex)) &&
           ((int)GmTeachableTop + currentIndex < GmTeachableCount)) {
            ((EQ_Image*)(g_0x0079583c))->draw(
                (tagRECT*)(ScreenRects[CurrentScreen][currentIndex + 3]), 1);
        }
        currentIndex = currentIndex + 1;
        v.costValue = v.costValue - 1;
    } while (v.costValue != 0);

    v.skillIndex = 0;
    do {
        if (NeedsFullRedraw == 0) {
            
            if (((RectUnderCursor[CurrentScreen][(int)(short)v.skillIndex + 3] != 0) ||
                 (RectDirty[CurrentScreen][(int)(short)v.skillIndex + 3] != 0)) ||
                ((int)SelectedSkillIndex == (int)GmTeachableTop + (int)(short)v.skillIndex))
                goto LAB_00480f31;
            goto LAB_00481bba;
        }
LAB_00480f31:
        if ((int)(short)v.skillIndex + (int)GmTeachableTop >= GmTeachableCount)
            goto LAB_00481bba;
        if ((int)SelectedSkillIndex == (int)(short)v.skillIndex + (int)GmTeachableTop) {
            if (SelectedSkillBlink <= 10) {
                ((EQ_Image*)(g_0x00795a20))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3]), 1);
            } else if (SelectedSkillBlink <= 0x14) {
                ((EQ_Image*)(g_0x00795a24))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3]), 1);
            }
            SelectedSkillBlink = SelectedSkillBlink + 1;
            if (0x14 < SelectedSkillBlink)
                SelectedSkillBlink = 0;
        } else {
            ((EQ_Image*)(g_0x0079583c))->draw(
                (tagRECT*)(ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3]), 1);
        }
        RectDirty[CurrentScreen][(int)(short)v.skillIndex + 3] = 0;
        if (GmTeachableSkills[(int)GmTeachableTop + (int)(short)v.skillIndex] == -1)
            goto LAB_00481bba;
        SetRect(&iconRect, ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3][0] + 7,
                     ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3][1] + 6, 0x280, 0x1e0);
        switch (GmTeachableSkills[(int)GmTeachableTop + (int)(short)v.skillIndex]) {
        case 100:
            SetRect(&costRect, 0x1ba, 0x88, 0x1f7, 0x9e);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x65:
            SetRect(&costRect, 0x1f8, 0x88, 0x235, 0x9e);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x66:
            SetRect(&costRect, 0x1ba, 0x9e, 0x1f7, 0xb4);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x67:
            SetRect(&costRect, 0x1f8, 0x9e, 0x235, 0xb4);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x68:
            SetRect(&costRect, 0x1ba, 0xb4, 0x1f7, 0xca);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x69:
            SetRect(&costRect, 0x1f8, 0xb4, 0x235, 0xca);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x6a:
            SetRect(&costRect, 0x1ba, 0xca, 0x1f7, 0xe0);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x6b:
            SetRect(&costRect, 0x1f8, 0xca, 0x235, 0xe0);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x6c:
            SetRect(&costRect, 0x1ba, 0xe0, 0x1f7, 0xf6);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x6d:
            SetRect(&costRect, 0x1f8, 0xe0, 0x235, 0xf6);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x6e:
            SetRect(&costRect, 0x236, 0x122, 0x273, 0x138);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x6f:
            SetRect(&costRect, 0x1ba, 0x122, 0x1f7, 0x138);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x70:
            SetRect(&costRect, 0x236, 0x10c, 0x273, 0x122);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x71:
            SetRect(&costRect, 0x1ba, 0xf6, 0x1f7, 0x10c);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x72:
            SetRect(&costRect, 0x1f8, 0xf6, 0x236, 0x10c);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x73:
            SetRect(&costRect, 0x1ba, 0x10c, 0x1f7, 0x122);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x74:
            SetRect(&costRect, 0x1f8, 0x10c, 0x235, 0x122);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x75:
            SetRect(&costRect, 0x236, 0x88, 0x273, 0x9e);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x76:
            SetRect(&costRect, 0x236, 0x9e, 0x273, 0xb4);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x77:
            SetRect(&costRect, 0x236, 0xb4, 0x273, 0xca);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x78:
            SetRect(&costRect, 0x236, 0xca, 0x273, 0xe0);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x79:
            SetRect(&costRect, 0x236, 0xe0, 0x273, 0xf6);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x7a:
            SetRect(&costRect, 0x236, 0xf6, 0x273, 0x10c);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case 0x7b:
            SetRect(&costRect, 0x1f8, 0x122, 0x235, 0x138);
            drawPartial(g_pMain10->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_RESEARCH:
            SetRect(&costRect, 0x218, 0xdc, 0x255, 0xf2);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_TINKERING:
            SetRect(&costRect, 0x1d9, 0xdc, 0x216, 0xf2);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_MAKE_POISON:
            SetRect(&costRect, 0x218, 0xc6, 0x255, 0xdc);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_ALCHEMY:
            SetRect(&costRect, 0x1d9, 0xc6, 0x216, 0xdc);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_TAUNT:
            SetRect(&costRect, 0x204, 0x1c7, 0x241, 0x1dd);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_FISHING:
            SetRect(&costRect, 0x23c, 0xb0, 0x279, 0xc6);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_1H_BLUNT:    ((EQ_Image*)(g_0x007958b8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_1H_SLASHING:    ((EQ_Image*)(g_0x007958b0))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_2H_BLUNT:    ((EQ_Image*)(g_0x007958c4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_2H_SLASHING:    ((EQ_Image*)(g_0x007958b4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_ABJURATION:
            SetRect(&costRect, 0x17a, 0x1a2, 0x1b7, 0x1b8);
            drawPartial(g_pMain3->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_ALTERATION:
            SetRect(&costRect, 0x17a, 0x1b8, 0x1b7, 0x1ce);
            drawPartial(g_pMain3->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_APPLY_POISON:    ((EQ_Image*)(g_0x00795904))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_ARCHERY:    ((EQ_Image*)(g_0x007959c4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_BACKSTAB:    ((EQ_Image*)(g_0x007958f4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_BIND_WOUND:    ((EQ_Image*)(g_0x007958d0))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_BASH:   ((EQ_Image*)(g_0x00795880))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_BLOCK:  ((EQ_Image*)(g_0x007958dc))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_BRASS_INSTRUMENTS:  ((EQ_Image*)(g_0x007959c8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_CHANNELING:  ((EQ_Image*)(g_0x007959c0))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_CONJURATION:  ((EQ_Image*)(g_0x007959bc))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_DEFENSE:  ((EQ_Image*)(g_0x007958ac))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_DISARM: ((EQ_Image*)(g_0x007958a0))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_DISARM_TRAPS: ((EQ_Image*)(g_0x007959b8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_DIVINATION: ((EQ_Image*)(g_0x007959b4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_DODGE: ((EQ_Image*)(g_0x0079588c))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_DOUBLE_ATTACK: ((EQ_Image*)(g_0x00795890))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_DRAGON_PUNCH:
            if (((g_pCharInfo != 0) && (g_pCharInfo->Race == RACE_IKSAR)) &&
                ((char)g_pCharInfo->Class == CLASS_MONK))
                ((EQ_Image*)(g_0x007982fc))->draw((tagRECT*)(&iconRect.left), 1);
            else
                ((EQ_Image*)(g_0x00795914))->draw((tagRECT*)(&iconRect.left), 1);
            break;
        case SKILL_DUAL_WIELD: ((EQ_Image*)(g_0x00795898))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_EAGLE_STRIKE: ((EQ_Image*)(g_0x00795910))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_EVOCATION: ((EQ_Image*)(g_0x0079590c))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_FEIGN_DEATH: ((EQ_Image*)(g_0x007958fc))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_FLYING_KICK: ((EQ_Image*)(g_0x007958d4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_FORAGE: ((EQ_Image*)(g_0x007958d8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_HAND_TO_HAND: ((EQ_Image*)(g_0x00795908))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_HIDE: ((EQ_Image*)(g_0x007958f0))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_KICK: ((EQ_Image*)(g_0x00795884))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_MEDITATE: ((EQ_Image*)(g_0x007958cc))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_MEND: ((EQ_Image*)(g_0x007958e4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_OFFENSE: ((EQ_Image*)(g_0x007958a8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_PARRY: ((EQ_Image*)(g_0x00795888))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_PICK_LOCK: ((EQ_Image*)(g_0x00795894))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_PIERCING: ((EQ_Image*)(g_0x007958c8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_RIPOSTE: ((EQ_Image*)(g_0x007958a4))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_ROUND_KICK: ((EQ_Image*)(g_0x0079589c))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_SAFE_FALL: ((EQ_Image*)(g_0x007958e0))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_SENSE_HEADING: ((EQ_Image*)(g_0x007958e8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_SINGING: ((EQ_Image*)(g_0x007958bc))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_SNEAK: ((EQ_Image*)(g_0x007958f8))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_SPECIALIZE_ABJURE: case SKILL_SPECIALIZE_ALTERATION: case SKILL_SPECIALIZE_CONJURATION: case SKILL_SPECIALIZE_DIVINATION: case SKILL_SPECIALIZE_EVOCATION:
                   ((EQ_Image*)(g_0x007958c0))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_PICK_POCKETS: ((EQ_Image*)(g_0x007958ec))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_STRINGED_INSTRUMENTS:
            SetRect(&costRect, 0x17a, 0x9a, 0x1b7, 0xb0);
            drawPartial(g_pMain3->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_SWIMMING:
            SetRect(&costRect, 0x17a, 0xb0, 0x1b7, 0xc6);
            drawPartial(g_pMain3->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_THROWING:
            SetRect(&costRect, 0x17a, 0xc6, 0x1b7, 0xdc);
            drawPartial(g_pMain3->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_TIGER_CLAW:
            SetRect(&costRect, 0x17a, 0xdc, 0x1b7, 0xf2);
            drawPartial(g_pMain3->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_TRACKING: ((EQ_Image*)(g_0x00795900))->draw((tagRECT*)(&iconRect.left), 1); break;
        case SKILL_WIND_INSTRUMENTS:
            SetRect(&costRect, 0xf0, 0x1b7, 0x12d, 0x1cd);
            drawPartial(g_pMain3->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_BREWING:
            SetRect(&costRect, 0x23c, 0x16, 0x279, 0x2c);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_FLETCHING:
            SetRect(&costRect, 0x23c, 0x2c, 0x279, 0x42);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_BLACKSMITHING:
            SetRect(&costRect, 0x23c, 0x42, 0x279, 0x58);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_SENSE_TRAPS:
            SetRect(&costRect, 0x23c, 0x58, 0x279, 0x6e);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_POTTERY:
            SetRect(&costRect, 0x23c, 0x6e, 0x279, 0x84);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_TAILORING:
            SetRect(&costRect, 0x23c, 0x84, 0x279, 0x9a);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_BAKING:
            SetRect(&costRect, 0x23c, 0x9a, 0x279, 0xb0);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_JEWELRY_MAKING:
            SetRect(&costRect, 0x204, 0x185, 0x241, 0x19b);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_PERCUSSION_INSTRUMENTS:
            SetRect(&costRect, 0x204, 0x19b, 0x241, 0x1b1);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_BERSERKING:
            SetRect(&costRect, 0x204, 0x1b1, 0x241, 0x1c7);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_BEGGING:
            SetRect(&costRect, 0x242, 0x185, 0x27f, 0x19b);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_ALCOHOL_TOLERANCE:
            SetRect(&costRect, 0x242, 0x19b, 0x27f, 0x1b1);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        case SKILL_INTIMIDATION:
            SetRect(&costRect, 0x242, 0x1b1, 0x27f, 0x1c7);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&costRect), (int)(&iconRect), 1); // 0x0046a173
            break;
        default:
            break;
        }
        SetRect(&iconRect, ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3][0] + 7,
                     ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3][1] + 0x1e, 0x280, 0x1e0);
        SetRect(&costRect, ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3][0] + 0x25,
                     ScreenRects[CurrentScreen][(int)(short)v.skillIndex + 3][1] + 0x1e, 0x280, 0x1e0);
        teachSkill = GmTeachableSkills[(int)GmTeachableTop + (int)(short)v.skillIndex];
        if (teachSkill <= 99) goto LOW_ARM;
        v.costValue = CostToTrain(g_pCharInfo, 1, PriceRate, (int)teachSkill - 100);
GOT_COST:
        if (v.costValue <= 0)
            goto LAB_00481b93;
        v.costThousands = v.costValue / 1000;
        v.costValue = v.costValue % 1000;
        v.costHundreds = v.costValue / 100;
        v.costValue = v.costValue % 100;
        v.costTens = v.costValue / 10;
        v.costOnes = v.costValue % 10;
        if (v.costThousands != 0) {
            ((EQ_Image*)(g_0x00795a28))->draw((tagRECT*)(&iconRect.left), 1);
            sprintf(textBuffer, "%d", v.costThousands);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, iconRect.left + 10, iconRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        } else if (v.costHundreds != 0) {
            ((EQ_Image*)(g_0x00795a2c))->draw((tagRECT*)(&iconRect.left), 1);
            sprintf(textBuffer, "%d", v.costHundreds);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, iconRect.left + 10, iconRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            v.costHundreds = 0;
        } else if (v.costTens == 0) {
            if (v.costOnes != 0) {
                ((EQ_Image*)(g_0x00795a34))->draw((tagRECT*)(&iconRect.left), 1);
                sprintf(textBuffer, "%d", v.costOnes);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(textBuffer, iconRect.left + 10, iconRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                v.costOnes = 0;
            }
        } else {
            ((EQ_Image*)(g_0x00795a30))->draw((tagRECT*)(&iconRect.left), 1);
            sprintf(textBuffer, "%d", v.costTens);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, iconRect.left + 10, iconRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            if (v.costOnes != 0) {
                SetRect(&iconRect, 0x144, 0x1ca, 0x163, 0x1e0);
                drawPartial(g_pMain7->OverlayHandle, (int)(&iconRect), (int)(&costRect), 1); // 0x0046a173
                sprintf(textBuffer, "%d", v.costOnes);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(textBuffer, costRect.left + 10, costRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            }
            if (v.costTens == 0) goto LAB_00481b93;
            goto LAB_00481bba;
        }
        if (v.costHundreds != 0) {
            SetRect(&iconRect, 0x144, 0x19e, 0x163, 0x1b4);
            drawPartial(g_pMain7->OverlayHandle, (int)(&iconRect), (int)(&costRect), 1); // 0x0046a173
            sprintf(textBuffer, "%d", v.costHundreds);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, costRect.left + 10, costRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            if (v.costHundreds == 0) goto LOW_ARM;
        } else if (v.costTens != 0) {
            SetRect(&iconRect, 0x144, 0x1b4, 0x163, 0x1ca);
            drawPartial(g_pMain7->OverlayHandle, (int)(&iconRect), (int)(&costRect), 1); // 0x0046a173
            sprintf(textBuffer, "%d", v.costTens);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, costRect.left + 10, costRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        } else if (v.costOnes != 0) {
            SetRect(&iconRect, 0x144, 0x1ca, 0x163, 0x1e0);
            drawPartial(g_pMain7->OverlayHandle, (int)(&iconRect), (int)(&costRect), 1); // 0x0046a173
            sprintf(textBuffer, "%d", v.costOnes);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(textBuffer, costRect.left + 10, costRect.top + 5, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        }
        goto LAB_00481bba;
LOW_ARM:
        if (g_pCharInfo->Skills[(int)teachSkill] == 0xff) {
            g_pTextO->WriteTextHD("Never Learn", iconRect.left + 1, iconRect.top + 5, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x00601700
            goto LAB_00481bba;
        }
        if (SkillDict[teachSkill]->MinLevel[g_pCharInfo->Class] >
            g_pCharInfo->Level) {
            sprintf(textBuffer, "LEVEL: %d",  // 0x005c5f6c; 0x006016f4
                (int)SkillDict[teachSkill]->MinLevel[g_pCharInfo->Class]);
            g_pTextO->WriteTextHD(textBuffer, iconRect.left + 5, iconRect.top + 5, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            goto LAB_00481bba;
        }
        hasSkill = (g_pCharInfo->*(short (EQ_Character::*)(unsigned char))&EQ_Character::HasSkill)(   // 0x004b9f08 (re-typed: the caller's unsigned char argument kept, as Fixed row 419)
            (unsigned char)GmTeachableSkills[(int)GmTeachableTop + (int)(short)v.skillIndex]);
        if ((short)hasSkill != 0) goto LOW_CALL;
        goto LAB_00481b93;
LOW_CALL:
        v.costValue = CostToTrain(g_pCharInfo, 0, PriceRate,
            (int)GmTeachableSkills[(int)GmTeachableTop + (int)(short)v.skillIndex]);
        goto GOT_COST;
LAB_00481b93:
        g_pTextO->WriteTextHD("No Charge", iconRect.left + 5, iconRect.top + 5, 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x006016e8
LAB_00481bba:
        v.skillIndex = v.skillIndex + 1;
        if ((short)v.skillIndex >= 5)
            return;
    } while (1);
}
