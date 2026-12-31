
// 0x0054556f CEverQuest::DrawOverlays (PPC, in this slot; Mac has no such name; our earlier name EnterZone3): of the family
// of InitOverlays 0x00544b75 / DelOverlays 0x00545243; it draws the old UI's g_pEQMain and g_pItemData
#include "EQ_Main.h"


#include "CEverQuest.h"
#include "EQ_ItemData.h"
void CEverQuest::DrawOverlays()   // 0x0054556f
{
    if (g_pEQMain) {
        g_pEQMain->draw(); // 0x00454aa1
    }
    if (g_pItemData) {
        g_pItemData->draw(); // 0x0044fe20
    }
}
