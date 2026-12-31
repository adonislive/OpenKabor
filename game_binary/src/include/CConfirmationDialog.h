// CConfirmationDialog.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004158fa calls the CSidlScreenWnd ctor); `new 0x390`; vtable 0x005e4818.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCONFIRMATIONDIALOG_H
#define CCONFIRMATIONDIALOG_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "Packets.h"   // resurrectMsg (ResurrectPacket)

class CXWnd;
class CStmlWnd;
class CConfirmationDialog : public CSidlScreenWnd {   // vtable 0x005e4818
public:
    CConfirmationDialog(int parent);
    void Init();                                                              // 0x00415a21 (MMOBUGS's list's name; ours: InitializeConfirmationDialogState. Not a base virtual)
    void ProcessYes();                                                        // 0x00415c27
    void ResetFocusOnClose();                                                 // 0x0041604b (MMOBUGS's list's name; ours: SetFocus, which hid CXWnd::SetFocus 0x00572290)
    void ExpireCurrentDialog();                                               // 0x00415b8e (MMOBUGS's list's name; ours: CloseDialog. Answers No unless Category is 0x20, then Deactivate 0x00415b72)
    void ProcessNo(int);                                                      // 0x00416070
    void SetNameApprovalData(const char*, const char*, int, int, const char*);// 0x004162b8
    void Activate(int, unsigned int, char*);                                  // 0x00415a80 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x00415b72 (override of CXWnd::Deactivate)
    virtual int Draw();                                                       // 0x00415bad (override of CXWnd::Draw)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00415bcd (override of CSidlScreenWnd::WndNotification)
    virtual int OnProcessFrame();                                             // 0x00416d99 (override of CXWnd::OnProcessFrame 0x00573490; Mac / PPC CConfirmationDialog::OnProcessFrame(); a fold of CContainerWnd::OnProcessFrame, the primary of that file)

    unsigned char Activated;              // +0x134  Zeal; set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];        // +0x135  no access found
    CXWnd*        YesButton;              // +0x138  GetChildItem("Yes_Button")
    CXWnd*        NoButton;               // +0x13C  GetChildItem("No_Button")
    CXWnd*        Button;                 // +0x140  GetChildItem("OK_Button")
    CStmlWnd*     TextOutput;             // +0x144  GetChildItem("TextOutput")
    int           Category;               // +0x148  Zeal; the dialog type, see Zeal Categories
    int           Timeout;                // +0x14C  Zeal; Activate
    int           Unknown150;             // +0x150  0 reads, 2 writes: CConfirmationDialog 0x004158fa, Init 0x00415a21
    approve       AnswerPacket;           // +0x154  the name approval answer (Packets.h): SetNameApprovalData fills it, ProcessYes / ProcessNo set status (+0x1FC) to 1 / 0 and send its 0xAC bytes as 0x408C
    CXWnd*        FocusWnd;               // +0x200  Zeal; Activate 0x00415a80 stores the manager's focus window; ResetFocusOnClose 0x0041604b gives it the focus back
    resurrectMsg ResurrectPacket;   // +0x204  the resurrect offer (Packets.h): msg_resurrect copies it in, msg_resurrect_complete reads zoneid / x / y / z, ProcessYes / ProcessNo send it back as 0x419B with consent set; the same as EQ_Requestor +0xA8
    _EQSuccessfulHit PendingHit;          // +0x2E8  a hit report (Packets.h): EQ_Requestor::ProcessButton 0x00496acd (our earlier ProcessConfirmation) sends EQ_Requestor's copy as 0x4058 and passes it to CEverQuest::ReportSuccessfulHit 0x005297d2; the same place as EQ_Requestor +0x18C
    short         GmTargetId;             // +0x300  EQ_Requestor::GmTargetId + 0x15C; Init 0x00415a21 only here
    char          Unknown302[0x2];        // +0x302  no access found
    float         GmTargetLevel;          // +0x304  EQ_Requestor::GmTargetLevel + 0x15C; Init 0x00415a21 only here
    int           SpellToDelete;          // +0x308  ProcessYes passes it to RequestSpellDeletion
    int           GuildWarData;           // +0x30C  msg_guild_war packet +0x84; ProcessYes and ProcessNo send it
    unsigned char GuildRank;              // +0x310  msg_invite_guild packet +0x84
    char          Unknown311[0x1];        // +0x311  no access found
    short         GuildId;                // +0x312  msg_invite_guild packet +0x80; ProcessYes and ProcessNo send it
    char          TargetName[30];         // +0x314  CEverQuest::Kill strcpy targetName
    char          KillerName[30];         // +0x332  CEverQuest::Kill strcpy killerName
    char          RequesterName[30];      // +0x350  msg_invite_guild strcpy inviter; ProcessYes and ProcessNo send it
    char          Surname[0x16];          // +0x36E  CEverQuest::Surname strcpy; size = gap to LootPacket
    loot_msg      LootPacket;             // +0x384  CLootWnd::RequestLootSlot parks the request here while it asks; ProcessYes sends it; ends exactly at the class size

};                                                                // 0x390 bytes

// The confirmation dialog: CDisplay::InitCharSelectUI 0x004a5f85 and InitGameUI 0x004a60b5 news it here (Zeal has
// CConfirmationDialog at the same address). An alias, so the link name stays g_0x0063d5d4.
#define g_pConfirmationDialog g_0x0063d5d4   // 0x0063d5d4

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CConfirmationDialog* g_0x0063d5d4;   // g_pConfirmationDialog

#endif // CCONFIRMATIONDIALOG_H
