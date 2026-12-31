// CBugReportWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004097ea calls the CSidlScreenWnd ctor); vtable 0x005e3fa4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBUGREPORTWND_H
#define CBUGREPORTWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CEditWnd;
class CStmlWnd;
class CButtonWnd;
class CComboWnd;
class CBugReportWnd : public CSidlScreenWnd {   // vtable 0x005e3fa4
public:
    CBugReportWnd(int* parent);
    void Activate();                                                          // 0x00409b68 (Mac's, PPC's and MMOBUGS's list's name; ours: ResetPositionAndUIState. Not a base virtual)
    virtual void Deactivate();                                                // 0x00409cf3 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00409d08 (override of CSidlScreenWnd::WndNotification)

    CXWnd*        LocX;             // +0x134  GetChildItem("LocX")
    CXWnd*        LocY;             // +0x138  GetChildItem("LocY")
    CXWnd*        LocZ;             // +0x13C  GetChildItem("LocZ")
    CEditWnd*     Edit;             // +0x140  GetChildItem("Edit"); the report text (WndNotification reads it, slot 69)
    CStmlWnd*     Prompt;           // +0x144  GetChildItem("Prompt"); STML text (SetSTMLText)
    CButtonWnd*   DupButton;        // +0x148  GetChildItem("DupButton"); a check box (Checked: flags |= 1)
    CButtonWnd*   CrashButton;      // +0x14C  GetChildItem("CrashButton"); a check box (Checked: flags = 2)
    CButtonWnd*   TargetButton;     // +0x150  GetChildItem("TargetButton"); a check box (Checked: the target goes in the report)
    CButtonWnd*   FlagsButton;      // +0x154  GetChildItem("FlagsButton"); a check box (Checked: flags |= 8)
    CXWnd*        TargetName;       // +0x158  GetChildItem("TargetName")
    CXWnd*        CancelButton;     // +0x15C  GetChildItem("CancelButton")
    CXWnd*        SendButton;       // +0x160  GetChildItem("SendButton")
    CComboWnd*    BugTypes;         // +0x164  GetChildItem("BugTypes"); a combo box (GetCurChoice)
    int           SpawnId;          // +0x168  our local name m_spawnId; 1 reads, 1 writes: WndNotification
    CXStr         TargetNameText;   // +0x16C  our local m_targetName; WndNotification stores it; TargetName is the control at +0x158
    unsigned char TypeFlag;         // +0x170  our local name m_typeFlag; 0 reads, 1 writes: WndNotification
    char          Unknown171[0x3];  // +0x171  no access found
    float         PlayerY;          // +0x174  Activate 0x00409b68 copies EQPlayer::Y; WndNotification 0x00409d08 puts it in the packet
    float         PlayerX;          // +0x178  as above, EQPlayer::X
    float         PlayerZ;          // +0x17C  as above, EQPlayer::Z
    unsigned char Activated;        // +0x180  Deactivate clears it; the Escape handler reads it
    char          Unknown181[0x3];  // +0x181  no access found
};

#define g_pBugReportWnd        g_0x0063d68c   // 0x0063d68c  new CBugReportWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CBugReportWnd* g_0x0063d68c;   // g_pBugReportWnd

#endif // CBUGREPORTWND_H
