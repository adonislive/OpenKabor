#include "EQ_Main2.h"
#include "EQ_Main3.h"
#include "EQ_Main10.h"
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
#include "EQ_Bag.h"
#include "EQ_Guide.h"
#include "EQ_Requestor.h"
#include "EQ_Book.h"
#include "EQ_3DView.h"
#include "EQ_ItemData.h"
#include "EQ_DragItem4.h"
#include "EQ_DragItem3.h"
#include "EQ_DragItem2.h"
#include "EQ_DragItem.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
extern int g_0x007f9514; // 0x007f9514: the 128x32 net status overlay; DelOverlays 0x00545243 destroys it
// 0x00544b75 CEverQuest_InitOverlays
// Lazy init: __EH_prolog SEH frame + 33 sequential new-expressions
// (operator new + EH-state-tracked ctor), assigned to global pointers.

extern "C" unsigned char g_0x008092d8;
#include "EQGfx_Dx8.h"   // t3dOverlayCreate

struct S208;
#include "EQ_TextIO.h"
#include "EQ_Main.h"

struct S208  { char pad[0x208];  S208(int); };


#include "CEverQuest.h"
#include "EQ_TextO.h"
#include "EQMisc.h"   // g_bNewUI
void CEverQuest::InitOverlays()   // 0x00544b75
{
    if (g_0x007f9514 == 0)
        g_0x007f9514 = t3dOverlayCreate(0x80, 0x20, 1);   // 0x007f9a88
    if (g_bNewUI == 0) {
        if (g_pGuide == 0) { EQ_Guide* p = new EQ_Guide; g_pGuide = p; }
        if (g_pColumns == 0) { EQ_Columns* p = new EQ_Columns; g_pColumns = p; }
        if (g_pTextO == 0) { EQ_TextO* p = new EQ_TextO; g_pTextO = p; }   // 0x0049bed6
        if (g_pDragItem == 0) { EQ_DragItem* p = new EQ_DragItem; g_pDragItem = p; }
        if (g_pDragItem2 == 0) { EQ_DragItem2* p = new EQ_DragItem2; g_pDragItem2 = p; }   // 0x0044d3f6
        if (g_pDragItem3 == 0) { EQ_DragItem3* p = new EQ_DragItem3; g_pDragItem3 = p; }   // 0x0044d4b4
        if (g_pDragItem4 == 0) { EQ_DragItem4* p = new EQ_DragItem4; g_pDragItem4 = p; }   // 0x0044d572
        if (g_pBag1 == 0) { EQ_Bag* p = new EQ_Bag(0); g_pBag1 = p; }
        if (g_pBag2 == 0) { EQ_Bag* p = new EQ_Bag(0); g_pBag2 = p; }
        if (g_pBook == 0) { EQ_Book* p = new EQ_Book(0); g_pBook = p; }
        if (g_p3DView == 0) { EQ_3DView* p = new EQ_3DView; g_p3DView = p; }
        if (g_pMain18 == 0) { EQ_Main18* p = new EQ_Main18; g_pMain18 = p; }   // 0x0046ade9
        if (g_pMain17 == 0) { EQ_Main17* p = new EQ_Main17; g_pMain17 = p; }   // 0x0046ad28
        if (g_pMain16 == 0) { EQ_Main16* p = new EQ_Main16; g_pMain16 = p; }   // 0x0046ac6f
        if (g_pMain15 == 0) { EQ_Main15* p = new EQ_Main15; g_pMain15 = p; }   // 0x0046aba2
        if (g_pMain14 == 0) { EQ_Main14* p = new EQ_Main14; g_pMain14 = p; }   // 0x0046aae1
        if (g_pMain13 == 0) { EQ_Main13* p = new EQ_Main13; g_pMain13 = p; }   // 0x0046b1ae
        if (g_pMain12 == 0) { EQ_Main12* p = new EQ_Main12; g_pMain12 = p; }   // 0x0046b0ed
        if (g_pMain11 == 0) { EQ_Main11* p = new EQ_Main11; g_pMain11 = p; }   // 0x0046b02c
        if (g_pMain10 == 0) { EQ_Main10* p = new EQ_Main10; g_pMain10 = p; }   // 0x0046af6b
        if (g_pMain9 == 0) { EQ_Main9* p = new EQ_Main9; g_pMain9 = p; }   // 0x0046aeaa
        if (g_pMain8 == 0) { EQ_Main8* p = new EQ_Main8; g_pMain8 = p; }   // 0x0046b26f
        if (g_pMain7 == 0) { EQ_Main7* p = new EQ_Main7; g_pMain7 = p; }   // 0x0046b330
        if (g_pMain6 == 0) { EQ_Main6* p = new EQ_Main6; g_pMain6 = p; }   // 0x0046b3f1
        if (g_pMain5 == 0) { EQ_Main5* p = new EQ_Main5; g_pMain5 = p; }   // 0x0046b4b2
        if (g_pMain3 == 0) { EQ_Main3* p = new EQ_Main3; g_pMain3 = p; }   // 0x0046bd72
        if (g_pMain2 == 0) { EQ_Main2* p = new EQ_Main2; g_pMain2 = p; }   // 0x0046be48
        if (g_pRequestor == 0) { EQ_Requestor* p = new EQ_Requestor; g_pRequestor = p; }
        if (g_pItemData == 0) { EQ_ItemData* p = new EQ_ItemData; g_pItemData = p; }
        if (g_pEQMain == 0) { EQ_Main* p = new EQ_Main; g_pEQMain = p; }   // 0x0046bf09
        if (g_pHSlider == 0) { EQ_HSlider* p = new EQ_HSlider; g_pHSlider = p; }
        if (g_pHSlider2 == 0) { EQ_HSlider2* p = new EQ_HSlider2; g_pHSlider2 = p; }
        if (g_pTextIO == 0) g_pTextIO = new EQ_TextIO(g_pEQMain->OverlayHandle);   // 0x00498fef
    }
}
