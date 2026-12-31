#include "EQ_Bag.h"
#include "EQ_Container.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
extern int g_0x00799740; // ALTisPressed
// 0x004893f9 EQ_Main_ShowAltPopupNames

#include "EQ_Overlay.h"
#include "EQ_Main.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_ScreenMode
struct RECT_t { int left; int top; int right; int bottom; };
struct POINT_t { int x; int y; };

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_t*, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall PtInRect(const RECT_t*, POINT_t);

extern "C" short  g_0x00798580;   // mouse client x

extern "C" bool IsValidSpellIndex(int);             // 0x004d79ea; IsValidSpellIndex (cdecl)
extern "C" int  sprintf(char*, const char*, ...);



void EQ_Main::ShowAltPopupNames()   // 0x004893f9
{
    if (g_0x00799740 == 0)
        return;
    if (g_pEQMain->Active == 0)
        return;
    if (MenuPage != 0)
        return;

    int value;
    if (CurrentScreen != 4 ||
        ((value = MerchantOpen, value == 0 && LootOpen == 0) &&
         TradeOpen == 0 && BankOpen == 0))
    {
        if (CurrentScreen <= 3 &&
            (SpellsWin.Changed = 0, SpellsWin.Visible != 0))
        {
            int spellSlot = 0;
            do {
                                if (IsValidSpellIndex((int)g_pCharInfo->MemorizedSpell[spellSlot])) {   // 0x004d79ea
                    int xPosition = ScreenRects[CurrentScreen][0xd4 + spellSlot][2] + 5;
                    int yv = ScreenRects[CurrentScreen][0xd4 + spellSlot][1] + 4;
                    int value = (int)g_pCharInfo->MemorizedSpell[spellSlot];
                    EQ_Spell* entry;
                    if (value < 0 || value >= 4000)
                        entry = g_pSpellManager->DefaultSpell;
                    else
                        entry = g_pSpellManager->Spells[value];
                    if (entry != 0) {
                        char textBuffer[128];
                        sprintf(textBuffer, "%d) %s",spellSlot + 1, entry->Name);   // 0x005fc290
                        DisplayAutoHelpText(xPosition, yv, textBuffer, 10); // 0x004891d5
                    }
                }
                spellSlot++;
            } while (spellSlot < 8);
        }
    }
    else
    {
        int itemIndex = 0;
        int offsetIndex = 0;
        int slotIndex = 0;
        if (value != 0) {
            slotIndex = 0x104;
            offsetIndex = (int)ItemListPage << 1;
        } else {
            if (LootOpen != 0) {
                slotIndex = 0x113;
                offsetIndex = (int)ItemListPage << 1;
            }
        }

        if (MerchantOpen == 0 && LootOpen == 0) {
            if (BankOpen != 0) {
                do {
                                        ShowPopupItemName(g_pCharInfo->InventoryBankItem[itemIndex], 0xaa, itemIndex); // 0x00489397
                    itemIndex++;
                } while (itemIndex < 8);
            } else {
                if (TradeOpen != 0) {
                    RECT_t mouseRect;
                    int found = 0;
                    SetRect(&mouseRect, ScreenRects[4][0x136][0], ScreenRects[4][0x136][1],
                            ScreenRects[4][0x13d][2], ScreenRects[4][0x142][3]);
                    POINT_t pt;
                    pt.x = mouse_client_x;   // 0x00798580
                    pt.y = mouse_client_y;   // 0x00798582
                    if (PtInRect(&mouseRect, pt) != 0)
                        found = 1;
                    if (g_pTradeTarget != 0 && g_pTradeTarget->Type == 1)
                        found = 1;
                    int i = 0;
                    EQ_Item** itemPtr = TradeTargetItems;
                    do {
                        if (found)
                            ShowPopupItemName(itemPtr[TradeMyItems - TradeTargetItems], 0x136, i); // 0x00489397
                        else
                            ShowPopupItemName(*itemPtr, 300, i); // 0x00489397
                        i++;
                        itemPtr++;
                    } while (i < 8);
                }
            }
        } else {
            EQ_Item** slotPtr = &ItemList[offsetIndex];
            do {
                ShowPopupItemName(*slotPtr, slotIndex, itemIndex); // 0x00489397
                itemIndex++;
                slotPtr++;
            } while (itemIndex < 0xc);
        }

        if (g_ScreenMode != 2)
            NeedsRedraw = 1;
    }

    {
        int bagIndex = 0;
        do {
            EQ_Bag* ov = g_pBag1;
            if (bagIndex != 0)
                ov = g_pBag2;
            if (ov != 0 && ov->IsActive() != 0) { // 0x0049cdab
                POINT_t pt;
                pt.x = mouse_client_x;   // 0x00798580
                pt.y = mouse_client_y;   // 0x00798582
                if (PtInRect((RECT_t*)ov->DestRect, pt) != 0) {
                    EQ_Container* container = ov->Container;
                    if (container != 0) {
                        int slot = 0;
                        if (slot < (int)container->Capacity) {
                            int* slotRect = &ov->SlotRects[0][1];
                            do {
                                EQ_Item* s = container->items[slot];
                                if (s != 0) {
                                    int x = slotRect[-1] + 0x23;
                                    int yPosition = *slotRect;
                                    if (slot % 2 > 0)
                                        yPosition += 0x17;
                                    DisplayAutoHelpText(x, yPosition, s->Name, 10); // 0x004891d5
                                }
                                container = ov->Container;
                                slot++;
                                slotRect += 4;
                            } while (slot < (int)container->Capacity);
                        }
                    }
                }
            }
            bagIndex++;
        } while (bagIndex < 2);
    }
}
