// CAAWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00401000 calls the CSidlScreenWnd ctor); `new 0x990`; vtable 0x005e3430.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CAAWND_H
#define CAAWND_H

#include "CSidlScreenWnd.h"

class CXWnd;
class CButtonWnd;
class CStmlWnd;
class CStaticTextTemplate;
class CPageWnd;
class CListWnd;
class CAAWnd : public CSidlScreenWnd {   // vtable 0x005e3430
public:
    void Update();   // 0x0040132e
    CAAWnd(int* parent);
    virtual ~CAAWnd();                               // 0x00401323 (scalar deleting dtor 0x00401307; vtable slot 1)
    void UpdateSelected();                                                    // 0x00401789
    void UpdateTimer();                                                       // 0x00401a14
    void Init();                                                              // 0x00401bc3
    void Activate();                                                          // 0x00401db9
    void ShowAbility(int);                                                    // 0x00402015
    void SendNewPercent();                                                    // 0x004020d2 (MMOBUGS's name; ours: WndNotification_AAAction. Sends the AA share of experience)
    virtual int OnProcessFrame();                                             // 0x00401b30 (override of CXWnd::OnProcessFrame)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00401df6 (override of CSidlScreenWnd::WndNotification)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)

    unsigned char Activated;            // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];      // +0x135  no access found
    int           NumGroups;            // +0x138  our local name numGroups; 8 reads, 1 writes: CAAWnd, Update
    unsigned char Initialized;          // +0x13C  Activate tests it before running Init; our name m_0x13c
    char          Unknown13D[0x3];      // +0x13D  no access found
    CXWnd*        LessExpButton;        // +0x140  GetChildItem("LessExpButton")
    CXWnd*        MoreExpButton;        // +0x144  GetChildItem("MoreExpButton")
    CButtonWnd*   TrainButton;          // +0x148  GetChildItem("TrainButton")
    CButtonWnd*   HotButton;            // +0x14C  GetChildItem("HotButton")
    CXWnd*        DoneButton;           // +0x150  GetChildItem("DoneButton")
    CStmlWnd*     Description;          // +0x154  GetChildItem("Description")
    CStaticTextTemplate* TotalCount;    // +0x158  GetSidlPiece("TotalCount"); Update writes the total AA points spent into it
    CStaticTextTemplate* CurrentCount;  // +0x15C  GetSidlPiece("CurrentCount"); Update writes the unspent AA points into it
    CStaticTextTemplate* ExpCount;      // +0x160  GetSidlPiece("ExpCount"); Update writes the AA share of experience (percent) into it
    CXWnd*        Subwindows;           // +0x164  GetChildItem("Subwindows")
    CPageWnd*     Pages[5];             // +0x168  GetChildItem("Page%d"); WndNotification finds the selected tab among them
    CListWnd*     Lists[5];             // +0x17C  GetChildItem("List%d"), one per page; Init fills them, Update writes their rows
    CXWnd*        Timer;                // +0x190  GetChildItem("Timer")
    int           ListCount[5];         // +0x194  Init: one count per AA list, used to fill Abilities
    int           Abilities[5][50][2];  // +0x1A8  Init stores the ability index at tab * 400 + row * 8; ends exactly at SelectedRow
    int           SelectedRow;          // +0x978  WndNotification; Abilities[SelectedTab][SelectedRow]; -1 none
    int           SelectedTab;          // +0x97C  WndNotification; ShowAbility
    int           CachedAAExp;          // +0x980  our local name cachedAAExp; 1 reads, 2 writes: Update, Init
    int           CachedTotalPoints;    // +0x984  our local name cachedTotalPoints; 1 reads, 2 writes: Update, Init
    int           CachedAAPercent;      // +0x988  our local name cachedAAPercent; 1 reads, 2 writes: Update, Init
    unsigned int  UpdateTime;           // +0x98C  OnProcessFrame

};                                                                // 0x990 bytes

#define g_pAAWnd               g_0x0063d604   // 0x0063d604  new CAAWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CAAWnd* g_0x0063d604;   // g_pAAWnd

#endif // CAAWND_H
