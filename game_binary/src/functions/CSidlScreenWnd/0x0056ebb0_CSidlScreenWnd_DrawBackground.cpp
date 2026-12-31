
// 0x0056ebb0 CSidlScreenWnd::DrawBackground. Source shape: explicit temps for xPos/yPos

#pragma optimize("t", on)

extern "C" char g_0x0062ffe0;

void __cdecl TRACE_MESSAGE(const char*, ...);   // 0x005a8e00

// 0x0056ed00: the definer's static CSidlScreenWnd::DrawSidlPiece, declared in CSidlScreenWnd.h (was extern "C" int __cdecl g_0x0056ed00(CScreenPieceTemplate*, CXRect, CXRect))

#include "CSidlScreenWnd.h"
#include "CScreenTemplate.h"   // the screen template's pieces at +0x6C (were the views ScreenTemplate_db / PieceArr_db)

// 0x0056ebb0 CSidlScreenWnd::DrawBackground
int CSidlScreenWnd::DrawBackground() const   // 0x0056ebb0
{
    int errCode = -1;

    CXRect r_item = GetClientRect();   // slot 54
    CXRect r_clip = GetClientClipRect();

    if (CXWnd::DrawBackground() < 0) { // 0x00574420
        TRACE_MESSAGE("%s at: %s, %d\n", &g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SidlScreenWnd.cpp", 0x120);   // 0x005a8e00; 0x0062a790; 0x0062a7a0
        goto done;
    }

    {
        int xPos = HScrollPos;   // +0xF4
        int yPos = VScrollPos;   // +0xEC
        r_item.left   -= xPos;
        r_item.right  -= xPos;
        r_item.top    -= yPos;
        r_item.bottom -= yPos;
    }

    if (SidlPiece) {
        int count = ((CScreenTemplate*)SidlPiece)->Pieces.count;
        for (int i = 0; i < count; i++) {
            CScreenPieceTemplate* piece = ((CScreenTemplate*)SidlPiece)->Pieces[i];
            if (DrawSidlPiece(piece, r_item, r_clip) < 0) {   // 0x0056ed00
                TRACE_MESSAGE("%s at: %s, %d\n", &g_0x0062ffe0, "C:\\EverQuest\\Suite\\Suite\\SidlScreenWnd.cpp", 0x12d);   // 0x005a8e00; 0x0062a790; 0x0062a7a0
                goto done;
            }
        }
    }
    errCode = 0;
done:
    return errCode;
}
