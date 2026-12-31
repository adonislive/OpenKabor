#include "EQ_Main2.h"
#include "EQ_Main3.h"
#include "EQ_TextIO.h"
#include "CDisplay.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
extern "C" short g_0x007d0268;   // g_DoAbilityList[2] (0x007D0268), its own container: see the label at the ability lists below
extern "C" short g_0x007f69f4;   // container of the data around 0x007f69f4
extern "C" short g_0x007d0270;   // g_AbilityList[2] (0x007D0270), its own container: see the label at the ability lists below
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" short g_0x007d0274;   // g_AbilityList[4] (0x007D0274), its own container: see the label at the ability lists below
// 0x0044c2fe EQ_DragItem_draw
// thiscall, this=ESI, void return. Cursor/hotkey draw dispatcher.

#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
#include "EQ_TextO.h"
struct tagRECT { int left, top, right, bottom; };
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc5e / 0x0044fc9b, DrawImage 0x0044fc0c

extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8 (is_right_mouse_look_down, EQMisc.h)
#include "EQ_Main.h"
extern "C" EQ_Image* g_0x0079573c;
extern "C" EQ_Image* g_0x0079735c;
extern "C" EQ_Image* g_0x00795f98;
extern "C" EQ_Image* g_0x00795964;   // ui_rect_container
extern "C" EQ_Image* g_0x00795e2c;
extern "C" EQ_Image* g_0x00795e30;
extern "C" EQ_Image* g_0x00795e34;
extern "C" EQ_Image* g_0x00795e38;
extern "C" EQ_Image* g_0x007957fc;
extern "C" EQ_Image* g_0x00795800;
extern "C" EQ_Image* g_0x00795930;
extern "C" EQ_Image* g_0x00795934;
extern "C" EQ_Image* g_0x00795938;
extern "C" EQ_Image* g_0x0079593c;
extern "C" EQ_Image* g_0x00795940;
extern "C" EQ_Image* g_0x00795944;
extern "C" EQ_Image* g_0x00795654;   // skill_icon_third
extern "C" EQ_Image* g_0x0079564c;   // skill_icon_first
extern "C" EQ_Image* g_0x007955e4;   // ability_icon_normal
class EQ_Image; extern "C" EQ_Image* g_0x0079541c[];   // the image table
#include "SkillManager.h"
extern "C" int*  g_0x00795584;   // _0795584 -> EQ_Image ([0]=data, [+4]=RECT)
extern "C" short g_0x007d0264;   // g_DoAbilityList (EQMisc.h), read as its slot [0]; short, not short[4], on purpose: see the label below
extern "C" short g_0x007d026c;   // g_AbilityList (EQMisc.h), read as its slot [0]; short, not short[6], on purpose: see the label below
extern "C" char  g_0x0062ffe0;   // EmptyStringValue
extern "C" int   g_0x00809448;   // glyph size table
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c (g_RunMode, EQMisc.h)
extern int   g_0x0063d3a8;   // FontArial10
extern int   g_0x0063d3ac;   // FontArial12
extern int   g_0x0063d3b0;   // FontArial14
extern "C" unsigned char g_0x00798734[];   // container of the data around 0x00798734
// Left on purpose (measured): the ability lists g_DoAbilityList (short[4], 0x007D0264) and g_AbilityList (short[6],
// 0x007D026C) are read here one slot per base symbol. Declaring a list as its array, or reading two slots through one symbol
// (g_DoAbilityList[1], or (&g_DoAbilityList)[1] on the short), changes this function's code (+2 to +0x23 bytes; c2 then copies the
// list's first dword to the stack). So the even slots are read through their own 4-byte containers (declared short: g_0x007d0264,
// g_0x007d0268, g_0x007d026c, g_0x007d0270, g_0x007d0274), and the odd slots, which sit at +2 inside those containers, through the
// views below. A view's link name is only its base symbol: the datum declared there is not what it reads (0x007D0260 is
// g_SoundMixAhead, 0x007D0258 g_WaitingForNPC, 0x007D0254 g_WaitingForServerAck, 0x007D0250 / 0x007D024C lie inside OtherHitsOther).
extern "C" struct { char pad[0x6]; short v; } g_0x007d0260;    // .v = g_DoAbilityList[1] (0x007D0266)
extern "C" struct { char pad[0x12]; short v; } g_0x007d0258;   // .v = g_DoAbilityList[3] (0x007D026A)
extern "C" struct { char pad[0x1a]; short v; } g_0x007d0254;   // .v = g_AbilityList[1] (0x007D026E)
extern "C" struct { char pad[0x22]; short v; } g_0x007d0250;   // .v = g_AbilityList[3] (0x007D0272)
extern "C" struct { char pad[0x2a]; short v; } g_0x007d024c;   // .v = g_AbilityList[5] (0x007D0276)
extern "C" unsigned char g_0x007f6868[];   // g_CursorHotButtonType (EQMisc.h)

