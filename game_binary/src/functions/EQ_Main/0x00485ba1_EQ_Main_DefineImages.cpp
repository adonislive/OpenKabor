#include "EQ_Main2.h"
#include "EQ_Main3.h"
#include "EQ_Main5.h"
#include "EQ_Main6.h"
#include "EQ_Main7.h"
#include "EQ_Main8.h"
#include "EQ_Main9.h"
#include "EQ_Main11.h"
#include "EQ_Main12.h"
#include "EQ_DragItem4.h"
#include "EQ_DragItem3.h"
#include "EQ_DragItem2.h"
#include "EQ_DragItem.h"
// 0x00485ba1 EQ_Main_DefineImages
// Mac (__ZN7EQ_Main12DefineImagesEv) and PPC (DefineImages__7EQ_MainFv) name it: EQ_Main's slot-4 virtual, as every old-UI
// overlay's DefineImages; ours: InitializeOverlayElements. It registers the main screen's images (AddImage 0x0046a2e4).
// Caller: 0x00485b81, through slot 4.
#include "EQ_Overlay.h"
#include "EQ_Main.h"
struct tagRECT { int left; int top; int right; int bottom; };
typedef struct tagRECT* LPRECT;

#define PR ((LPRECT)f)
extern "C" __declspec(dllimport) int __stdcall SetRect(LPRECT, int, int, int, int);

