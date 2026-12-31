// CTrainWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00439f9c calls the CSidlScreenWnd ctor); `new 0x7b0`; vtable 0x005e7480.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CTRAINWND_H
#define CTRAINWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CListWnd;
struct TrainSkillEntry {   // one row of the trainer's skill list (12 bytes; SwapSkill 0x0043a829 swaps rows whole)
    int SkillId;        // +0x0  skill id; a language is 100 + its index (SetGMData)
    int TrainerLevel;   // +0x4  the guildmaster's level in it (SetGMData; 100 for a language); Train passes it to BitchCanTrain, which trains while the player's level is below it
    int Cost;           // +0x8  CostToTrain's price (UpdateSkill); UpdateRight enables Train when the player's money covers it
};

class CTrainWnd : public CSidlScreenWnd {   // vtable 0x005e7480
public:
    CTrainWnd(int* parent);
    void UpdateRight();                                                       // 0x0043a4a0
    void UpdateAll(bool);                                                     // 0x0043a738 (bool: Mac, PPC, MMOBUGS's list)
    char* GetSkillOrLanguageName(int);                                        // 0x0043a7d2 (char*, as MMOBUGS's list types it)
    int GetSkillOrLanguageValue(int);                                         // 0x0043a805
    void SwapSkill(int, int);                                                 // 0x0043a829 (MMOBUGS's list's name; ours: SwapArrayElements)
    void SortNames(int);                                                      // 0x0043a877
    void SortSkillsByValue(int);                                              // 0x0043a929
    void UpdateSkill(int);                                                    // 0x0043a9e5
    void SetGMData(short*, unsigned char*, float);                            // 0x0043ad3d
    void Train();                                                             // 0x0043ae1d
    void Activate();                                                          // 0x0043a210 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x0043a246 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0043a33e (override of CSidlScreenWnd::WndNotification)
    virtual int OnProcessFrame();                                             // 0x0043a2d4 (override of CXWnd::OnProcessFrame; vtable slot 43)

    unsigned char Activated;        // +0x134  our local name bVisible; 3 reads, 3 writes: CTrainWnd, Activate
    char          Unknown135[0x3];  // +0x135  no access found
    unsigned int  UpdateTime;       // +0x138  OnProcessFrame 0x0043a2d4 (the next guild-master distance check)
    char          Unknown13C[0x4];  // +0x13C  no access found
    CXWnd*        TrainButton;      // +0x140  GetChildItem("TrainButton")
    CXWnd*        DoneButton;       // +0x144  GetChildItem("DoneButton")
    CXWnd*        ExpLabel;         // +0x148  GetChildItem("ExpLabel")
    CXWnd*        MoneyLabel;       // +0x14C  GetChildItem("MoneyLabel")
    CXWnd*        PracticeLabel;    // +0x150  GetChildItem("PracticeLabel")
    CXWnd*        PracticeCount;    // +0x154  GetChildItem("PracticeCount")
    CXWnd*        CoinCount[4];     // +0x158  GetChildItem("CoinCount%d")
    CListWnd*     SkillList;        // +0x168  GetChildItem("SkillList"), a list box
    TrainSkillEntry Skills[132];     // +0x16C  SetGMData: 100 skills then 32 languages; ends exactly at NumSkills
    int           NumSkills;        // +0x79C  our local name numSkills; 14 reads, 3 writes: SetGMData, SortNames
    float         CostValue;        // +0x7A0  SetGMData parameter; passed to CostToTrain
    int           SortNameParam;    // +0x7A4  our local name sortNameParam; 2 reads, 2 writes: WndNotification, CTrainWnd
    int           SortValueParam;   // +0x7A8  our local name sortValueParam; 1 reads, 1 writes: CTrainWnd, WndNotification
    unsigned char SortByName;       // +0x7AC  our local name sortByName; 1 reads, 3 writes: WndNotification, CTrainWnd
    char          Unknown7AD[0x3];  // +0x7AD  no access found

    virtual ~CTrainWnd();                                                 // 0x0043a205 (deleting 0x0043a1e9)
};                                                                // 0x7B0 bytes

#define g_pTrainWnd            g_0x0063d5f4   // 0x0063d5f4  new CTrainWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CTrainWnd* g_0x0063d5f4;   // g_pTrainWnd

#endif // CTRAINWND_H
