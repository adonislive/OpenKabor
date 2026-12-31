// CCharacterCreation.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0040ab77 calls the CSidlScreenWnd ctor); `new 0x3d4`; vtable 0x005e42b0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCHARACTERCREATION_H
#define CCHARACTERCREATION_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
class EQ_PC;   // pointer member +0x138 (dtor 0x0040b149)
class EQPlayer;   // SetPlayerAppearanceFromNewPC's spawn

class CButtonWnd;
class CEditWnd;
class CStmlWnd;
class CXWnd;
class CCharacterCreation : public CSidlScreenWnd {   // vtable 0x005e42b0
public:
    void SetPlayerAppearanceFromNewPC(EQPlayer* playerEntity, EQ_PC* characterData, bool flag);   // 0x0040c68b (the Mac signature)
    void SelectedClassButton(int classIndex);   // 0x0040c654 (MMOBUGS's list's name; ours: SetClassAndUpdateUI)
    void SelectedRaceButton(int raceIndex);   // 0x0040c61e (MMOBUGS's list's name; ours: SetRaceAndRandomizeCharacter)
    void UpdatePlayerFromNewPC();   // 0x0040c19f (MMOBUGS's list's name; ours: SetLoadZonePlayerLocation)
    void DoStatButton(int statIndex);   // 0x0040b41c (MMOBUGS's list's name; ours: MaxOutStatPoints)
    void DoNextButton();   // 0x0040b30a
    CCharacterCreation(int* parent);
    void Init();                                                              // 0x0040b19d (PPC's and MMOBUGS's list's name; ours: InitializeCharacterCreation. Not a base virtual)
    void Activate();                                                          // 0x0040b240
    void DoBackButton();                                                      // 0x0040b2e4
    void ActivateScreen(int);                                                 // 0x0040b6ae
    void RandomizeCharacter(bool, bool);                                      // 0x0040b976 (bool, bool: Mac, PPC and MMOBUGS's list; ours was char, char)
    void RandomizeFacialFeatures();                                           // 0x0040ba4e
    void InitStats(bool);                                                     // 0x0040bb75 (Mac's, PPC's and MMOBUGS's list's name; ours: InitializeCharacterStats)
    void InitNewPC();                                                         // 0x0040bc96 (Mac's, PPC's and MMOBUGS's list's name, by elimination; ours: UpdateDeitySelectionButtons)
    void InitStartingCities();                                                // 0x0040bd23 (Mac's, PPC's and MMOBUGS's list's name; ours: UpdateCitySelectionButtons)
    void SetNewPCDeityFromBtnIndex(int);                                      // 0x0040bf14
    void UpdateScreenZeroButtons(bool);                                       // 0x0040c21a (Mac's, PPC's and MMOBUGS's list's name and bool; ours: UpdateCharacterCreationUI_screenzerobuttons, char)
    int GetRaceButtonIndex(int);                                             // 0x0040c3f0 (MMOBUGS's list's name; ours: GetRaceIndexByID)
    int GetClassButtonIndex(int);                                              // 0x0040c40e (MMOBUGS's list's name; ours: GetClassIndexByID)
    bool IsLackingExpansion(bool, bool);                                      // 0x0040c42c (bool arguments: Mac, PPC and MMOBUGS's list; bool return: MMOBUGS's list only; ours was char (char, char))
    void SelectStartingCity(int);                                             // 0x0040c4e3 (Mac's, PPC's and MMOBUGS's list's name; ours: StartingCity)
    void HandleNameApprovalResponse(int);                                     // 0x0040c7a7
    void SubmitNameToWorld();                                                 // 0x0040c84f
    void FinalizeNewPCAndSendToWorld();                                       // 0x0040c966
    int* GetCharCreateText(char*, int, int, int, int);                        // 0x0040ccf2
    virtual void Deactivate();                                                // 0x0040b2b4 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0040b46f (override of CSidlScreenWnd::WndNotification)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw, vtable +0x0c; eqgame folds it with the return-0 function there -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x004076f8 (override of CXWnd::OnProcessFrame, vtable +0xac; eqgame folds it with CBazaarWnd::OnProcessFrame 0x004076f8 -- defined in that class's file)

    virtual ~CCharacterCreation();                                            // 0x0040b149

