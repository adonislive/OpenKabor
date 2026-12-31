// CSoulmarkWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00433258 calls the CSidlScreenWnd ctor); `new 0x18d0`; vtable 0x005e6d44.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSOULMARKWND_H
#define CSOULMARKWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "Packets.h"   // sMark, the record of each of Marks (messages 0x41D0 / 0x41D1 / 0x41D2)

class CXWnd;
class CEditWnd;
class CListWnd;
class CStmlWnd;
class CSoulmarkWnd : public CSidlScreenWnd {   // vtable 0x005e6d44
public:
    CSoulmarkWnd(int* parent);
    void UpdateSoulmarks(soulMarkList*);                                      // 0x004334bc  message 0x41D0 in
    void UpdateList();                                                        // 0x00433536 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateSoulmarkList)
    void Activate();                                                          // 0x0043366a (MMOBUGS's list's name; ours: ResetAndShowSoulmarkWindow)
    void Activate(char*, char*);                                              // 0x004336ab (MMOBUGS's list's name, the overload of 0x0043366a; ours: Show)
    void SaveMarks();                                                         // 0x00433a9d (PPC's and MMOBUGS's list's name; ours: SendSoulmarkListToServer)
    void FillFields();                                                        // 0x00433afb (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateSoulmarkDetails)
    void Clear();                                                             // 0x00433cfb
    void Inquire(char*, char*);                                               // 0x00433e1d (Mac's and MMOBUGS's list's name, the overload of 0x00433f34; ours: Update)
    void AddMark(int, char*, char*, char*);                                   // 0x00433ea5
    void Inquire(char*);                                                      // 0x00433f34
    void Praise(char*);                                                       // 0x00433fa6
    void Warn(char*);                                                         // 0x0043404a
    virtual void Deactivate();                                                // 0x004336dc (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00433719 (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;          // +0x134  our local name Visible; Activate 0x0043366a sets it; the ctor 0x00433258 and Deactivate 0x004336dc clear it; WndNotification 0x00433719 reads it
    char          Unknown135[0x3];    // +0x135  no access found
    CListWnd*     List;               // +0x138  GetChildItem("List"); a list (Clear: ClearAllSel, DeleteAll)
    CXWnd*        Name;               // +0x13C  GetChildItem("Name")
    CXWnd*        ID;                 // +0x140  GetChildItem("ID")
    CXWnd*        GM;                 // +0x144  GetChildItem("GM")
    CXWnd*        GMID;               // +0x148  GetChildItem("GMID")
    CXWnd*        Date;               // +0x14C  GetChildItem("Date")
    CXWnd*        Remove;             // +0x150  GetChildItem("Remove")
    CXWnd*        Edit;               // +0x154  GetChildItem("Edit")
    CStmlWnd*     MarkText;           // +0x158  GetChildItem("MarkText"); STML text (Clear: SetSTMLText)
    CEditWnd*     MarkInput;          // +0x15C  GetChildItem("MarkInput") 0x00570320; an edit box (WndNotification 0x00433719: GetSTMLSafeText 0x005a4590)
    CXWnd*        PraiseButton;       // +0x160  GetChildItem("Praise")
    CXWnd*        WarnButton;         // +0x164  GetChildItem("Warn")
    CXWnd*        Done;               // +0x168  GetChildItem("Done")
    char          NameBuffer[0x100];  // +0x16C  our local nameBuffer[256]
    char          PidBuffer[0x100];   // +0x26C  our local pidBuffer[256]; ends exactly at Marks
    sMark         Marks[12];          // +0x36C  Packets.h's sMark: UpdateSoulmarks 0x004334bc fills them from the server's list (12 passes), SaveMarks 0x00433a9d sends all 12 back; ends exactly at Count
    int           Count;              // +0x18CC  UpdateSoulmarks 0x004334bc counts the marks into it (through a pointer); Clear 0x00433cfb zeroes it; UpdateList 0x00433536 loops to it

    virtual ~CSoulmarkWnd();                                              // 0x004334b1 (deleting 0x00433495)
};                                                                // 0x18D0 bytes

#define g_pSoulmarkWnd         g_0x0063d6b0   // 0x0063d6b0  new CSoulmarkWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CSoulmarkWnd* g_0x0063d6b0;   // g_pSoulmarkWnd

#endif // CSOULMARKWND_H