void EQ_Main::DefineImages()   // 0x00485ba1
{
    int f[4];
    int r1;
    int temp;
    int temp2;
    int y;
    int index;
    int e8;

    int overlayIndex;
    int innerLoopCounter;
    int outerLoopCounter;
    int* memoryBuffer;
    int* pWalker;
    SetRect(PR, 0,0,0x28,0x28);
    ((EQ_Overlay*)this)->AddImage(0x5a, OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = 0;
    do {
    ((EQ_Overlay*)this)->TileRect(overlayIndex, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x1f4, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 0xc0);
    overlayIndex = 0;
    do {
    ((EQ_Overlay*)this)->TileRect(overlayIndex, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x2b4, g_pDragItem2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 0xc0);
    overlayIndex = 0;
    do {
    ((EQ_Overlay*)this)->TileRect(overlayIndex, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x374, g_pDragItem3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 0xc0);
    overlayIndex = 0;
    do {
    ((EQ_Overlay*)this)->TileRect(overlayIndex, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x434, g_pDragItem4->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 0xc0);
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4f4, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x49, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4f5, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4f6, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x49, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4f7, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4f8, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x49, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4f9, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4fa, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4fb, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4fc, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4fd, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4fe, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x4ff, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x500, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x501, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x502, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x503, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x504, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x505, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x506, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x5b, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x507, g_pDragItem3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x508, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x509, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x50a, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x50b, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x50c, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x50d, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x50e, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x50f, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x510, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x511, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x512, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x513, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x514, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x515, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x516, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x517, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x518, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x519, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x51a, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x51b, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x51c, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x51d, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x51e, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x51f, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x520, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x521, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x522, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x523, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x5d, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x524, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x3b, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x525, g_pDragItem2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x526, g_pDragItem4->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x33, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x527, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x528, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x529, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x52a, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x52b, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x52c, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x52d, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x52e, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x52f, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x530, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x2c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x531, g_pDragItem2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x1c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x532, g_pDragItem4->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x49, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x533, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x534, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x535, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x536, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x537, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x538, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x539, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x53a, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x53b, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x53c, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x53d, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x53e, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x53f, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x540, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x541, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x542, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x543, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x544, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x545, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x546, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x547, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x51, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x548, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x549, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x54a, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x54b, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0xbe, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x54c, g_pDragItem4->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x55, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x54d, g_pDragItem2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x55, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x54e, g_pDragItem2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4e, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x54f, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x550, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x551, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x552, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x553, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x554, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x555, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x556, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x557, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x4c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x558, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x559, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x55a, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x55b, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x55c, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x55d, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x55e, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x55f, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x3b, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x560, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x49, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x561, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x65, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x562, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x1c, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x563, g_pDragItem4->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x564, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x565, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x68, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x566, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x567, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x568, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x569, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x56a, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x56b, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x56c, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x56d, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    ((EQ_Overlay*)this)->TileRect(0x6a, (int*)(PR)); // 0x0046a4fe
    ((EQ_Overlay*)this)->AddImage(0x56e, g_pDragItem->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = 0;

    do {
    r1 = (e8 + 1) * 0x1f;
    SetRect(PR, r1,0,r1 + 0x1f,0x17);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x7d1, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 4);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0xb8,r1 + 0x1f,0xcf);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x7d5, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0xcf,r1 + 0x1f,0xe6);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x7e0, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0xe6,r1 + 0x1f,0xfd);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x7eb, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0xfd,r1 + 0x1f,0x114);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x7f6, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0x114,r1 + 0x1f,299);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x801, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,299,r1 + 0x1f,0x142);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x80c, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0x142,r1 + 0x1f,0x159);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x817, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0x159,r1 + 0x1f,0x170);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x822, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0x170,r1 + 0x1f,0x187);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x82d, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0x187,r1 + 0x1f,0x19e);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x838, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0x19e,r1 + 0x1f,0x1b5);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x843, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    e8 = 0;
    do {
    r1 = e8 * 0x1f;
    SetRect(PR, r1,0x1b5,r1 + 0x1f,0x1cc);
    ((EQ_Overlay*)this)->AddImage(e8 + 0x84e, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    e8 = e8 + 1;
    } while ((short)e8 < 0xb);
    overlayIndex = 0;

    do {
    r1 = overlayIndex * 0x28;
    SetRect(PR, r1,0,r1 + 0x28,0x28);
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x9c4, g_pMain12->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 5);
    overlayIndex = 0;
    do {
    r1 = overlayIndex * 0x28;
    SetRect(PR, r1,0x28,r1 + 0x28,0x50);
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x9c9, g_pMain12->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 5);
    overlayIndex = 0;
    do {
    r1 = overlayIndex * 0x28;
    SetRect(PR, r1,0x50,r1 + 0x28,0x78);
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x9ce, g_pMain12->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 5);
    overlayIndex = 0;
    do {
    r1 = overlayIndex * 0x28;
    SetRect(PR, r1,0x78,r1 + 0x28,0xa0);
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x9d3, g_pMain12->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 4);
    overlayIndex = 0;
    do {
    r1 = overlayIndex * 0x28;
    SetRect(PR, r1,0xa0,r1 + 0x28,200);
    ((EQ_Overlay*)this)->AddImage(overlayIndex + 0x9d7, g_pMain12->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    overlayIndex = overlayIndex + 1;
    } while ((short)overlayIndex < 4);
    SetRect(PR, 0xba,0,0xd9,0x17);
    ((EQ_Overlay*)this)->AddImage(0x7d0, g_pMain11->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x134,0x1c0,0x199,0x1d2);
    ((EQ_Overlay*)this)->AddImage(0xd1, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x19a,0x1c0,0x1ff,0x1d2);
    ((EQ_Overlay*)this)->AddImage(0xd2, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x209,10,0x26d,0x1b);
    ((EQ_Overlay*)this)->AddImage(0xd3, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 1,0x1ba,0x66,0x1cc);
    ((EQ_Overlay*)this)->AddImage(0xd4, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x158,0x191,0x19b,0x196);
    ((EQ_Overlay*)this)->AddImage(0xd5, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x74,0x188,0x86);
    ((EQ_Overlay*)this)->AddImage(0xd6, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x158,0x191,0x19b,0x196);
    ((EQ_Overlay*)this)->AddImage(0xd7, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x132,0x1be,0x144);
    ((EQ_Overlay*)this)->AddImage(0xd8, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x145,0x1be,0x157);
    ((EQ_Overlay*)this)->AddImage(0xd9, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0,0x71,0x9e);
    ((EQ_Overlay*)this)->AddImage(0xda, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0x9f,0x71,0x13d);
    ((EQ_Overlay*)this)->AddImage(0xdb, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x211,0x142,0x280,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0xdc, OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xe1,0x56,0x146,0x68);
    ((EQ_Overlay*)this)->AddImage(0xdd, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x212,0xfd,0x277,0x10f);
    ((EQ_Overlay*)this)->AddImage(0xde, OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x212,0x127,0x277,0x139);
    ((EQ_Overlay*)this)->AddImage(0xdf, OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x158,0x1bd,0x16a);
    ((EQ_Overlay*)this)->AddImage(0xe0, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x126,0x7d,0x131,0x8f);
    ((EQ_Overlay*)this)->AddImage(0xe1, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x131,0x7d,0x13c,0x8f);
    ((EQ_Overlay*)this)->AddImage(0xe2, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x130,0x69,0x13a,0x75);
    ((EQ_Overlay*)this)->AddImage(0xe3, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x212,0x112,0x277,0x124);
    ((EQ_Overlay*)this)->AddImage(0xe4, OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x209,0x1d,0x26e,0x2f);
    ((EQ_Overlay*)this)->AddImage(0xe5, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0,0x6f,0x96);
    ((EQ_Overlay*)this)->AddImage(0xe6, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x70,0,0xdf,0x9c);
    ((EQ_Overlay*)this)->AddImage(0xe7, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x73,0x13,0xb8,0x25);
    ((EQ_Overlay*)this)->AddImage(0xe8, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x73,0,0xb8,0x12);
    ((EQ_Overlay*)this)->AddImage(0xe9, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x73,0x26,0xb8,0x38);
    ((EQ_Overlay*)this)->AddImage(0xea, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x73,0x39,0xb8,0x4b);
    ((EQ_Overlay*)this)->AddImage(0xeb, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xe1,10,0x126,0x1c);
    ((EQ_Overlay*)this)->AddImage(0xec, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xe1,0x1d,0x146,0x2f);
    ((EQ_Overlay*)this)->AddImage(0xed, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xe1,0x30,0x146,0x42);
    ((EQ_Overlay*)this)->AddImage(0xee, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xe1,0x43,0x146,0x55);
    ((EQ_Overlay*)this)->AddImage(0xef, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xe1,0x7c,0x110,0x8e);
    ((EQ_Overlay*)this)->AddImage(0xf0, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x16b,0x1be,0x17d);
    ((EQ_Overlay*)this)->AddImage(0xf1, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14d,0x1d,0x1b2,0x2f);
    ((EQ_Overlay*)this)->AddImage(0xf2, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14d,0x30,0x1b2,0x42);
    ((EQ_Overlay*)this)->AddImage(0xf3, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14d,0x43,0x1b2,0x55);
    ((EQ_Overlay*)this)->AddImage(0xf4, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14d,0x56,0x1b2,0x68);
    ((EQ_Overlay*)this)->AddImage(0xf5, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14d,0x69,0x1b2,0x7b);
    ((EQ_Overlay*)this)->AddImage(0xf6, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14d,0x7c,0x1b2,0x8e);
    ((EQ_Overlay*)this)->AddImage(0xf7, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 8,0xa7,0x31,0xd0);
    ((EQ_Overlay*)this)->AddImage(0xf8, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x39,0xa7,0x61,0xd0);
    ((EQ_Overlay*)this)->AddImage(0xf9, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 8,0xd8,0x31,0x101);
    ((EQ_Overlay*)this)->AddImage(0xfa, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x39,0xd8,0x61,0x101);
    ((EQ_Overlay*)this)->AddImage(0xfb, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 8,0x109,0x30,0x132);
    ((EQ_Overlay*)this)->AddImage(0xfc, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x39,0x109,0x61,0x132);
    ((EQ_Overlay*)this)->AddImage(0xfd, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x1d,0x1e1,0x46);
    ((EQ_Overlay*)this)->AddImage(0xfe, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1e0,0x1d,0x209,0x46);
    ((EQ_Overlay*)this)->AddImage(0xff, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x45,0x1e1,0x6e);
    ((EQ_Overlay*)this)->AddImage(0x100, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1e0,0x45,0x209,0x6e);
    ((EQ_Overlay*)this)->AddImage(0x101, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x6d,0x1e1,0x96);
    ((EQ_Overlay*)this)->AddImage(0x102, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1e0,0x6d,0x209,0x96);
    ((EQ_Overlay*)this)->AddImage(0x103, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xf1,0x9f,0x133,0xe1);
    ((EQ_Overlay*)this)->AddImage(0x104, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0,0x77,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x105, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x77,0,0xf0,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x106, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xf0,0,0x158,0x1b7);
    ((EQ_Overlay*)this)->AddImage(0x107, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x39,0x1a3,0x73);
    ((EQ_Overlay*)this)->AddImage(0x108, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0,0x189,0x12);
    ((EQ_Overlay*)this)->AddImage(0x109, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x189,0,0x1b9,0x12);
    ((EQ_Overlay*)this)->AddImage(0x10a, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x13,0x1a5,0x25);
    ((EQ_Overlay*)this)->AddImage(0x10b, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x26,0x1a5,0x38);
    ((EQ_Overlay*)this)->AddImage(0x10c, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x58,0x1f5,0x6d);
    ((EQ_Overlay*)this)->AddImage(0x10d, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x42,0x1f5,0x57);
    ((EQ_Overlay*)this)->AddImage(0x10e, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x9a,0x1f5,0xaf);
    ((EQ_Overlay*)this)->AddImage(0x10f, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x84,0x1f5,0x99);
    ((EQ_Overlay*)this)->AddImage(0x110, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0xdc,0x1f5,0xf1);
    ((EQ_Overlay*)this)->AddImage(0x111, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0xb0,0x1f5,0xc5);
    ((EQ_Overlay*)this)->AddImage(0x112, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0xb0,0x1f5,0xc5);
    ((EQ_Overlay*)this)->AddImage(0x113, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x2c,0x1f5,0x41);
    ((EQ_Overlay*)this)->AddImage(0x114, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x6e,0x1f5,0x83);
    ((EQ_Overlay*)this)->AddImage(0x115, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x16,0x1f5,0x2b);
    ((EQ_Overlay*)this)->AddImage(0x116, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0,0x1f5,0x15);
    ((EQ_Overlay*)this)->AddImage(0x117, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x66,0x163,0x85,0x1c7);
    ((EQ_Overlay*)this)->AddImage(0x118, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0,0x233,0x15);
    ((EQ_Overlay*)this)->AddImage(0x119, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x16,0x233,0x2b);
    ((EQ_Overlay*)this)->AddImage(0x11a, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x2c,0x233,0x41);
    ((EQ_Overlay*)this)->AddImage(0x11b, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x42,0x233,0x57);
    ((EQ_Overlay*)this)->AddImage(0x11c, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x58,0x233,0x6d);
    ((EQ_Overlay*)this)->AddImage(0x11d, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x6e,0x233,0x83);
    ((EQ_Overlay*)this)->AddImage(0x11e, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x84,0x233,0x99);
    ((EQ_Overlay*)this)->AddImage(0x11f, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x9a,0x233,0xaf);
    ((EQ_Overlay*)this)->AddImage(0x120, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0xb0,0x233,0xc5);
    ((EQ_Overlay*)this)->AddImage(0x121, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0xc6,0x233,0xdb);
    ((EQ_Overlay*)this)->AddImage(0x122, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0xdc,0x233,0xf1);
    ((EQ_Overlay*)this)->AddImage(0x123, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0xf2,0x233,0x107);
    ((EQ_Overlay*)this)->AddImage(0x124, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x108,0x233,0x11d);
    ((EQ_Overlay*)this)->AddImage(0x125, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x11e,0x233,0x133);
    ((EQ_Overlay*)this)->AddImage(0x126, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x134,0x233,0x149);
    ((EQ_Overlay*)this)->AddImage(0x127, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x14a,0x233,0x15f);
    ((EQ_Overlay*)this)->AddImage(0x128, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x160,0x233,0x175);
    ((EQ_Overlay*)this)->AddImage(0x129, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x176,0x233,0x18b);
    ((EQ_Overlay*)this)->AddImage(0x12a, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x18c,0x233,0x1a1);
    ((EQ_Overlay*)this)->AddImage(0x12b, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x1a2,0x233,0x1b7);
    ((EQ_Overlay*)this)->AddImage(0x12c, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1f6,0x1b8,0x233,0x1cd);
    ((EQ_Overlay*)this)->AddImage(0x12d, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0,0x271,0x15);
    ((EQ_Overlay*)this)->AddImage(0x12e, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x16,0x271,0x2b);
    ((EQ_Overlay*)this)->AddImage(0x12f, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x2c,0x271,0x41);
    ((EQ_Overlay*)this)->AddImage(0x130, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x42,0x271,0x57);
    ((EQ_Overlay*)this)->AddImage(0x131, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x58,0x271,0x6d);
    ((EQ_Overlay*)this)->AddImage(0x132, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x6e,0x271,0x83);
    ((EQ_Overlay*)this)->AddImage(0x133, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x84,0x271,0x99);
    ((EQ_Overlay*)this)->AddImage(0x134, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x9a,0x271,0xaf);
    ((EQ_Overlay*)this)->AddImage(0x135, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0xb0,0x271,0xc5);
    ((EQ_Overlay*)this)->AddImage(0x136, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0xc6,0x271,0xdb);
    ((EQ_Overlay*)this)->AddImage(0x137, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0xdc,0x271,0xf1);
    ((EQ_Overlay*)this)->AddImage(0x138, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0xf2,0x271,0x107);
    ((EQ_Overlay*)this)->AddImage(0x139, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x108,0x271,0x11d);
    ((EQ_Overlay*)this)->AddImage(0x13a, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x11e,0x271,0x133);
    ((EQ_Overlay*)this)->AddImage(0x13b, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x134,0x271,0x149);
    ((EQ_Overlay*)this)->AddImage(0x13c, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x14a,0x271,0x15f);
    ((EQ_Overlay*)this)->AddImage(0x13d, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x160,0x271,0x175);
    ((EQ_Overlay*)this)->AddImage(0x13e, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x12d,0x1b8,0x16a,0x1cd);
    ((EQ_Overlay*)this)->AddImage(0xbb8, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x176,0x271,0x18b);
    ((EQ_Overlay*)this)->AddImage(0x166, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x18c,0x271,0x1a1);
    ((EQ_Overlay*)this)->AddImage(0x167, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x1a2,0x271,0x1b7);
    ((EQ_Overlay*)this)->AddImage(0x168, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x234,0x1b8,0x271,0x1cd);
    ((EQ_Overlay*)this)->AddImage(0x169, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x1a2,0x1f5,0x1b7);
    ((EQ_Overlay*)this)->AddImage(0x16a, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1b8,0x1b8,0x1f5,0x1cd);
    ((EQ_Overlay*)this)->AddImage(0x16b, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x217,0x39,0x256,0x50);
    ((EQ_Overlay*)this)->AddImage(0x16c, g_pMain5->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x217,0x21,0x256,0x38);
    ((EQ_Overlay*)this)->AddImage(0x16d, g_pMain5->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x15e,0x9a,0x171,0xa6);
    ((EQ_Overlay*)this)->AddImage(0x17d, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14c,0x9a,0x15f,0xa6);
    ((EQ_Overlay*)this)->AddImage(0x17e, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 400,0,0x207,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x17f, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x207,0,0x280,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x180, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x126,0x104,0x16f,0x13e);
    ((EQ_Overlay*)this)->AddImage(0x181, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x126,0x13f,0x16f,0x179);
    ((EQ_Overlay*)this)->AddImage(0x182, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x125,0x188,0x145,0x19e);
    ((EQ_Overlay*)this)->AddImage(0x183, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x125,0x19e,0x145,0x1b4);
    ((EQ_Overlay*)this)->AddImage(0x184, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x125,0x1b4,0x145,0x1ca);
    ((EQ_Overlay*)this)->AddImage(0x185, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x125,0x1ca,0x145,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x186, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x33,0x103,0x98,0x115);
    ((EQ_Overlay*)this)->AddImage(0x187, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 400,0,0x280,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x188, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x168,0x15d,400,0x185);
    ((EQ_Overlay*)this)->AddImage(0x189, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x154,0x140,400,0x15c);
    ((EQ_Overlay*)this)->AddImage(0x18a, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0x13e,0x79,0x177);
    ((EQ_Overlay*)this)->AddImage(0x18b, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0x177,0x79,0x1b0);
    ((EQ_Overlay*)this)->AddImage(0x18c, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0,0x19f,0xa0);
    ((EQ_Overlay*)this)->AddImage(0x18d, g_pMain5->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x15e,0x90,0x171,0x9a);
    ((EQ_Overlay*)this)->AddImage(0x18e, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x14c,0x90,0x15f,0x9a);
    ((EQ_Overlay*)this)->AddImage(0x18f, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    index = 0;
    y = 0x58;
    do {
    SetRect(PR, 0x223,y,0x24a,y + 0x27);
    ((EQ_Overlay*)this)->AddImage(index + 0x145, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    index = index + 1;
    y = y + 0x28;
    } while ((short)index < 6);
    index = 0;
    y = 0x58;
    do {
    SetRect(PR, 0x24b,y,0x273,y + 0x27);
    ((EQ_Overlay*)this)->AddImage(index + 0x14b, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    index = index + 1;
    y = y + 0x28;
    } while ((short)index < 6);
    SetRect(PR, 0x160,0x8a,0x1a0,0x92);
    ((EQ_Overlay*)this)->AddImage(0x151, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x159,0x95,0x16c,0xa4);
    ((EQ_Overlay*)this)->AddImage(0x152, g_pMain3->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x18e,0x8f,0x1ac,0xa6);
    ((EQ_Overlay*)this)->AddImage(0x153, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x19f,0,0x216,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x154, g_pMain5->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x217,0,0x23d,0x20);
    ((EQ_Overlay*)this)->AddImage(0x155, g_pMain5->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x23e,0,0x264,0x20);
    ((EQ_Overlay*)this)->AddImage(0x156, g_pMain5->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0,400,0x140);
    ((EQ_Overlay*)this)->AddImage(0x157, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xd,0x143,0x68,0x14d);
    ((EQ_Overlay*)this)->AddImage(0x158, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x74,0x140,0xaf,0x158);
    ((EQ_Overlay*)this)->AddImage(0x159, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xb0,0x140,0xcf,0x160);
    ((EQ_Overlay*)this)->AddImage(0x15a, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xd0,0x140,0xef,0x160);
    ((EQ_Overlay*)this)->AddImage(0x15b, g_pMain6->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0,0x179,0xfe);
    ((EQ_Overlay*)this)->AddImage(0x15c, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0x116,0x124,0x1dd);
    ((EQ_Overlay*)this)->AddImage(0x15d, g_pMain7->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0,199,0x11a);
    ((EQ_Overlay*)this)->AddImage(0x15e, g_pMain8->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 200,0,0x13f,0x11c);
    ((EQ_Overlay*)this)->AddImage(0x15f, g_pMain8->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x140,0,0x1ca,0x11a);
    ((EQ_Overlay*)this)->AddImage(0x160, g_pMain8->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x1cb,0,0x280,0x118);
    ((EQ_Overlay*)this)->AddImage(0x161, g_pMain8->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0,0x128,0x12e,0x1da);
    ((EQ_Overlay*)this)->AddImage(0x162, g_pMain8->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0x130,0x129,0x260,0x1de);
    ((EQ_Overlay*)this)->AddImage(0x163, g_pMain8->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 7,0xfc,0x79,0x1e0);
    ((EQ_Overlay*)this)->AddImage(0x164, g_pMain9->OverlayHandle, (int*)(PR)); // 0x0046a2e4
    SetRect(PR, 0xe1,0x69,0x10f,0x7a);
    ((EQ_Overlay*)this)->AddImage(0x165, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4

    index = 0x65;
    y = 0xe1;
    do {
        if ((short)index != 0x69) {
            SetRect(PR, 0xe3, y, 0x10b, y + 0x28);
            ((EQ_Overlay*)this)->AddImage(index - 1, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
            SetRect(PR, 0x10b, y, 0x133, y + 0x28);
            ((EQ_Overlay*)this)->AddImage(index, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
        }
        index = index + 2;
        y = y + 0x28;
    } while ((short)index < 0x71);
    index = 0x71;
    y = 0xa8;
    do {
        if ((short)index != 0x7b) {
            SetRect(PR, 0x133, y, 0x15b, y + 0x28);
            ((EQ_Overlay*)this)->AddImage(index - 1, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
            SetRect(PR, 0x15b, y, 0x183, y + 0x28);
            ((EQ_Overlay*)this)->AddImage(index, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
        }
        index = index + 2;
        y = y + 0x28;
    } while ((short)index < 0x7f);

    y = 0x7f;
    index = 0xa8;
    do {
        temp = index + 0x28;
        SetRect(PR, 0x183, index, 0x1ab, temp);
        ((EQ_Overlay*)this)->AddImage(y - 1, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
        SetRect(PR, 0x1ab, index, 0x1d3, temp);
        ((EQ_Overlay*)this)->AddImage(y, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
        y = y + 2;
        index = temp;
    } while ((short)y < 0x8d);
    y = 0x8d;
    index = 0xa8;
    do {
        temp2 = index + 0x28;
        SetRect(PR, 0x1d3, index, 0x1fb, temp2);
        ((EQ_Overlay*)this)->AddImage(y - 1, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
        SetRect(PR, 0x1fb, index, 0x223, temp2);
        ((EQ_Overlay*)this)->AddImage(y, g_pMain2->OverlayHandle, (int*)(PR)); // 0x0046a2e4
        y = y + 2;
        index = temp2;
    } while ((short)y < 0x9b);
    memoryBuffer = RectUnderCursor[0];
    outerLoopCounter = 0xf;
    do {
        innerLoopCounter = 600;
        pWalker = memoryBuffer;
        do {
            pWalker[RectDirty[0] - RectUnderCursor[0]] = 0;   // RectDirty: one walker over both tables
            *pWalker = 0;
            pWalker = pWalker + 1;
            innerLoopCounter = innerLoopCounter + -1;
        } while (innerLoopCounter != 0);
        memoryBuffer = pWalker;
        outerLoopCounter = outerLoopCounter + -1;
    } while (outerLoopCounter != 0);
}
