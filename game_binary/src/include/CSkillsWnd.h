// CSkillsWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0043273a calls the CSidlScreenWnd ctor); `new 0x354`; vtable 0x005e6b3c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSKILLSWND_H
#define CSKILLSWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CListWnd;
class CSkillsWnd : public CSidlScreenWnd {   // vtable 0x005e6b3c
public:
    CSkillsWnd(int* parent);
    void SkillImproveOccurred(int);                                           // 0x00432909
    void UpdateAll();                                                         // 0x0043297e
    void UpdateSkill(int);                                                    // 0x004329d6
    void Activate();                                                          // 0x0043287a (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00432943 (override of CSidlScreenWnd::WndNotification)
    virtual void Deactivate();                                                // 0x00419e3c (vtable slot 34: eqgame's shared Deactivate, folded)

    unsigned char Activated;        // +0x134  our local name bActive; Activate 0x0043287a sets it; the ctor 0x0043273a zeroes it; SkillImproveOccurred 0x00432909, CInventoryWnd::WndNotification 0x004216d7 (the Skills button) and CDisplay::NewUIProcessEscape 0x004a7a7c read it
    char          Unknown135[0x3];  // +0x135  no access found
    int           SkillCount;       // +0x138  our local name skillCount; the ctor 0x0043273a zeroes it; Activate 0x0043287a sets it; SkillImproveOccurred 0x00432909 and UpdateAll 0x0043297e read it
    int           SkillIds[132];    // +0x13C  Activate memset 0x84 * 4 then fills it; UpdateSkill and SkillImproveOccurred search it
    CListWnd*     SkillList;        // +0x34C  GetChildItem("SkillList"), a list box
    CXWnd*        DoneButton;       // +0x350  GetChildItem("DoneButton")

    virtual ~CSkillsWnd();                                                // 0x0043286f (deleting 0x00432853)
};                                                                // 0x354 bytes

#define g_pSkillsWnd           g_0x0063d5f8   // 0x0063d5f8  new CSkillsWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CSkillsWnd* g_0x0063d5f8;   // g_pSkillsWnd

#endif // CSKILLSWND_H