    unsigned char   IsInitialized;               // +0x134  our local name isInitialized; 4 reads, 3 writes: CCharacterCreation, Activate
    char            Unknown135[0x3];             // +0x135  no access found
    EQ_PC*          NewPC;                       // +0x138  our local pNewPC; 104 reads
    int             PreviousCityId;              // +0x13C  our local name previousCityId; 5 reads, 1 writes: InitStartingCities 0x0040bd23, SelectStartingCity 0x0040c4e3
    int             Deity;                       // +0x140  our local name deity; 8 reads, 1 writes: InitStartingCities 0x0040bd23, ActivateScreen 0x0040b6ae
    int             WaitingForNameApproval;      // +0x144  HandleNameApprovalResponse clears it; DoBackButton returns while set; behaviour name
    int             AvailablePoints;             // +0x148  our local name availablePoints; 5 reads, 7 writes: DoStatButton 0x0040b41c, WndNotification 0x0040b46f
    int             StatMin[7];                  // +0x14C  our local statMin[7]
    int             StatMaxValues[7];            // +0x168  our local statMaxValues[7]
    int             RaceIds[14];                 // +0x184  the ctor stores 2, 6, 8 ... 0x82, 4: the 14 race ids in alphabetical order; GetRaceButtonIndex (0x0040c3f0) searches it
    int             ClassIds[15];                // +0x1BC  the ctor stores 8, 0xF, 2 ...: the 15 class ids in alphabetical order; GetClassButtonIndex (0x0040c40e) searches it
    short*          StatPtrs[7];                 // +0x1F8  Init 0x0040b19d stores pointers into the new character from +0xA0; our local statPtrs[7]
    CSidlScreenWnd* CharacterCreationScreen[4];  // +0x214  GetChildItem("CharacterCreationScreen%d"), xml Screen
    CSidlScreenWnd* CharacterCreationScreen0a;   // +0x224  GetChildItem("CharacterCreationScreen0a"), xml Screen
    CSidlScreenWnd* CharacterCreationScreen0b;   // +0x228  GetChildItem("CharacterCreationScreen0b"), xml Screen
    CSidlScreenWnd* CharacterCreationScreen0c;   // +0x22C  GetChildItem("CharacterCreationScreen0c"), xml Screen
    CButtonWnd*     BackButton;                  // +0x230  GetChildItem("CC_Back_Button"), xml Button
    CButtonWnd*     NextButton;                  // +0x234  GetChildItem("CC_Next_Button"), xml Button
    CButtonWnd*     GetNameButton;               // +0x238  GetChildItem("CC0_Get_Name_Button"), xml Button
    CButtonWnd*     FaceButton;                  // +0x23C  GetChildItem("CC0_Face_Button"), xml Button
    CButtonWnd*     MaleButton;                  // +0x240  GetChildItem("CC0_Male_Button"), xml Button
    CButtonWnd*     FemaleButton;                // +0x244  GetChildItem("CC0_Female_Button"), xml Button
    CButtonWnd*     RaceButton[14];              // +0x248  GetChildItem("CC0_Race%d_Button"), xml Button
    CButtonWnd*     ClassButton[15];             // +0x280  GetChildItem("CC0_Class%d_Button"), xml Button
    CButtonWnd*     StatUpButton[7];             // +0x2BC  GetChildItem("CC0_Stat%d_Up_Button"), xml Button
    CButtonWnd*     StatDownButton[7];           // +0x2D8  GetChildItem("CC0_Stat%d_Down_Button"), xml Button
    CButtonWnd*     StatDisplayButton[7];        // +0x2F4  GetChildItem("CC0_Stat%d_Display_Button"), xml Button
    CButtonWnd*     StatButton[7];               // +0x310  GetChildItem("CC0_Stat%d_Button"), xml Button
    CButtonWnd*     PointsLeftButton;            // +0x32C  GetChildItem("CC0_Points_Left_Button"), xml Button
    CButtonWnd*     PointsLeftDisplayButton;     // +0x330  GetChildItem("CC0_Points_Left_Display_Button"), xml Button
    CEditWnd*       NameInput;                   // +0x334  GetChildItem("CC0_NameInput"), xml Editbox
    CXWnd*          RotateButton;                // +0x338  GetChildItem("Rotate_Button")
    CButtonWnd*     DeityButton[17];             // +0x33C  GetChildItem("CC1_Deity%d_Button"), xml Button
    CStmlWnd*       DeityDescription;            // +0x380  GetChildItem("CC1_DeityDescription"), xml STMLbox
    CButtonWnd*     CityButton[14];              // +0x384  GetChildItem("CC2_City%d_Button"), xml Button
    CStmlWnd*       CityText;                    // +0x3BC  GetChildItem("CC2_CityText"), xml STMLbox
    CStmlWnd*       WelcomeText;                 // +0x3C0  GetChildItem("CC3_WelcomeText"), xml STMLbox
    unsigned char   Rotate;                      // +0x3C4  RotateButton toggles it; DoNewCharacterCreation turns the view 3 degrees per update while set
    char            Unknown3C5[0x3];             // +0x3C5  no access found
    int             ReturnToCharSelect;          // +0x3C8  our local name returnToCharSelect; 1 reads, 4 writes: CEverQuest::DoNewCharacterCreation 0x0053ae99, Init 0x0040b19d
    int             CurrentScreen;               // +0x3CC  our local name currentScreen; 12 reads, 2 writes: ActivateScreen, DoNextButton
    unsigned char   Unknown3D0;                  // +0x3D0  Init 0x0040b19d stores 0; no reader
    char            Unknown3D1[0x3];             // +0x3D1  no access found
};                                                                // 0x3D4 bytes

#define g_pCharacterCreation   g_0x0063d63c   // 0x0063d63c  new CCharacterCreation

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CCharacterCreation* g_0x0063d63c;   // g_pCharacterCreation

#endif // CCHARACTERCREATION_H
