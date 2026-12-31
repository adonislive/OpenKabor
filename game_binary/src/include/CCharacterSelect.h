// CCharacterSelect.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0040ee62 calls the CSidlScreenWnd ctor); `new 0x180`; vtable 0x005e43b4.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCHARACTERSELECT_H
#define CCHARACTERSELECT_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class EQPlayer;
class CXWnd;
class CExploreModeWnd;
class CCharacterSelect : public CSidlScreenWnd {   // vtable 0x005e43b4
public:
    static void __stdcall SwitchModel(EQPlayer* player, unsigned char gender, short race, unsigned char face, unsigned char klass);
    void EnterWorld();   // 0x0040f391
    CCharacterSelect(int*);
    void Init();                                                              // 0x0040f068 (MMOBUGS's list's name, by elimination; ours: AlternateBackgroundAvailable. Not a base virtual)
    void EnableButtons(bool);                                                 // 0x0040f1f1 (MMOBUGS's list's name and bool; ours: SetButtonsEnabledState, char)
    void Quit();                                                              // 0x0040f3e0 (Mac's, PPC's and MMOBUGS's list's name; ours: ActivateBackButton)
    void EnterExplorationMode();                                              // 0x0040f3f2
    void LeaveExplorationMode();                                              // 0x0040f445
    int IsValidCharacterSelected();                                           // 0x0040f4b0
    int IsEmptyCharacterSlot(int);                                            // 0x0040f4c6 (MMOBUGS's list's name; ours: IsCharacterSlotEmpty_impl, a free __stdcall function)
    int NumberOfCharacters();                                                 // 0x0040f4ef (Mac's, PPC's and MMOBUGS's list's name; ours: CountAvailableCharacters)
    unsigned char IsEvil(int, int, int);                                      // 0x0040f511 (PPC's and MMOBUGS's list's name; unsigned char: MMOBUGS's list; ours: IsSpecialLocationRequired_impl, a free __stdcall function returning int)
    void SelectCharacter(int, int);                                           // 0x0040f56d
    void SetLoadZonePlayerLocation();                                         // 0x0040f858 (Mac's, PPC's and MMOBUGS's list's name; ours: SetCharacterPositionInSelectScreen)
    void DeleteCharacter();                                                   // 0x0040f93e
    void UpdateButtonNames();                                                 // 0x0040f9c0
    void SetLocationByClass(EQPlayer*, bool, int);                                // 0x0040fa3a (bool: Mac, PPC and MMOBUGS's list; ours was char)
    void CreateExplorationModePlayers();                                      // 0x0040fc71
    void RemoveExplorationModePlayers();                                      // 0x0040fd65 (MMOBUGS's list's name; ours: RemoveNonSelectedCharacters)
    void SetRoomLocationByIndex(int, EQPlayer*);                                  // 0x0040fdcb
    void Activate();                                                          // 0x0040f0d9 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x0040f1b6 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0040f278 (override of CSidlScreenWnd::WndNotification)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw, vtable +0x0c; eqgame folds it with the return-0 function there -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x0040f23b (override of CXWnd::OnProcessFrame; vtable +0xac)

    virtual ~CCharacterSelect();                                              // 0x0040f019 (deleting 0x0040effd)

    unsigned char Activated;              // +0x134  Zeal: Set to 1 when activated and 0 in Deactivate().
    char          Unknown135[0x3];        // +0x135  no access found
    CXWnd*        ExploreButton;          // +0x138  GetChildItem("Explore_Button")
    CXWnd*        RotateButton;           // +0x13C  GetChildItem("Rotate_Button")
    CXWnd*        CharButton[8];          // +0x140  GetChildItem("Char%d_Button")
    CXWnd*        EnterWorldButton;       // +0x160  GetChildItem("Enter_World_Button")
    CXWnd*        DeleteButton;           // +0x164  GetChildItem("Delete_Button")
    CXWnd*        QuitButton;             // +0x168  GetChildItem("Quit_Button")
    CExploreModeWnd* ExploreModeWnd;      // +0x16C  Zeal; the ctor news it; Enter / LeaveExplorationMode activate and deactivate it; the dtor deletes it
    unsigned char Rotate;                 // +0x170  Zeal
    unsigned char Explore;                // +0x171  Zeal
    unsigned char LocationByClass;        // +0x172  Zeal
    unsigned char NewCharacterRequested;  // +0x173  WndNotification sets it when an empty slot is clicked; DoCharacterSelection clears it and runs DoNewCharacterCreation
    int           SelectIndex;            // +0x174  Zeal: Set to 0xffffffff (-1) at ActivateStart().
    int           BackButtonActive;       // +0x178  our local name backButtonActive; 1 reads, 3 writes: CEverQuest_DoCharacterSelection 0x0053b9cf, Init 0x0040f068
    int           EnterWorldRequested;    // +0x17C  DoCharacterSelection enters the world while set, then clears it

};                                                                // 0x180 bytes

#define g_pCharacterSelect     g_0x0063d5d8   // 0x0063d5d8  new CCharacterSelect

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CCharacterSelect* g_0x0063d5d8;   // g_pCharacterSelect

#endif // CCHARACTERSELECT_H
