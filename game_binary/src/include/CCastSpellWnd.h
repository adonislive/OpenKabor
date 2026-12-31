// CCastSpellWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0040a192 calls the CSidlScreenWnd ctor); `new 0x160`; vtable 0x005e41ac.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCASTSPELLWND_H
#define CCASTSPELLWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CSpellGemWnd;
class CCastSpellWnd : public CSidlScreenWnd {   // vtable 0x005e41ac
public:
    void KeyMapUpdated();   // 0x0040ab1b
    void HandleSpellRightClick(int gemSlot);   // 0x0040a5f5 (Mac's, PPC's and MMOBUGS's list's name; ours: HandleSpellRightClick_MemorizeSpellFromGem)
    CCastSpellWnd(int* parent);
    void Init();                                                              // 0x0040a25f (MMOBUGS's list's name; ours: ResetSpellWindowState. Not a base virtual)
    void HandleSpellInfoDisplay(int);                                         // 0x0040a480 (Zeal's name at this address, Mac's and MMOBUGS's list's; ours: DisplaySpellInfoForGemSlot)
    void HandleSpellLeftClick(int);                                           // 0x0040a4f5
    void ForgetMemorizedSpell(int);                                           // 0x0040a662
    char IsBardSongPlaying();                                                 // 0x0040a74a (MMOBUGS's list's name, bool there; Zeal at this address, bool __cdecl(). Ours: IsBardCastingSpell, a free C function)
    void RefreshSpellGemButtons();                                            // 0x0040a7d3
    void UpdateSpellGems(int startIdx);                                       // 0x0040a8b7 (its Spell[8] gems' icon and tint)
    void UpdateSpellGemTooltips(int gemIndex);                                // 0x0040aa1d (the gems' tooltips)
    void SpellBookDeactivating();                                             // 0x0040ab09
    void Activate();                                                          // 0x0040a267 (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0040a32a (override of CSidlScreenWnd::WndNotification)
    virtual int PostDraw();                                                   // 0x0040a2a4 (override of CXWnd::PostDraw; vtable +0x10)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x0040a301 (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char Activated;        // +0x134  our local name bActive; 1 reads, 2 writes: CCastSpellWnd, Activate
    char          Unknown135[0x3];  // +0x135  no access found
    int           LastUpdate;       // +0x138  our local name lastUpdate; 1 reads, 1 writes: Init 0x0040a25f, OnProcessFrame 0x0040a301
    CSpellGemWnd* Spell[8];         // +0x13C  GetChildItem("CSPW_Spell%d"), xml SpellGem
    CButtonWnd*   SpellBook;        // +0x15C  GetChildItem("CSPW_SpellBook"), xml Button

};                                                                // 0x160 bytes

#define g_pCastSpellWnd        g_0x0063d648   // 0x0063d648  new CCastSpellWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CCastSpellWnd* g_0x0063d648;   // g_pCastSpellWnd

#endif // CCASTSPELLWND_H
