// CTrackingWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00437f45 calls the CSidlScreenWnd ctor); `new 0x3ff8`; vtable 0x005e726c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CTRACKINGWND_H
#define CTRACKINGWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CComboWnd;
class CListWnd;
class CXWnd;
class EQPlayer;
#include "TrackEntry.h"   // TrackEntry (shared with EQ_Main::TrackList)

class CTrackingWnd : public CSidlScreenWnd {   // vtable 0x005e726c
public:
    CTrackingWnd(int* parent);
    void UpdateTrackingControls();                                            // 0x0043851b
    int GetTrackColor(int);                                                   // 0x0043868b (PPC's and MMOBUGS's list's name; ours: GetTrackingColorIndex)
    void UpdateTrackingList(bool);                                            // 0x00438722
    void GenerateTrackingList();                                              // 0x0043885a
    void DoTrackSort(bool);                                                   // 0x00438a9b
    void DoTrackFilter(bool);                                                 // 0x00438d53
    void RemovePlayerFromTracking(EQPlayer*);                                 // 0x00438f7c
    void RemovePlayerFromTracking(int);                                       // 0x00438fc5 (MMOBUGS's list's name, the int overload; ours: RemovePlayerFromTracking2)
    void RemoveFromListWndByData(int);                                        // 0x00438ff7
    int GetListIdByData(int);                                                 // 0x0043905b (MMOBUGS's list's name; ours: FindItemIndexByData)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x004382fe (override of CSidlScreenWnd::WndNotification, vtable slot 33)
    virtual int Draw();                                                       // 0x00413b14 (slot 3: eqgame's shared return-0 Draw, folded)
    void Activate();                                                          // 0x004382a1
    void Init();                                                              // 0x00438295 (MMOBUGS's list's name; ours: RefreshTracking. UpdateTime = 0, then UpdateTrackingControls 0x0043851b; Activate 0x004382a1 calls it)
    virtual void Deactivate();                                                // 0x00419e3c (slot 34: folded with CExploreModeWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x004382c4 (override of CXWnd::OnProcessFrame, slot 43)

    unsigned char Activated;              // +0x134  our local name bActive; 4 reads, 2 writes: RemovePlayerFromTracking, CTrackingWnd
    char          Unknown135[0x3];        // +0x135  no access found
    unsigned int  UpdateTime;             // +0x138  OnProcessFrame
    TrackEntry    Entries[1000];          // +0x13C  DoTrackFilter loops 1000; entity +0, distance +4, index +8, flags +0xC, the same as the EQ_Main tracking table
    TrackEntry    TrackSwap;                // +0x3FBC  our local swapBuf; the sort swaps through it. The same as EQ_Main::TrackSwap
    CListWnd*     TrackingList;           // +0x3FCC  GetChildItem("TRW_TrackingList"), xml Listbox
    CButtonWnd*   TrackButton;            // +0x3FD0  GetChildItem("TRW_TrackButton"), xml Button
    CButtonWnd*   FilterRedButton;        // +0x3FD4  GetChildItem("TRW_FilterRedButton"), xml Button
    CButtonWnd*   FilterYellowButton;     // +0x3FD8  GetChildItem("TRW_FilterYellowButton"), xml Button
    CButtonWnd*   FilterWhiteButton;      // +0x3FDC  GetChildItem("TRW_FilterWhiteButton"), xml Button
    CButtonWnd*   FilterBlueButton;       // +0x3FE0  GetChildItem("TRW_FilterBlueButton"), xml Button
    CButtonWnd*   FilterLightBlueButton;  // +0x3FE4  GetChildItem("TRW_FilterLightBlueButton"), xml Button
    CButtonWnd*   FilterGreenButton;      // +0x3FE8  GetChildItem("TRW_FilterGreenButton"), xml Button
    CXWnd*        DoneButton;             // +0x3FEC  GetChildItem("DoneButton")
    CComboWnd*    TrackPlayersCombobox;   // +0x3FF0  GetChildItem("TRW_TrackPlayersCombobox"), xml Combobox
    CComboWnd*    TrackSortCombobox;      // +0x3FF4  GetChildItem("TRW_TrackSortCombobox"), xml Combobox

};                                                                // 0x3FF8 bytes

#define g_pTrackingWnd         g_0x0063d67c   // 0x0063d67c  new CTrackingWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CTrackingWnd* g_0x0063d67c;   // g_pTrackingWnd

#endif // CTRACKINGWND_H
