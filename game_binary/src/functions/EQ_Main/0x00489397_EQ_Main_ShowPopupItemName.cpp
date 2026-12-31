
// 0x00489397 EQ_Main_ShowPopupItemName
// PPC's name (ShowPopupItemName__7EQ_MainFP7EQ_Itemii, the same signature); Mac has none. Ours: DisplayPopupItemName.
// It shows the item's Name as help text beside its slot (DisplayAutoHelpText 0x004891d5). Caller: ShowAltPopupNames
// 0x004893f9 (four calls).

#include "EQ_Main.h"
#include "EQ_Item.h"
void EQ_Main::ShowPopupItemName(EQ_Item* item, int itemTypeOffset, int itemIndex)   // 0x00489397
{
    if (!item) return;
    int xPos = ScreenRects[CurrentScreen][itemTypeOffset + itemIndex][2] - 5;
    int baseX = ScreenRects[CurrentScreen][itemTypeOffset][2] - 5;
    int yPos = ScreenRects[CurrentScreen][itemTypeOffset + itemIndex][1];
    if (xPos > baseX) yPos += 0x17;
    DisplayAutoHelpText(xPos, yPos, item->Name, 10); // 0x004891d5
}
