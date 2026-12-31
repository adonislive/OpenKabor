#include "CXWnd.h"
#include "CTrackingWnd.h"
#include "CListWnd.h"
#include "CComboWnd.h"
// 0x00437f45 CTrackingWnd::CTrackingWnd
// Twin: CAAWnd::CAAWnd, CAlarmWnd::CAlarmWnd - SidlScreenWnd 2-arg base ctor with SEH
// __thiscall, RET 4 (1 stack param = parent), this=ESI, SEH frame

#pragma optimize("s", on)


#include "StringTable.h"



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x00437f45 CTrackingWnd::CTrackingWnd
CTrackingWnd::CTrackingWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("TrackingWnd"))   // 0x005fe820
{
    // (the compiler's vptr store, ??_7CTrackingWnd 0x005e726c; was the raw number *(int*)this = 0x5e726c)
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();  // CreateChildren

        int trackingList = GetChildItem(CXStr("TRW_TrackingList"));   // 0x005fe80c
        CListWnd** pList = &TrackingList;   // the member's address (eqgame keeps it in ecx; identical with and without CButtonDrawTemplate's (int) ctor)
        *pList = (CListWnd*)trackingList;
        if (trackingList) {
            ((CXWnd*)trackingList)->WindowStyleFlags &= ~0x200000;
            ((CListWnd*)(*pList))->SetColors(-1, 0xff8aa3ff, 0xff808080); // 0x0057c7b0
        }

        TrackPlayersCombobox = (CComboWnd*)GetChildItem(CXStr("TRW_TrackPlayersCombobox"));   // 0x005fe7f0
        TrackSortCombobox    = (CComboWnd*)GetChildItem(CXStr("TRW_TrackSortCombobox"));   // 0x005fe7d8

        if ((int)TrackSortCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)TrackSortCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)TrackSortCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_NORMAL_COMMAND, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)TrackSortCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_DISTANCE, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)TrackSortCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_CONSIDER_TRACKSORT, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)TrackSortCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_RDISTANCE, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)TrackSortCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_RCONSIDER, 0))); // 0x007f9490; 0x00550efe
        }

        if ((int)TrackPlayersCombobox) {
            ((CComboWnd*)(((CComboWnd*)(int)TrackPlayersCombobox)))->SetColors(-1, 0xffffff00, 0xff808080);
            ((CComboWnd*)(((CComboWnd*)(int)TrackPlayersCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_OFF, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)TrackPlayersCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_ON, 0))); // 0x007f9490; 0x00550efe
            ((CComboWnd*)(((CComboWnd*)(int)TrackPlayersCombobox)))->InsertChoice(CXStr(g_pStringTable->getString(STR_GROUP, 0))); // 0x007f9490; 0x00550efe
        }

        TrackButton            = (CButtonWnd*)GetChildItem(CXStr("TRW_TrackButton"));   // 0x005fe7c8
        FilterRedButton        = (CButtonWnd*)GetChildItem(CXStr("TRW_FilterRedButton"));   // 0x005fe7b4
        FilterYellowButton     = (CButtonWnd*)GetChildItem(CXStr("TRW_FilterYellowButton"));   // 0x005fe79c
        FilterWhiteButton      = (CButtonWnd*)GetChildItem(CXStr("TRW_FilterWhiteButton"));   // 0x005fe784
        FilterBlueButton       = (CButtonWnd*)GetChildItem(CXStr("TRW_FilterBlueButton"));   // 0x005fe76c
        FilterLightBlueButton  = (CButtonWnd*)GetChildItem(CXStr("TRW_FilterLightBlueButton"));   // 0x005fe750
        FilterGreenButton      = (CButtonWnd*)GetChildItem(CXStr("TRW_FilterGreenButton"));   // 0x005fe738
        DoneButton             = (CXWnd*)GetChildItem(CXStr((const char*)"DoneButton"));  // 0x005fb2f0

        for (int i = 0; i <= 1000; ++i) {
            RemovePlayerFromTracking(i); // 0x00438fc5
        }
    }
}
