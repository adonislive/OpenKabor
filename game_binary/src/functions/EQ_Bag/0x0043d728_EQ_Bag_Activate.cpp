#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EqSoundManager.h"
#include "EQ_Item.h"
#include "EQ_Container.h"
// 0x0043d728 EQ_Bag_Activate
// Mac (__ZN6EQ_Bag8ActivateEi) and PPC (Activate__6EQ_BagFi) name it; ours was InitializeBagInterface. The class's own
// virtual (slot 5; it hides EQ_Overlay::Activate() 0x0046a4ef inside EQ_Bag, as Mac's does): it rebuilds the bag's buttons and places
// the bag; the argument becomes BagIndex, the saved-position index (-1 for none). Callers: EQ_Main::ProcessButton
// 0x00471a6a and 0x00476f70, EQ_Main::doHotButtonRightClick 0x00495404, and 0x004e38da.

#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Overlay.h"
struct BagInitPos { short x; short pad0; short y; short pad1; };
extern "C" BagInitPos g_0x0063aeb0[];

#include "EQ_Main.h"
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);  // 0x005e32b0 SetRect




#pragma optimize("y", on)
#include "EQ_Bag.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
void EQ_Bag::Activate(int bagTypeId)   // 0x0043d728
{
    DelButtons(); // 0x0046a4a6
    Buttons = 0;
    IsMoving = 0;
    BlinkToggle = 0;
    PressedButton = -1;
    if (Container == 0)
        return;

    BagIndex = bagTypeId;
    short bagY, bagX;
    if (bagTypeId < 0 || bagTypeId > 0xf) {
        BagIndex = -1;
        bagX = 0x118;
        bagY = 10;
        if (this == g_pBag1)
            bagX = 400;
    } else {
        bagX = g_0x0063aeb0[bagTypeId].x;
        bagY = g_0x0063aeb0[bagTypeId].y;
    }

    if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
        g_pHSlider2->Deactivate();
    if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
        g_pHSlider->Cancelled = 1;
        g_pHSlider->Deactivate();
    }

    int soundId = 0x91;
    EQ_Container* cont = Container;
    unsigned char type = cont->Combine;
    if (type >= 6 &&
        (type <= 7 || type == 0xa || type == 0xf ||
         (type > 0x11 && (type <= 0x14 || type == 0x16))))
        soundId = 0x86;
    g_pEqSoundManager->WavePlay(soundId, 0); // 0x004d518b

    cont = Container;
    unsigned char capacity = cont->Capacity;
    unsigned short slotsPerRow = (unsigned short)(capacity >> 1);
    Width = 0x76;
    unsigned char type2 = cont->Combine;
    if (type2 < 9 || type2 == 0x33)
        Height = (short)(slotsPerRow * 0x30 + 0x76);
    else
        Height = (short)(slotsPerRow * 0x30 + 0x94);

    if ((int)bagX > g_mouse_screen_res_x - 0x77)
        bagX = (short)(g_mouse_screen_res_x - 0x77);
    if (bagX < 0)
        bagX = 0;
    short height = Height;
    if ((int)bagY > g_mouse_screen_res_y - (int)height - 1)
        bagY = (short)(g_mouse_screen_res_y - (int)height - 1);
    if (bagY < 0)
        bagY = 0;

    SetRect(DestRect, (int)bagX, (int)bagY, (int)bagX + 0x76, (int)height + (int)bagY); // 0x005e32b0
    SetRect(SlotRects[0], (DestRect[0]) + 0xb, DestRect[1] + 0x58, (DestRect[0]) + 0x39, DestRect[1] + 0x86); // 0x005e32b0
    SetRect(SlotRects[1], (DestRect[0]) + 0x3c, DestRect[1] + 0x58, (DestRect[0]) + 0x6a, DestRect[1] + 0x86); // 0x005e32b0
    SetRect(SlotRects[2], (DestRect[0]) + 0xb, DestRect[1] + 0x88, (DestRect[0]) + 0x39, DestRect[1] + 0xb6); // 0x005e32b0
    SetRect(SlotRects[3], (DestRect[0]) + 0x3c, DestRect[1] + 0x88, (DestRect[0]) + 0x6a, DestRect[1] + 0xb6); // 0x005e32b0
    SetRect(SlotRects[4], (DestRect[0]) + 0xb, DestRect[1] + 0xb8, (DestRect[0]) + 0x39, DestRect[1] + 0xe6); // 0x005e32b0
    SetRect(SlotRects[5], (DestRect[0]) + 0x3c, DestRect[1] + 0xb8, (DestRect[0]) + 0x6a, DestRect[1] + 0xe6); // 0x005e32b0
    SetRect(SlotRects[6], (DestRect[0]) + 0xb, DestRect[1] + 0xe8, (DestRect[0]) + 0x39, DestRect[1] + 0x116); // 0x005e32b0
    SetRect(SlotRects[7], (DestRect[0]) + 0x3c, DestRect[1] + 0xe8, (DestRect[0]) + 0x6a, DestRect[1] + 0x116); // 0x005e32b0
    SetRect(SlotRects[8], (DestRect[0]) + 0xb, DestRect[1] + 0x118, (DestRect[0]) + 0x39, DestRect[1] + 0x146); // 0x005e32b0
    SetRect(SlotRects[9], (DestRect[0]) + 0x3c, DestRect[1] + 0x118, (DestRect[0]) + 0x6a, DestRect[1] + 0x146); // 0x005e32b0

    short i;
    for (i = 0; i < (short)(unsigned short)Container->Capacity; i++) {
        AddButton(i, SlotRects[i], -1, -1, 0, 0); // 0x0046a401
    }

    EQ_Container* container = Container;
    if (container->Combine < 9 || container->Combine == 0x33) {
        int top = DestRect[1];
        int d = (container->Capacity * 0x30) / 2;
        SetRect(DoneRect, (DestRect[0]) + 0x24, top + d + 0x5a, (DestRect[0]) + 0x52, top + d + 0x6b); // 0x005e32b0
    } else {
        int top = DestRect[1];
        int d = (container->Capacity * 0x30) / 2;
        SetRect(DoneRect, (DestRect[0]) + 0x24, top + d + 0x78, (DestRect[0]) + 0x52, top + d + 0x89); // 0x005e32b0
        int top2 = DestRect[1];
        int d2 = (Container->Capacity * 0x30) / 2;
        SetRect(CombineRect, (DestRect[0]) + 0x14, top2 + d2 + 0x5c, (DestRect[0]) + 0x61, top2 + d2 + 0x6d); // 0x005e32b0
    }

    short z = 0;
    AddButton(0xa, DoneRect, -1, -1, z, z); // 0x0046a401
    unsigned char ft = Container->Combine;
    if (ft >= 9 && ft != 0x33)
        AddButton(0xb, CombineRect, -1, -1, z, z); // 0x0046a401
    AddButton(0xc, DestRect, -1, -1, z, z); // 0x0046a401

    Active = 1;
    EQ_Container* dest = g_pEQMain->WorldContainer;   // the world container: named after its Combine type
    if (dest == 0)
        return;
    if (dest == Container) {
        switch (Container->Combine) {
        case 0:    strcpy(dest->Name, "Small Bag"); break;  // 0x005c63c0; 0x005fcad0
        case 1:    strcpy(dest->Name, "Large Bag"); break;  // 0x005c63c0; 0x005fcac4
        case 2:    strcpy(dest->Name, "Quiver"); break;  // 0x005c63c0; 0x005fcabc
        case 3:    strcpy(dest->Name, "Belt Pouch"); break;  // 0x005c63c0; 0x005fcab0
        case 4:    strcpy(dest->Name, "Wrist Pouch"); break;  // 0x005c63c0; 0x005fcaa4
        case 5:    strcpy(dest->Name, "Back Pack"); break;  // 0x005c63c0; 0x005fca98
        case 6:    strcpy(dest->Name, "Small Chest"); break;  // 0x005c63c0; 0x005fca8c
        case 7:    strcpy(dest->Name, "Large Chest"); break;  // 0x005c63c0; 0x005fca80
        case 9:    strcpy(dest->Name, "Medicine Bag"); break;  // 0x005c63c0; 0x005fca70
        case 0xa:  strcpy(dest->Name, "Tool Box"); break;  // 0x005c63c0; 0x005fca64
        case 0xb:  strcpy(dest->Name, "Lexicon"); break;  // 0x005c63c0; 0x005fca5c
        case 0xc:  strcpy(dest->Name, "Mortar"); break;  // 0x005c63c0; 0x005fca54
        case 0xd:  strcpy(dest->Name, "Self Dusting"); break;  // 0x005c63c0; 0x005fca44
        case 0xe:  strcpy(dest->Name, "Mixing Bowl"); break;  // 0x005c63c0; 0x005fca38
        case 0xf:  strcpy(dest->Name, "Oven"); break;  // 0x005c63c0; 0x005fca30
        case 0x10: strcpy(dest->Name, "Sewing Kit"); break;  // 0x005c63c0; 0x005fca24
        case 0x11: strcpy(dest->Name, "Forge"); break;  // 0x005c63c0; 0x005fca1c
        case 0x12: strcpy(dest->Name, "Fletching Kit"); break;  // 0x005c63c0; 0x005fca0c
        case 0x13: strcpy(dest->Name, "Brew Barrel"); break;  // 0x005c63c0; 0x005fca00
        case 0x14: strcpy(dest->Name, "Jeweler's Kit"); break;  // 0x005c63c0; 0x005fc9f0
        case 0x15: strcpy(dest->Name, "Pottery Wheel"); break;  // 0x005c63c0; 0x005fc9e0
        case 0x16: strcpy(dest->Name, "Kiln"); break;  // 0x005c63c0; 0x005fc9d8
        case 0x17: strcpy(dest->Name, "Keymaker"); break;  // 0x005c63c0; 0x005fc9cc
        case 0x18: strcpy(dest->Name, "Wizard's Lexicon"); break;  // 0x005c63c0; 0x005fc9b8
        case 0x19: strcpy(dest->Name, "Mage's Lexicon"); break;  // 0x005c63c0; 0x005fc9a8
        case 0x1a: strcpy(dest->Name, "Necromancer's Lexicon"); break;  // 0x005c63c0; 0x005fc990
        case 0x1b: strcpy(dest->Name, "Enchanter's Lexicon"); break;  // 0x005c63c0; 0x005fc97c
        case 0x1e: strcpy(dest->Name, "Always Works"); break;  // 0x005c63c0; 0x005fc96c
        case 0x1f: strcpy(dest->Name, "Koada`Dal Forge"); break;  // 0x005c63c0; 0x005fc95c
        case 0x20: strcpy(dest->Name, "Teir`Dal Forge"); break;  // 0x005c63c0; 0x005fc94c
        case 0x21: strcpy(dest->Name, "Oggok Forge"); break;  // 0x005c63c0; 0x005fc940
        case 0x22: strcpy(dest->Name, "Stormguard Forge"); break;  // 0x005c63c0; 0x005fc92c
        case 0x23: strcpy(dest->Name, "Ak`anon Forge"); break;  // 0x005c63c0; 0x005fc91c
        case 0x24: strcpy(dest->Name, "Northman Forge"); break;  // 0x005c63c0; 0x005fc90c
        case 0x26: strcpy(dest->Name, "Cabilis Forge"); break;  // 0x005c63c0; 0x005fc8fc
        case 0x27: strcpy(dest->Name, "Freeport Forge"); break;  // 0x005c63c0; 0x005fc8ec
        case 0x28: strcpy(dest->Name, "Royal Qeynos Forge"); break;  // 0x005c63c0; 0x005fc8d8
        case 0x2d: strcpy(dest->Name, "Iksar Pottery Wheel"); break;  // 0x005c63c0; 0x005fc8c4
        case 0x2a: strcpy(dest->Name, "Erud Tailoring Kit"); break;  // 0x005c63c0; 0x005fc8b0
        case 0x29: strcpy(dest->Name, "Halfling Tailoring Kit"); break;  // 0x005c63c0; 0x005fc898
        case 0x2b: strcpy(dest->Name, "Fier`Dal Tailoring Kit"); break;  // 0x005c63c0; 0x005fc880
        case 0x2c: strcpy(dest->Name, "Fier`Dal Fletching Kit"); break;  // 0x005c63c0; 0x005fc868
        case 0x2e: strcpy(dest->Name, "Tackle Box"); break;  // 0x005c63c0; 0x005fc85c
        case 0x2f: strcpy(dest->Name, "Grobb Forge"); break;  // 0x005c63c0; 0x005fc850
        case 0x31: strcpy(dest->Name, "Vale Forge"); break;  // 0x005c63c0; 0x005fc844
        case 0x30: strcpy(dest->Name, "Fier`Dal Forge"); break;  // 0x005c63c0; 0x005fc834
        case 0x32: strcpy(dest->Name, "Erud Forge"); break;  // 0x005c63c0; 0x005fc828
        }
    }
}
