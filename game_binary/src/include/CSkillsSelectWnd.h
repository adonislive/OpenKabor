// CSkillsSelectWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0043230f calls the CSidlScreenWnd ctor); `new 0x358`; vtable 0x005e6a30.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSKILLSSELECTWND_H
#define CSKILLSSELECTWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CListWnd;
class CXWnd;
class CSkillsSelectWnd : public CSidlScreenWnd {   // vtable 0x005e6a30
public:
    CSkillsSelectWnd(int* parent);
    void Refresh();                                                           // 0x00432486
    void UpdateAll();                                                         // 0x00432492
    void UpdateSkill(int);                                                    // 0x004324e6
    void SetTypesToDisplay(int);                                              // 0x004325c0
    virtual void Activate();                                                  // 0x004323fb (the class's own virtual, vtable slot 65 +0x104)
    virtual char IsActive();                                                  // 0x00432733 (slot 66 +0x108, declared after Activate: declaration order = slot order)
    virtual void Deactivate();                                                // 0x00432422 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00432444 (override of CSidlScreenWnd::WndNotification; vtable slot 33)

    virtual ~CSkillsSelectWnd();                                              // 0x004323e9 (deleting 0x004323cd)

    unsigned char Activated;          // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];    // +0x135  no access found
    CXWnd*        OwnerWnd;           // +0x138  WndNotification 0x00432444 forwards to it; CActionsWnd's ctor 0x004025c2 sets it to that window; the ctor 0x0043230f and the dtor 0x004323e9 clear it
    int           NumSkills;          // +0x13C  our local name numSkills; the ctor 0x0043230f zeroes it; SetTypesToDisplay 0x004325c0 sets it to the number of skills listed; UpdateAll 0x00432492 and UpdateSkill 0x004324e6 read it
    int           SkillIds[132];      // +0x140  our local skillIds[132]; ends exactly at +0x350
    CListWnd*     SkillSelectorList;  // +0x350  GetChildItem("SKSW_SkillSelectorList"), xml Listbox
    int           TypesToDisplay;     // +0x354  SetTypesToDisplay

};                                                                // 0x358 bytes

#define g_pSkillsSelectWnd     g_0x0063d5fc   // 0x0063d5fc  new CSkillsSelectWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CSkillsSelectWnd* g_0x0063d5fc;   // g_pSkillsSelectWnd

#endif // CSKILLSSELECTWND_H
