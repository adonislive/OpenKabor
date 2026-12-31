#include "EQ_Main2.h"
#include "EQ_Main3.h"
#include "EQ_Main10.h"
#include "EQ_Main4.h"
#include "EQ_Main5.h"
#include "EQ_Main6.h"
#include "EQ_Main7.h"
#include "EQ_Main8.h"
#include "EQ_Main9.h"
#include "EQ_Main11.h"
#include "EQ_Main12.h"
#include "EQ_Main13.h"
#include "EQ_Main14.h"
#include "EQ_Main15.h"
#include "EQ_Main16.h"
#include "EQ_Main17.h"
#include "EQ_Main18.h"
#include "EQ_Columns.h"
#include "EQ_TextO.h"
#include "EQ_Bag.h"
#include "EQ_Guide.h"
#include "EQ_CharSelS.h"
#include "EQ_Requestor.h"
#include "EQ_TextIO.h"
#include "EQ_Book.h"
#include "EQ_3DView.h"
#include "EQ_ItemData.h"
#include "EQ_DragItem4.h"
#include "EQ_DragItem3.h"
#include "EQ_DragItem2.h"
#include "EQ_DragItem.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Main.h"
extern int g_0x007f9514; // 0x007f9514: the 128x32 net status overlay (InitOverlays 0x00544b75 creates it)
// 0x00545243 CEverQuest_DelOverlays (Mac, PPC; our earlier name DestroyAllUIElements): the partner of InitOverlays 0x00544b75;
// it destroys the net status overlay and deletes the old UI's windows InitOverlays 0x00544b75 made



#include "EQGfx_Dx8.h"   // t3dOverlayDestroy

#include "CEverQuest.h"
void CEverQuest::DelOverlays()   // 0x00545243
{
    if (g_0x007f9514 != 0) {
        t3dOverlayDestroy(g_pDisplay->World, g_0x007f9514);   // 0x007f9a8c
        g_0x007f9514 = 0;
    }
    if (g_pTextIO != 0) {
        delete g_pTextIO;
    }
    g_pTextIO = 0;
    if (g_p3DView != 0) { delete g_p3DView; g_p3DView = 0; }
    if (g_pHSlider2 != 0) { delete g_pHSlider2; g_pHSlider2 = 0; }
    if (g_pHSlider != 0) { delete g_pHSlider; g_pHSlider = 0; }
    if (g_pEQMain != 0) { delete g_pEQMain; g_pEQMain = 0; }
    if (g_pRequestor != 0) { delete g_pRequestor; g_pRequestor = 0; }
    if (g_pMain2 != 0) { delete g_pMain2; g_pMain2 = 0; }
    if (g_pMain3 != 0) { delete g_pMain3; g_pMain3 = 0; }
    if (g_pMain4 != 0) { delete g_pMain4; g_pMain4 = 0; }
    if (g_pMain5 != 0) { delete g_pMain5; g_pMain5 = 0; }
    if (g_pMain6 != 0) { delete g_pMain6; g_pMain6 = 0; }
    if (g_pMain7 != 0) { delete g_pMain7; g_pMain7 = 0; }
    if (g_pMain8 != 0) { delete g_pMain8; g_pMain8 = 0; }
    if (g_pMain9 != 0) { delete g_pMain9; g_pMain9 = 0; }
    if (g_pMain10 != 0) { delete g_pMain10; g_pMain10 = 0; }
    if (g_pMain11 != 0) { delete g_pMain11; g_pMain11 = 0; }
    if (g_pMain12 != 0) { delete g_pMain12; g_pMain12 = 0; }
    if (g_pMain13 != 0) { delete g_pMain13; g_pMain13 = 0; }
    if (g_pMain14 != 0) { delete g_pMain14; g_pMain14 = 0; }
    if (g_pMain15 != 0) { delete g_pMain15; g_pMain15 = 0; }
    if (g_pMain16 != 0) { delete g_pMain16; g_pMain16 = 0; }
    if (g_pMain17 != 0) { delete g_pMain17; g_pMain17 = 0; }
    if (g_pMain18 != 0) { delete g_pMain18; g_pMain18 = 0; }
    if (g_pGuide != 0) { delete g_pGuide; g_pGuide = 0; }
    if (g_pColumns != 0) { delete g_pColumns; g_pColumns = 0; }
    if (g_pBag1 != 0) { delete g_pBag1; g_pBag1 = 0; }
    if (g_pBag2 != 0) { delete g_pBag2; g_pBag2 = 0; }
    if (g_pDragItem != 0) { delete g_pDragItem; g_pDragItem = 0; }
    if (g_pDragItem2 != 0) { delete g_pDragItem2; g_pDragItem2 = 0; }
    if (g_pDragItem3 != 0) { delete g_pDragItem3; g_pDragItem3 = 0; }
    if (g_pDragItem4 != 0) { delete g_pDragItem4; g_pDragItem4 = 0; }
    if (g_pTextO != 0) { delete g_pTextO; g_pTextO = 0; }
    if (g_pCharSelS != 0) { delete g_pCharSelS; g_pCharSelS = 0; }
    if (g_pItemData != 0) { delete g_pItemData; g_pItemData = 0; }
    if (g_pBook != 0) { delete g_pBook; g_pBook = 0; }
}
