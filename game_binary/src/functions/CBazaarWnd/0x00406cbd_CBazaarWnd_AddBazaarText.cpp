#include "CStmlWnd.h"
#include "CXSize.h"   // AppendSTML 0x00587090's result
#include "CChatManager.h"
#include "CBazaarWnd.h"
// 0x00406cbd CBazaarWnd::AddBazaarText
// baseline = best.cpp v4

#include "Interlocked.h"



#include "CXStr.h"

CXStr operator+(const char* lhs, const CXStr& rhs);  // 0x00408195
CXStr operator+(const CXStr& lhs, const char* rhs);  // 0x00408208
void __cdecl bazaarlog(const char *logMessage);   // definer's C++ declaration; 0x00524219




#pragma optimize("y", off)
#include "CXPoint.h"   // CXPoint, which a call here returns
void CBazaarWnd::AddBazaarText(char* text, short colorIndex)   // 0x00406cbd
{
    CXStr local1;
    int rgba = g_pChatManager->GetRGBAFromIndex(colorIndex); // 0x0063d5d0; 0x004116b8
    local1 = (const char*)"<c " + CStmlWnd::MakeStmlColorTag(rgba) + (const char*)">";   // 0x00581440; 0x005fbb90, 0x005fbb8c

    local1 += text;
    local1 += "</c><br>";   // 0x005fbb80

    BazaarText->AppendSTML(local1);   // 0x00587090
    int e8 = BazaarText->VScrollMax;
    BazaarText->SetVScrollPos(e8);
    bazaarlog(text);   // 0x00524219
}
#pragma optimize("y", on)
