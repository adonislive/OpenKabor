// CRaidWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042fc89 calls the CSidlScreenWnd ctor); `new 0x1fc`; vtable 0x005e6828.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CRAIDWND_H
#define CRAIDWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CLabel;
class CListWnd;
class CRaidWnd : public CSidlScreenWnd {   // vtable 0x005e6828
public:
    CRaidWnd(int* parent);
    void Init();                                                              // 0x0042ff98 (MMOBUGS's list's name; ours: BBB)
    void Activate();                                                          // 0x0042ffbc
    void AddPlayertoList(char*, char*, char*, char*, int, short, bool);       // 0x0042fffa
    void RemovePlayerFromList(char*, int);                                    // 0x004305fc
    void SetRaidCount(int);                                                   // 0x00430762
    void ClearPlayerList();                                                   // 0x004307eb
    void AddSeparator();                                                      // 0x00430946 (MMOBUGS's list's name; ours: AddEmptyGroupSeparatorRow)
    void SetRaidMemberRank(const char*, const char*, int);                    // 0x00430982
    void ChangePosition(char*, int, int, short, bool);                        // 0x00430a5f
    void ChangeRaidGroupLeader(char*, int, char*);                            // 0x00430d30
    void UpdateMemberName(char*, char*, int);                                 // 0x0043130a (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateRaidWindowDisplay)
    void SetRaidTarget(char*, int, char*, int);                               // 0x004313e2 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateRaidTargetHighlight)
    void UpdateLevelAverage(int);                                             // 0x00431482 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateRaidWindowLevelDisplay)
    void UpdateButtons();                                                     // 0x00431544 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateRaidWindowUI)
    void InitializeClassColors();                                             // 0x0043182f (Mac's, PPC's and MMOBUGS's list's name; ours: LoadClassColors)
    void SetPlayerClassColor(int, short, int);                                // 0x004318d0 (Mac's, PPC's and MMOBUGS's list's name, the by-row overload of 0x004319cb; ours: SetPlayerClassColor_)
    void SetPlayerClassColor(char*, short, int);                              // 0x004319cb
    void SetClassColor(int, unsigned long);                                   // 0x00431af5
    void ResortRaidGroupList(int, int);                                       // 0x00431b10
    int FindOpenIndexInGroup(int);                                            // 0x00431d0a (Mac's and MMOBUGS's list's name; ours: FindEmptyRaidListItem)
    int FindIndexNotInGroupList(char*);                                       // 0x00431d89
    int FindPlayerIndexInGroup(char*, int);                                   // 0x00431e43
    virtual void Deactivate();                                                // 0x0042ffe1 (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x00431502 (override of CXWnd::OnProcessFrame)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x004316ae (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;                  // +0x134  Activate sets it; AddPlayertoList tests it; our local isActive. Zeal says ToggleState
    char          Unknown135[0x3];            // +0x135  no access found
    CListWnd*     PlayerList;                 // +0x138  GetChildItem("RAID_PlayerList"), xml Listbox
    CLabel*       PlayerListLabel;            // +0x13C  GetChildItem("RAID_PlayerListLabel"), xml Label
    CListWnd*     NotInGroupPlayerList;       // +0x140  GetChildItem("RAID_NotInGroupPlayerList"), xml Listbox
    CLabel*       NotInGroupPlayerListLabel;  // +0x144  GetChildItem("RAID_NotInGroupPlayerListLabel"), xml Label
    CLabel*       PlayerCountLabel;           // +0x148  GetChildItem("RAID_PlayerCountLabel"), xml Label
    CLabel*       LevelAverageLabel;          // +0x14C  GetChildItem("RAID_LevelAverageLabel"), xml Label
    CButtonWnd*   RaidInviteButton;           // +0x150  GetChildItem("Raid_InviteButton"), xml Button
    CButtonWnd*   RaidDisbandButton;          // +0x154  GetChildItem("Raid_DisbandButton"), xml Button
    CButtonWnd*   RaidAcceptButton;           // +0x158  GetChildItem("Raid_AcceptButton"), xml Button
    CButtonWnd*   RaidDeclineButton;          // +0x15C  GetChildItem("Raid_DeclineButton"), xml Button
    CButtonWnd*   RaidMakeLeaderButton;       // +0x160  GetChildItem("Raid_MakeLeaderButton"), xml Button
    CButtonWnd*   RaidOptionsButton;          // +0x164  GetChildItem("Raid_OptionsButton"), xml Button
    CButtonWnd*   RaidAddLooterButton;        // +0x168  GetChildItem("Raid_AddLooterButton"), xml Button
    CButtonWnd*   RaidRemoveLooterButton;     // +0x16C  GetChildItem("Raid_RemoveLooterButton"), xml Button
    int           ClassColors[15];            // +0x170  Zeal: D3DCOLOR colors (not in class_id order).
    int           LastUpdateTime;             // +0x1AC  our local name lastUpdateTime; the ctor 0x0042fc89 zeroes it (when the window has its SidlPiece); OnProcessFrame 0x00431502 calls UpdateButtons 0x00431544 once more than 250 ms have passed since this time, then stores the frame timer here
    char          Unknown1B0[0x48];           // +0x1B0  no access found
    unsigned char Unknown1F8;                 // +0x1F8  the ctor 0x0042fc89 zeroes it (when the window has its SidlPiece); nothing else in our code uses it by name
    char          Unknown1F9[0x3];            // +0x1F9  no access found

};                                                                // 0x1FC bytes

#define g_pRaidWnd             g_0x0063d618   // 0x0063d618  new CRaidWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CRaidWnd* g_0x0063d618;   // g_pRaidWnd

#endif // CRAIDWND_H
