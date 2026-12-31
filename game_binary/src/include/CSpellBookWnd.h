// CSpellBookWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0043412e calls the CSidlScreenWnd ctor); `new 0x23c`; vtable 0x005e6e48.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CSPELLBOOKWND_H
#define CSPELLBOOKWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CXWnd;
class CTextureAnimation;
class CStaticTextTemplate;
class CSpellBookWnd : public CSidlScreenWnd {   // vtable 0x005e6e48
public:
    CSpellBookWnd(int*);
    int HandleKeys(unsigned int, bool);                                       // 0x004346af
    void HandleRightClickOnSpell(int);                                        // 0x004347a1
    void StartSpellMemorizationDrag(int, CButtonWnd*);                       // 0x004348f8
    bool BeginMemorize(int, int, bool);                                       // 0x00434a05
    void FinishMemorizing(int, int);                                          // 0x00434b38
    int GetSpellMemTicksLeft();                                               // 0x00434c05
    void StartSpellScribe(int);                                               // 0x00434da1
    void FinishScribing(int, int);                                            // 0x0043501f
    int GetSpellScribeTicksLeft();                                            // 0x004350b9
    void SwapSpellBookSlots(int, int);                                        // 0x004351b9
    void DisplaySpellInfo(CXWnd*);                                            // 0x00435234 (Zeal's name; MMOBUGS's list: HandleSpellInfoDisplay(CXWnd*))
    void DisplaySpellInfo(int);                                               // 0x0043525a (MMOBUGS's list's and Mac's name, the by-slot overload of 0x00435234; ours: DisplaySpellDetails)
    void TurnToPage(int);                                                     // 0x004352c8
    void UpdateSpellBookDisplay();                                            // 0x004352ff
    void StopSpellBookAction();                                               // 0x00435531
    void GetSpellDeletionConfirmation(int);                                   // 0x004355c0 (Mac's, PPC's and MMOBUGS's list's name; ours: ConfirmSpellMemorization)
    void RequestSpellDeletion(int);                                           // 0x004356a1
    void DeleteSpellFromBook(int, int);                                       // 0x004356d9
    void Activate();                                                          // 0x0043441f
    void Init();                                                              // 0x004343e7 (MMOBUGS's list's name; ours: InitDisplay. Resets the selection / memorize / scribe state, then UpdateSpellBookDisplay 0x004352ff)
    void HandleLeftClickOnSpell(int slot);                                            // 0x0043472e (MMOBUGS's list's name; ours: HandleSpellSlotClick): a left click on a spell slot -- scribe the cursor's scroll, else drag the spell to memorize

    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x004345cb (override of CSidlScreenWnd::WndNotification; vtable slot 33)
    virtual void Deactivate();                                                // 0x0043450a (override of CXWnd::Deactivate; vtable slot 34)
    virtual int OnProcessFrame();                                             // 0x00434554 (override of CXWnd::OnProcessFrame; vtable slot 43)
    virtual ~CSpellBookWnd();                                                 // 0x00434387

    unsigned char Activated;             // +0x134  Zeal: Set to 1 when activated and 0 in Deactivate().
    char          Unknown135[0x3];       // +0x135  no access found
    int           SpellBookIndex;        // +0x138  Zeal
    int           SelectedSpell;         // +0x13C  our local SelectedSpell; HandleRightClickOnSpell stores page * 8 + slot, the next right click swaps; SwapSpellBookSlots clears it to -1
    int           MemorizingSpellIndex;  // +0x140  Zeal
    int           MemorizingSpellId;     // +0x144  Zeal
    int           MemTicksLeft;          // +0x148  Zeal
    int           ScribeIndex;           // +0x14C  Zeal: Unsure.
    int           ScribeTicksLeft;       // +0x150  Zeal
    unsigned char CachedSittingState;    // +0x154  Zeal; a byte: Activate stores 0 / 1, Deactivate tests it
    char          Unknown155[0x3];       // +0x155  no access found
    int           Timestamp;             // +0x158  Zeal: Used in process frame to trigger StopSpellBookAction.
    CTextureAnimation* TextureAnim[16];  // +0x15C  our local m_textureAnim[16]; the ctor copies A_SpellIcons into each and gives it to Spell[i] as its decal; the dtor deletes them
    CTextureAnimation* AnimBase;         // +0x19C  our local name m_animBase; ctor FindAnimation("A_SpellBookSlot"); UpdateSpellBookDisplay gives it to each Spell[i] as its Normal texture
    CButtonWnd*   Spell[16];             // +0x1A0  GetChildItem("SBW_Spell%d"), xml Button
    CButtonWnd*   PageDownButton;        // +0x1E0  GetChildItem("SBW_PageDown_Button"), xml Button
    CButtonWnd*   PageUpButton;          // +0x1E4  GetChildItem("SBW_PageUp_Button"), xml Button
    CButtonWnd*   MemPage0Button;        // +0x1E8  GetChildItem("SBW_MemPage0_Button"), xml Button
    CButtonWnd*   MemPage1Button;        // +0x1EC  GetChildItem("SBW_MemPage1_Button"), xml Button
    CXWnd*        DoneButton;            // +0x1F0  GetChildItem("DoneButton")
    CStaticTextTemplate* LeftPageNumber;   // +0x1F4  GetSidlPiece("SBW_LeftPageNum"); UpdateSpellBookDisplay prints page + 1
    CStaticTextTemplate* RightPageNumber;  // +0x1F8  GetSidlPiece("SBW_RightPageNum"); UpdateSpellBookDisplay prints page + 2
    CStaticTextTemplate* SpellName[16];    // +0x1FC  GetSidlPiece("SBW_SpellName%d") (our local m_sidlPiece); UpdateSpellBookDisplay writes each slot's spell name
};                                                                // 0x23C bytes

#define g_pSpellBookWnd        g_0x0063d64c   // 0x0063d64c  new CSpellBookWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CSpellBookWnd* g_0x0063d64c;   // g_pSpellBookWnd

#endif // CSPELLBOOKWND_H
