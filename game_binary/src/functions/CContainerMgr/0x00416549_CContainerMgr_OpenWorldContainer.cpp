#include <string.h>  // strcpy (the real C runtime header)

// 0x00416549 CContainerMgr_OpenWorldContainer
// Restructure: call strcpy inside each case so c2.dll tail-merges (PUSH dst+CALL+cleanup),
// leaving each case with just (PUSH src; JMP merge).



#include "EQ_Container.h"


#include "CContainerMgr.h"
class EQ_Container;
class EQ_Container;
void CContainerMgr::OpenWorldContainer(EQ_Container* container, int itemId)   // 0x00416549
{
    EQ_Container* old = WorldContainer;
    if (old != 0) {
        CloseEQContainer(old); // 0x00416927
        ClearWorldContainerItems(); // 0x0041687c
        EQ_Container* old2 = WorldContainer;
        if (old2 != 0) {
            old2->~EQ_Container();   // ~EQ_Container 0x004cd789
            ::operator delete(old2);  // 0x005c63b3
        }
        WorldContainer = 0;
        WorldContainerItemId = 0;
    }
    WorldContainer = container;
    WorldContainerItemId = itemId;
    if (container != 0) {
        switch (container->Combine) {
        case 0:    strcpy(container->Name, "Small Bag"); break;  // 0x005c63c0; 0x005fcad0
        case 1:    strcpy(container->Name, "Large Bag"); break;  // 0x005c63c0; 0x005fcac4
        case 2:    strcpy(container->Name, "Quiver"); break;  // 0x005c63c0; 0x005fcabc
        case 3:    strcpy(container->Name, "Belt Pouch"); break;  // 0x005c63c0; 0x005fcab0
        case 4:    strcpy(container->Name, "Wrist Pouch"); break;  // 0x005c63c0; 0x005fcaa4
        case 5:    strcpy(container->Name, "Back Pack"); break;  // 0x005c63c0; 0x005fca98
        case 6:    strcpy(container->Name, "Small Chest"); break;  // 0x005c63c0; 0x005fca8c
        case 7:    strcpy(container->Name, "Large Chest"); break;  // 0x005c63c0; 0x005fca80
        case 9:    strcpy(container->Name, "Medicine Bag"); break;  // 0x005c63c0; 0x005fca70
        case 0xa:  strcpy(container->Name, "Tool Box"); break;  // 0x005c63c0; 0x005fca64
        case 0xb:  strcpy(container->Name, "Lexicon"); break;  // 0x005c63c0; 0x005fca5c
        case 0xc:  strcpy(container->Name, "Mortar"); break;  // 0x005c63c0; 0x005fca54
        case 0xd:  strcpy(container->Name, "Self Dusting"); break;  // 0x005c63c0; 0x005fca44
        case 0xe:  strcpy(container->Name, "Mixing Bowl"); break;  // 0x005c63c0; 0x005fca38
        case 0xf:  strcpy(container->Name, "Oven"); break;  // 0x005c63c0; 0x005fca30
        case 0x10: strcpy(container->Name, "Sewing Kit"); break;  // 0x005c63c0; 0x005fca24
        case 0x11: strcpy(container->Name, "Forge"); break;  // 0x005c63c0; 0x005fca1c
        case 0x12: strcpy(container->Name, "Fletching Kit"); break;  // 0x005c63c0; 0x005fca0c
        case 0x13: strcpy(container->Name, "Brew Barrel"); break;  // 0x005c63c0; 0x005fca00
        case 0x14: strcpy(container->Name, "Jeweler's Kit"); break;  // 0x005c63c0; 0x005fc9f0
        case 0x15: strcpy(container->Name, "Pottery Wheel"); break;  // 0x005c63c0; 0x005fc9e0
        case 0x16: strcpy(container->Name, "Kiln"); break;  // 0x005c63c0; 0x005fc9d8
        case 0x17: strcpy(container->Name, "Keymaker"); break;  // 0x005c63c0; 0x005fc9cc
        case 0x18: strcpy(container->Name, "Wizard's Lexicon"); break;  // 0x005c63c0; 0x005fc9b8
        case 0x19: strcpy(container->Name, "Mage's Lexicon"); break;  // 0x005c63c0; 0x005fc9a8
        case 0x1a: strcpy(container->Name, "Necromancer's Lexicon"); break;  // 0x005c63c0; 0x005fc990
        case 0x1b: strcpy(container->Name, "Enchanter's Lexicon"); break;  // 0x005c63c0; 0x005fc97c
        case 0x1e: strcpy(container->Name, "Always Works"); break;  // 0x005c63c0; 0x005fc96c
        case 0x1f: strcpy(container->Name, "Koada`Dal Forge"); break;  // 0x005c63c0; 0x005fc95c
        case 0x20: strcpy(container->Name, "Teir`Dal Forge"); break;  // 0x005c63c0; 0x005fc94c
        case 0x21: strcpy(container->Name, "Oggok Forge"); break;  // 0x005c63c0; 0x005fc940
        case 0x22: strcpy(container->Name, "Stormguard Forge"); break;  // 0x005c63c0; 0x005fc92c
        case 0x23: strcpy(container->Name, "Ak`anon Forge"); break;  // 0x005c63c0; 0x005fc91c
        case 0x24: strcpy(container->Name, "Northman Forge"); break;  // 0x005c63c0; 0x005fc90c
        case 0x26: strcpy(container->Name, "Cabilis Forge"); break;  // 0x005c63c0; 0x005fc8fc
        case 0x27: strcpy(container->Name, "Freeport Forge"); break;  // 0x005c63c0; 0x005fc8ec
        case 0x28: strcpy(container->Name, "Royal Qeynos Forge"); break;  // 0x005c63c0; 0x005fc8d8
        case 0x2d: strcpy(container->Name, "Iksar Pottery Wheel"); break;  // 0x005c63c0; 0x005fc8c4
        case 0x2a: strcpy(container->Name, "Erud Tailoring Kit"); break;  // 0x005c63c0; 0x005fc8b0
        case 0x29: strcpy(container->Name, "Halfling Tailoring Kit"); break;  // 0x005c63c0; 0x005fc898
        case 0x2b: strcpy(container->Name, "Fier`Dal Tailoring Kit"); break;  // 0x005c63c0; 0x005fc880
        case 0x2c: strcpy(container->Name, "Fier`Dal Fletching Kit"); break;  // 0x005c63c0; 0x005fc868
        case 0x2e: strcpy(container->Name, "Tackle Box"); break;  // 0x005c63c0; 0x005fc85c
        case 0x2f: strcpy(container->Name, "Grobb Forge"); break;  // 0x005c63c0; 0x005fc850
        case 0x31: strcpy(container->Name, "Vale Forge"); break;  // 0x005c63c0; 0x005fc844
        case 0x30: strcpy(container->Name, "Fier`Dal Forge"); break;  // 0x005c63c0; 0x005fc834
        case 0x32: strcpy(container->Name, "Erud Forge"); break;  // 0x005c63c0; 0x005fc828
        }
    }
    OpenContainer(container, 0xfa0); // 0x004168bd
}
