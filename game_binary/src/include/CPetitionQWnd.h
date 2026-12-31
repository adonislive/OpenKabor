// CPetitionQWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0042d1ca calls the CSidlScreenWnd ctor); `new 0xb58`; vtable 0x005e6314.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CPETITIONQWND_H
#define CPETITIONQWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "Packets.h"   // petitionQtype, message 0x418E

class CXWnd;
class CListWnd;
class CStmlWnd;
class CEditWnd;
class CButtonWnd;
class CPetitionQWnd : public CSidlScreenWnd {   // vtable 0x005e6314
public:
    void ClearCurrentPetition();   // 0x0042e2a0 (MMOBUGS's list's ClearCurrentPet, its last word spelled out; ours: FillFields, Mac's and PPC's name for 0x0042e2e8)
    void FillFields();   // 0x0042e2e8 (Mac's, PPC's and MMOBUGS's list's name; ours: ShowPetition. Shows the petition record in the child windows; ClearCurrentPetition 0x0042e2a0 and CheckedOut 0x0042e20c call it)
    CPetitionQWnd(int* parent);
    void UpdatePetitions();                                                   // 0x0042d60b
    void SetPriorityDisplay();                                                // 0x0042df16
    void AddGMText();                                                         // 0x0042e021
    void CheckedOut(const petitionQtype*, int);                               // 0x0042e20c
    void UndoCheckout();                                                      // 0x0042e24a
    void SetButtonsForPetition(bool, bool);                                   // 0x0042e5a4
    void LogPetitionText();                                                   // 0x0042e641 (Mac's, PPC's and MMOBUGS's list's name; ours: LogPetitionTex)
    char* GetCurrentPetitionersName();                                        // 0x0042e727
    void Activate();                                                          // 0x0042d7c8 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x0042d81d (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042d853 (override of CSidlScreenWnd::WndNotification; vtable slot 33)

    virtual ~CPetitionQWnd();                                                 // 0x0042d5ca

    unsigned char Activated;                 // +0x134  our local name isActive; 2 reads, 3 writes: CPetitionQWnd, Activate
    char          Unknown135[0x3];           // +0x135  no access found
    CListWnd*     PetitionList;              // +0x138  GetChildItem("PetitionList"); a list (UpdatePetitions fills it)
    CXWnd*        PetitionTotal;             // +0x13C  GetChildItem("PetitionTotal")
    CXWnd*        CheckOutButton;            // +0x140  GetChildItem("CheckOutButton")
    CStmlWnd*     UserText;                  // +0x144  GetChildItem("UserText"); STML text (LogPetitionText reads it with GetSTMLText)
    CStmlWnd*     GMText;                    // +0x148  GetChildItem("GMText"); STML text (AddGMText: SetSTMLText)
    CEditWnd*     GMInput;                   // +0x14C  GetChildItem("GMInput") 0x00570320; an edit box (AddGMText 0x0042e021: GetSTMLSafeText 0x005a4590)
    CXWnd*        AddGMTextButton;           // +0x150  GetChildItem("AddGMTextButton")
    CXWnd*        InquireButton;             // +0x154  GetChildItem("InquireButton")
    CButtonWnd*   LogBugButton;              // +0x158  GetChildItem("LogBugButton"); 0x0042e2e8 SetCheck
    CButtonWnd*   LogFeedbackButton;         // +0x15C  GetChildItem("LogFeedbackButton"); 0x0042e2e8 SetCheck
    CButtonWnd*   LogGuideButton;            // +0x160  GetChildItem("LogGuideButton"); 0x0042e2e8 SetCheck
    CXWnd*        DecreasePriorityButton;    // +0x164  GetChildItem("DecreasePriorityButton")
    CXWnd*        Priority;                  // +0x168  GetChildItem("Priority")
    CXWnd*        IncreasePriorityButton;    // +0x16C  GetChildItem("IncreasePriorityButton")
    CXWnd*        UserHandle;                // +0x170  GetChildItem("UserHandle")
    CXWnd*        LastGuide;                 // +0x174  GetChildItem("LastGuide")
    CXWnd*        CheckOuts;                 // +0x178  GetChildItem("CheckOuts")
    CXWnd*        Zone;                      // +0x17C  GetChildItem("Zone")
    CXWnd*        Character;                 // +0x180  GetChildItem("Character")
    CXWnd*        Level;                     // +0x184  GetChildItem("Level")
    CXWnd*        Class;                     // +0x188  GetChildItem("Class")
    CXWnd*        Race;                      // +0x18C  GetChildItem("Race")
    CXWnd*        CheckInButton;             // +0x190  GetChildItem("CheckInButton")
    CXWnd*        UndoCheckButton;           // +0x194  GetChildItem("UndoCheckButton")
    CXWnd*        DeleteButton;              // +0x198  GetChildItem("DeleteButton")
    CXWnd*        UnavailableButton;         // +0x19C  GetChildItem("UnavailableButton")
    CXWnd*        AvailableButton;           // +0x1A0  GetChildItem("AvailableButton")
    CXWnd*        Time;                      // +0x1A4  GetChildItem("Time")
    CXWnd*        UnavailableCount;          // +0x1A8  GetChildItem("UnavailableCount")
    petitionQtype Petition;                  // +0x1AC  message 0x418E's record (0x8AC bytes, GmText included, to +0xA58): CheckedOut 0x0042e20c copies it in, ClearCurrentPetition 0x0042e2a0 clears it, FillFields 0x0042e2e8 shows it, WndNotification 0x0042d853 and UndoCheckout 0x0042e24a send 0x419E / 0x419F / 0x41A0..0x41A3 from it (EQ_Guide::Petition is the same record in the old UI)
    char          SelectedNumber[0x40];      // +0xA58  UpdatePetitions strcmp with the petition numStr; Activate clears the first byte
    char          UnknownA98[0xC0];          // +0xA98  no access found
};                                                                // 0xB58 bytes

#define g_pPetitionQWnd        g_0x0063d6ac   // 0x0063d6ac  new CPetitionQWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CPetitionQWnd* g_0x0063d6ac;   // g_pPetitionQWnd

#endif // CPETITIONQWND_H