extern "C" __declspec(dllimport) int __stdcall SetRect(void* rect, int l, int t, int r, int b);  // 0x005e32b0 SetRect
#include "EQMisc.h"


#include "StringTable.h"


#include "EQ_DragItem.h"
void EQ_DragItem::draw()   // 0x0044c2fe
{
    unsigned char moneyType;
    char firstChar;
    int value;
    char* name;
    short iconId;
    short cursorObject;
    short ability;
    short sIdx;
    EQ_Image* iconImage;
    int textY, font, icon, textOffset;
    char buf[64];
    tagRECT rect;
    char* firstText;
    char* secondText;
    short sAcc;
    short sLen;

    if (is_right_mouse_look_down == 0)   // 0x007985ea
        (g_0x0079573c)->draw((tagRECT*)CursorRect, 1);

    (*(char*)((unsigned char*)&g_0x00798734 + 0x1)) = 0;   // 0x00798735, left by address on purpose: only written, never read in our code, so it has no name
    if (g_pEQMain != 0 && g_pEQMain->MerchantOpen != 0)
        return;

    if (g_pDisplay->CursorHasItem == 1) {
        // ---- IsCursorItem ----
        cursorObject = g_pEQMain->CursorObject;
        if (cursorObject <= 1) {
            EQ_Item* item = g_pCharInfo->Inventory[0];
            if (item == 0)
                return;
            iconId = item->IconID;
            if (iconId >= 0x1f4 && iconId <= 0xbba) {
                g_0x0079541c[iconId]->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            } else {
                g_0x00795f98->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            }
            if (g_pEQMain == 0)
                return;
            if (IsStackable(g_pCharInfo->Inventory[0]) == 0)   // 0x004f0bd4
                return;
            SetRect(&rect, DestRect[0] + 0x15, DestRect[1] + 0x1a, DestRect[2], DestRect[3]); // 0x005e32b0
            g_0x00795964->draw((tagRECT*)((int*)&rect), 1);
            {
                EQ_Equipment* it = (EQ_Equipment*)(g_pCharInfo->Inventory[0]);
                value = (int)(unsigned char)it->StackCount;
                value = (value - 1) / (int)(char)it->MaxCharges + 1;
                sprintf(buf, "%d", value);  // 0x005c5f6c; 0x005fb348
            }
            goto L_wtA;
        }
        if (cursorObject < 0x3e8)
            return;
        g_0x0079735c->draw((tagRECT*)DestRect, 1, 0xb4, 1);
        return;
    }

    moneyType = g_pDisplay->CursorMoneyType;   // Unknown0041
    if (moneyType != 0) {
        switch (moneyType) {
        case 2:
            g_0x00795e30->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            sprintf(buf, "%d", g_pCharInfo->CursorGold);  // 0x005c5f6c; 0x005fb348
            goto L_u41a;
        case 3:
            g_0x00795e34->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            sprintf(buf, "%d", g_pCharInfo->CursorSilver);  // 0x005c5f6c; 0x005fb348
            goto L_u41b;
        case 4:
            g_0x00795e38->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            sprintf(buf, "%d", g_pCharInfo->CursorCopper);  // 0x005c5f6c; 0x005fb348
            goto L_u41c;
        case 1:
            g_0x00795e2c->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            sprintf(buf, "%d", g_pCharInfo->CursorPlatinum);  // 0x005c5f6c; 0x005fb348
            goto L_u41d;
        default:
            return;
        }
    }

    if (g_pDisplay->CursorHasHotButton == 0)   // IsCursorHotkey
        return;

    // ---- tempHotkeyType dispatch ----
    if (g_CursorHotButtonType == 1) {   // 0x007f69f2
        value = g_CursorHotButtonIndex;   // 0x007f69f4
        switch (value) {
        case 0:
            g_0x007957fc->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            {
                EQ_Equipment* it = (EQ_Equipment*)(g_pCharInfo->Inventory[13]);
                if (it == 0)
                    return;
                icon = it->IconID;
            }
            goto L_t1c0;
        case 1:
            break;
        default:
            return;
        }
        g_0x00795800->draw((tagRECT*)DestRect, 1, 0xb4, 1);
        {
            EQ_Equipment* it = (EQ_Equipment*)(g_pCharInfo->Inventory[11]);
            if (it == 0)
                return;
            iconImage = (EQ_Image*)g_0x0079541c[it->IconID];
            iconImage->draw((tagRECT*)DestRect, 1, 0xb4, 1);
            if (IsStackable(g_pCharInfo->Inventory[11]) == 0)   // 0x004f0bd4
                return;
            SetRect(&rect, DestRect[0] + 0x15, DestRect[1] + 0x1a, DestRect[2], DestRect[3]); // 0x005e32b0
            g_0x00795964->draw((tagRECT*)((int*)&rect), 1, 0xb4, 1);
            EQ_Equipment* it2 = (EQ_Equipment*)(g_pCharInfo->Inventory[11]);
            value = (int)(unsigned char)it2->StackCount;
            value = (value - 1) / (int)(char)it2->MaxCharges + 1;
            sprintf(buf, "%d", value);  // 0x005c5f6c; 0x005fb348
        }
        goto L_wtA2;
    }
    if (0) {
L_t6sp:
        g_pTextO->WriteTextHD(buf, DestRect[0] + 0x21, DestRect[1] + 0x25, 0xa, g_FontArial10, 1); // 0x0063d3a8; 0x0049bf8c
        return;
L_t3c1:
        g_0x00795934->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
L_t3c2:
        g_0x00795938->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
L_t3c3:
        g_0x0079593c->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
L_t3c4:
        g_0x00795940->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
L_t3c5:
        g_0x00795944->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
L_wtA:
        g_pTextO->WriteTextHD(buf, DestRect[0] + 0x1a, DestRect[1] + 0x1f, 0xa, g_FontArial10, 1); // 0x0063d3a8; 0x0049bf8c
        return;
L_wtA2:
        g_pTextO->WriteTextHD(buf, DestRect[0] + 0x1a, DestRect[1] + 0x1f, 0xa, g_FontArial10, 1); // 0x0063d3a8; 0x0049bf8c
        return;
    }

    if (g_CursorHotButtonType == 2) {   // 0x007f69f2
        value = g_CursorHotButtonIndex;   // 0x007f69f4
        switch (value) {
        case 0:
            ability = g_DoAbilityList;   // [0] (the label at the ability lists says why it is declared short)
            if (ability != -1)
                goto L_c87b;
            goto L_t2c0;
        case 2:
            ability = g_0x007d0268;   // g_DoAbilityList[2]
            if (ability != -1)
                goto L_c87b;
            goto L_t2c2;
        case 3:
            ability = g_0x007d0258.v;   // g_DoAbilityList[3]
            if (ability != -1)
                goto L_c87b;
            goto L_t2c3;
        case 1:
            ability = g_0x007d0260.v;   // g_DoAbilityList[1]
            if (ability != -1)
                goto L_c87b;
            goto L_t2c1;
        default:
            return;
        }
    }

    if (g_CursorHotButtonType == 3) {   // 0x007f69f2
        value = g_CursorHotButtonIndex;   // 0x007f69f4
        switch (value) {
        case 0:
            ability = g_AbilityList;   // [0] (the label at the ability lists says why it is declared short)
            if (ability == -1) {
                g_0x00795930->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
            }
            goto L_c87b;
        case 1:
            ability = g_0x007d0254.v;   // g_AbilityList[1]
            if (ability != -1) goto L_c87b;
            goto L_t3c1;
        case 2:
            ability = g_0x007d0270;   // g_AbilityList[2]
            if (ability != -1) goto L_c87b;
            goto L_t3c2;
        case 3:
            ability = g_0x007d0250.v;   // g_AbilityList[3]
            if (ability != -1) goto L_c87b;
            goto L_t3c3;
        case 4:
            ability = g_0x007d0274;   // g_AbilityList[4]
            if (ability != -1) goto L_c87b;
            goto L_t3c4;
        case 5:
            ability = g_0x007d024c.v;   // g_AbilityList[5]
            if (ability != -1) goto L_c87b;
            goto L_t3c5;
        default:
            return;
        }
    }

    if (g_CursorHotButtonType == 4) {   // 0x007f69f2
        *g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((char*)g_0x00795584 + 4, 0x223, 0x30, 0x24b, 0x58); // 0x005e32b0
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect, 1, 0xb4, 1);
        value = g_CursorHotButtonIndex;   // 0x007f69f4
        if (value >= 0x78) {
            sIdx = (short)(value - 0x78);
            firstText = &g_0x0062ffe0;
            {
                int u = g_pAltAdvManager->Abilities[sIdx]->ShortLabel1Id;
                if (u > 0)
                    firstText = g_pStringTable->getString(u, 0); // 0x007f9490; 0x00550efe
            }
            secondText = &g_0x0062ffe0;
            {
                int u = g_pAltAdvManager->Abilities[sIdx]->ShortLabel2Id;
                if (u > 0)
                    secondText = g_pStringTable->getString(u, 0); // 0x007f9490; 0x00550efe
            }
            if (*firstText != 0 && *secondText != 0 && *secondText != ' ') {
                textOffset = 0x28 - CtPixelWidth12(firstText);
                textOffset = textOffset / 2;
                g_pTextO->WriteTextHD(firstText, textOffset + DestRect[0], DestRect[1] + 9, 0x14, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
                textOffset = 0x28 - CtPixelWidth12(secondText);
                textOffset = textOffset / 2;
                goto L_aa2;
            }
            textOffset = 0x28 - CtPixelWidth12(firstText);
            textOffset = textOffset / 2;
            goto L_aa3;
        }
        {
            int idx = value % 0xc + (value / 0xc) * 0xc;   // the social
            sLen = (short)strlen(g_Socials[idx].Name);  // 0x005c69d0
            sAcc = 0;
            if (sLen > 0) {
                name = g_Socials[g_CursorHotButtonIndex % 0xc + (g_CursorHotButtonIndex / 0xc) * 0xc].Name;   // 0x007f69f4
                int cnt = sLen;
                do {
                    firstChar = *name;
                    if (firstChar > 0)
                        sAcc += (short)((int*)g_0x00809448)[firstChar];
                    name++;
                    cnt--;
                } while (cnt != 0);
            }
            sAcc >>= 1;
            if (sAcc > 0x11)
                sAcc = 0x11;
            value = g_CursorHotButtonIndex % 0xc + (g_CursorHotButtonIndex / 0xc) * 0xc;   // the social   // was g_0x007f69f4
            name = g_Socials[value].Name;
            ability = g_Socials[value].Color;
            textY = DestRect[1] + 0xf;
            font = g_FontArial12;   // 0x0063d3ac
            value = (DestRect[0] - (int)sAcc) + 0x14;
            g_pTextO->WriteTextHD(name, value, textY, ability, font, 1); // 0x0049bf8c
            return;
        }
    }

    if (g_CursorHotButtonType == 5) {   // 0x007f69f2
        switch (g_CursorHotButtonIndex) {   // 0x007f69f4
        case 1:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x117, 9,    0x146, 0x38);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 2:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x1aa, 9,    0x1d9, 0x38);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 3:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x179, 9,    0x1a8, 0x38);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 4:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x1db, 9,    0x20a, 0x38);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 5:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x148, 9,    0x177, 0x38);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 6:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x117, 0x8d, 0x146, 0xbc);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 7:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x179, 0x4b, 0x1a8, 0x7a);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 8:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x179, 0x8d, 0x1a8, 0xbc);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 9:    *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x148, 0x4b, 0x177, 0x7a);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 10:   *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x1db, 0x4b, 0x209, 0x7a);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0xb:  *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x179, 0xcf, 0x1a8, 0xfe);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0xc:  *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x1aa, 0x4b, 0x1d9, 0x7a);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0xd:  *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x117, 0xcf, 0x146, 0xfe);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0xe:  *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x148, 0xcf, 0x177, 0xfe);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0xf:  *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x117, 0x4b, 0x146, 0x7a);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x10: *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x20c, 0x4b, 0x23b, 0x7a);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x11: *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x148, 0x8d, 0x177, 0xbc);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x12: *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x1db, 0x8d, 0x20a, 0xbc);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x13: *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x20c, 0x8d, 0x23b, 0xbc);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x14: *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x1aa, 0x8d, 0x1d9, 0xbc);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x15: *g_0x00795584 = g_pTextIO->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x1aa, 0xcf, 0x1d9, 0xfe);  ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x16: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x85,  0xfe,  0xb4,  0x12d); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x17: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x85,  0x12f, 0xb4,  0x15e); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x18: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x85,  0x160, 0xb4,  0x18f); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x19: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0x85,  0x191, 0xb4,  0x1c0); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x1a: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0xb6,  0xfe,  0xe4,  0x12d); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x1b: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0xb6,  0x12f, 0xe5,  0x15e); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x1c: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0xb6,  0x160, 0xe5,  0x18f); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        case 0x1d: *g_0x00795584 = g_pMain3->OverlayHandle; SetRect((char*)g_0x00795584+4, 0xb6,  0x191, 0xe5,  0x1c0); ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); break; // 0x005e32b0
        default: break;
        }
        // item tail (0x0044cf58)
        {
            EQ_Equipment* it = (EQ_Equipment*)(g_pCharInfo->Inventory[g_CursorHotButtonIndex]);   // 0x007f69f4
            if (it == 0)
                return;
            SetRect(&rect, DestRect[0] + 3, DestRect[1] + 3, DestRect[2], DestRect[3]); // 0x005e32b0
            EQ_Equipment* it2 = (EQ_Equipment*)(g_pCharInfo->Inventory[g_CursorHotButtonIndex]);   // 0x007f69f4
            g_0x0079541c[it2->IconID]->draw((tagRECT*)((int*)&rect), 1, 0xb4, 1);
            if (IsStackable(g_pCharInfo->Inventory[g_CursorHotButtonIndex]) == 0)   // 0x007f69f4; 0x004f0bd4
                return;
            SetRect(&rect, DestRect[0] + 0x1c, DestRect[1] + 0x20, DestRect[2], DestRect[3]); // 0x005e32b0
            g_0x00795964->draw((tagRECT*)((int*)&rect), 1, 0xb4, 1);
            EQ_Equipment* it3 = (EQ_Equipment*)(g_pCharInfo->Inventory[g_CursorHotButtonIndex]);   // 0x007f69f4
            value = (int)(unsigned char)it3->StackCount;
            value = (value - 1) / (int)(char)it3->MaxCharges + 1;
            sprintf(buf, "%d", value);  // 0x005c5f6c; 0x005fb348
        }
        goto L_t6sp;
    }

    if (g_CursorHotButtonType == 6) {   // 0x007f69f2
        switch (g_CursorHotButtonIndex) {   // 0x007f69f4
        case 0:
            goto L_t6c0;
        case 1:
            if (g_InvitePending != 0) {   // 0x007f6afa
                *g_0x00795584 = g_pMain2->OverlayHandle;
                SetRect((char*)g_0x00795584+4, 0x93, 0x190, 0xbb, 0x1b8); // 0x005e32b0
                ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
            }
            *g_0x00795584 = g_pTextIO->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0x1d, 0x50, 0x45, 0x78); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 2:
            *g_0x00795584 = g_pMain2->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0x93, 0xc8, 0xbb, 0xf0); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 3:
            *g_0x00795584 = g_pMain2->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0x93, 0xf0, 0xbb, 0x118); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 4:
            if (g_pControlledPlayer->StandingState == 0x6e) {
                *g_0x00795584 = g_pMain2->OverlayHandle;
                goto L_t6c4a;
            } else {
                *g_0x00795584 = g_pMain2->OverlayHandle;
                SetRect((char*)g_0x00795584+4, 0x93, 0x140, 0xbb, 0x168); // 0x005e32b0
            }
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 5:
            if (g_RunMode != 0) {   // 0x0079856d
                *g_0x00795584 = g_pMain2->OverlayHandle;
                SetRect((char*)g_0x00795584+4, 0x79, 0x50, 0xa1, 0x78); // 0x005e32b0
            } else {
                *g_0x00795584 = g_pMain2->OverlayHandle;
                SetRect((char*)g_0x00795584+4, 0x93, 0x1b8, 0xbb, 0x1e0); // 0x005e32b0
            }
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        if (0) {
L_t6c4a:
            SetRect((char*)g_0x00795584+4, 0x93, 0xa0, 0xbb, 0xc8); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        }
        case 6:
            *g_0x00795584 = g_pTextIO->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0x6d, 0x28, 0x95, 0x50); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 7:
            *g_0x00795584 = g_pTextIO->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0x6d, 0x50, 0x95, 0x78); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 8:
            *g_0x00795584 = g_pTextIO->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0xbd, 0, 0xe5, 0x28); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 9:
            *g_0x00795584 = g_pTextIO->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0xbd, 0x28, 0xe5, 0x50); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 10:
            *g_0x00795584 = g_pTextIO->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0xbd, 0x50, 0xe5, 0x78); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        case 0xb:
            *g_0x00795584 = g_pTextIO->OverlayHandle;
            SetRect((char*)g_0x00795584+4, 0xbd, 0x78, 0xe5, 0xa0); // 0x005e32b0
            ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
        default:
            return;
        }
    }

    if (0) {
L_t2c2:
        *g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((char*)g_0x00795584+4, 8, 0x109, 0x30, 0x131); // 0x005e32b0
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
L_t2c0:
        *g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((char*)g_0x00795584+4, 8, 0xd8, 0x30, 0x100); // 0x005e32b0
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
L_t2c1:
        *g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((char*)g_0x00795584+4, 0x39, 0xd8, 0x61, 0x100); // 0x005e32b0
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
L_t2c3:
        *g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((char*)g_0x00795584+4, 0x39, 0x109, 0x61, 0x131); // 0x005e32b0
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
    }

    if (g_CursorHotButtonType == 7) {   // 0x007f69f2
        *g_0x00795584 = g_pEQMain->OverlayHandle;
        SetRect((char*)g_0x00795584 + 4, 0x51, 0x2d, 0x78, 0x54); // 0x005e32b0
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect, 1, 0xb4, 1);
        if (g_pCharInfo->MemorizedSpell[g_CursorHotButtonIndex] == -1)   // 0x007f69f4
            return;
        SetRect(&rect, DestRect[0] + 7, DestRect[1] + 9, 0x280, 0x1e0); // 0x005e32b0
        value = (int)g_pCharInfo->MemorizedSpell[g_CursorHotButtonIndex];   // 0x007f69f4
        EQ_Spell* spell;
        if (value < 0 || value >= 0xfa0)
            spell = g_pSpellManager->DefaultSpell;
        else
            spell = g_pSpellManager->Spells[value];
        DrawImage((tagRECT*)((int*)&rect), (int)spell->GemIcon);
        return;
    }
    return;

