#include <string.h>  // strcpy (the real C runtime header)
// 0x0044d630 EQ_Guide_EQ_Guide

extern "C" void load();   // EQ_Overlay_load (placeholder)

extern "C" unsigned char g_0x008092d8;
extern "C" const char g_0x0062ffe0;

typedef long LONG;
struct RECT_g { LONG left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT_g*, int, int, int, int);

#include "EQ_Overlay.h"

#include "EQ_Guide.h"
#include "EQMisc.h"   // g_bNewUI

// 0x0044d630 EQ_Guide_EQ_Guide
EQ_Guide::EQ_Guide()
{
    // Parent ctor implicit
    // (the compiler's vptr store, ??_7EQ_Guide 0x005e77a0; was the raw number *(int*)((char*)this + 0) = 0x5e77a0)
    PreviousPage = -1;
    Active = 0;
    ShowBorders = 1;
    Buttons = 0;
    NeedsFullRedraw = 0;

    SetRect((RECT_g*)DestRect, 0, 0, 0x280, 0x1e0);
    SetRect((RECT_g*)SourceRect, 0, 0, 0x280, 0x1e0);

    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "loot.bmp");  // 0x005c63c0; 0x005fecc4

    if (!g_bNewUI) {
        load(1, 0);
    }

    IgnoreBounds = 0;
    Unknown084 = 0;
    WaitingForPetition = 0;
    Unknown094 = 0;
    Page = 0;
    UnavailableChecked = 0;
    LogBugChecked = 0;
    LogFeedbackChecked = 0;
    LogGuideLogChecked = 0;
    ListUpdating = 0;
    strcpy(ApprovalHandle, &g_0x0062ffe0);  // 0x005c63c0
    strcpy(ApprovalName, &g_0x0062ffe0);  // 0x005c63c0
    ApprovalRace = 1;
    ApprovalClass = 1;
    Unknown116 = 0;
    ApprovalTime = 0;

    for (int i = 0; i < 12; i++) {
        Entries[i].Name[0] = 0;
        Entries[i].stationNum[0] = 0;
        Entries[i].gmName[0] = 0;
        Entries[i].gmstationNum[0] = 0;
        Entries[i].timeStamp = 0;
        Entries[i].category = 0;
        Entries[i].text[0] = 0;
    }

    PrevEntry = -1;
    NextEntry = -1;
    EntryIndex = 0;
}