L_c87b:
    if (ability > 0x64) {
        switch (ability) {
        case 0x69:
            g_0x00795654->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
        case 0x6b:
            g_0x0079564c->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
        case 0x6f:
            g_0x007955e4->draw((tagRECT*)DestRect, 1, 0xb4, 1); return;
        default:
            return;
        }
    }
    icon = SkillDict[ability]->ImageIndex;
    g_0x0079541c[icon]->draw((tagRECT*)DestRect, 1, 0xb4, 1);
    return;

    if (0) {
L_t1c0:
        g_0x0079541c[icon]->draw((tagRECT*)DestRect, 1, 0xb4, 1);
        return;
L_t6c0:
        *g_0x00795584 = g_pMain2->OverlayHandle;
        SetRect((char*)g_0x00795584+4, 0x79, 0x78, 0xa1, 0xa0); // 0x005e32b0
        ((EQ_Image*)g_0x00795584)->draw((tagRECT*)DestRect,1,0xb4,1); return;
    }

L_ca5e:
    g_pTextO->WriteTextHD(name, value, textY, ability, font, 1); // 0x0049bf8c
    return;

    if (0) {
L_u41b:
        g_pTextO->WriteTextHD(buf, DestRect[0] + 0xa, DestRect[1] + 0xa, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        return;
L_u41c:
        g_pTextO->WriteTextHD(buf, DestRect[0] + 0xa, DestRect[1] + 0xa, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        return;
L_u41d:
        g_pTextO->WriteTextHD(buf, DestRect[0] + 0xa, DestRect[1] + 0xa, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        return;
L_u41a:
        g_pTextO->WriteTextHD(buf, DestRect[0] + 0xa, DestRect[1] + 0xa, 0, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        return;
L_aa2:
        g_pTextO->WriteTextHD(secondText, textOffset + DestRect[0], DestRect[1] + 0x13, 0x14, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
        return;
L_aa3:
        g_pTextO->WriteTextHD(firstText, textOffset + DestRect[0], DestRect[1] + 0xe, 0x14, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
        return;
    }

L_end:
    return;
}
