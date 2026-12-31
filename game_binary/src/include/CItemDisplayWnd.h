// CItemDisplayWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00423331 calls the CSidlScreenWnd ctor); `new 0x23c`; vtable 0x005e5a98.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CITEMDISPLAYWND_H
#define CITEMDISPLAYWND_H

class EQ_Equipment;
#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "EQ_Item.h"

class CTextureAnimation;
class CXWnd;
class EQ_Item;   // the definer's own type
class CStmlWnd;
class CButtonWnd;
class CItemDisplayWnd : public CSidlScreenWnd {   // vtable 0x005e5a98
public:
    void SetItem(EQ_Item* item, char flag);   // 0x00423640
    void SetSpell(int spellId, char hasDescription, int param_3);   // 0x00425957
    CItemDisplayWnd(int* parent);
    void UpdateStrings();                                                     // 0x0042359a
    void GetSizeString(int, char*);                                           // 0x00425130 (MMOBUGS's list's name; ours: GetItemSizeDescription)
    CXStr CreateRaceString(EQ_Equipment*);                                            // 0x0042516a (Mac's, PPC's and MMOBUGS's list's name; ours: GetRaceCompatibilityString)
    CXStr CreateClassString(EQ_Equipment*);                                  // 0x0042534c (Mac's, PPC's and MMOBUGS's list's name; ours: GetClassThreeLetterCode, eqgame.h:242's)
    CXStr CreateMealSizeString(EQ_Equipment*);                               // 0x0042553a (Mac's, PPC's and MMOBUGS's list's name; ours: GetItemLevelDescription)
    CXStr CreateModString(EQ_Equipment*, int, int, int*);                             // 0x004256b7
    static CXStr CreateEquipmentStatusString(EQ_Item*);                        // 0x004257ce (MMOBUGS's list's name, class and type, EQClasses.h:2517; Mac's and PPC's free function CreateEquipmentStatusString(EQ_Equipment*); ours was a free function of that name)
    virtual void Activate();                                                  // 0x00423606 (CItemDisplayWnd's own virtual, vtable slot 65 +0x104)
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);          // 0x00425d69 (override of CXWnd::HandleKeyboardMsg; vtable slot 26)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00425cf6 (override of CSidlScreenWnd::WndNotification; vtable slot 33)
    virtual void Deactivate();                                                // 0x0042362b (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x00416d99 (vtable slot 43: eqgame's shared CXWnd::OnProcessFrame tail, folded)

    virtual ~CItemDisplayWnd();                                               // 0x00423504 (deleting 0x004234e8)

    CStmlWnd*          ItemDescription;  // +0x134  GetChildItem("ItemDescription"), xml STMLbox (the ctor sets its BaseOffset)
    char               Unknown138[0x4];  // +0x138  no access found
    CButtonWnd*        IconButton;       // +0x13C  GetChildItem("IconButton"); SetItem and SetSpell set its ButtonTemplate textures (Normal, NormalDecal)
    unsigned char      IsActivated;      // +0x140  Zeal: 1 if activated, 0 if deactivated
    char               Unknown141[0x3];  // +0x141  no access found
    CXStr              DisplayText;      // +0x144  Zeal: the item name is the title text
    CXStr              WindowTitle;      // +0x148  Zeal: the item stats text
    EQ_Item            Item;             // +0x14C  Zeal; SetItem copies the item header (0xE4 bytes); WndNotification links it into chat (ID, Name)
    unsigned char      ItemValid;        // +0x230  Zeal: Set to 1 if Item was populated in SetItem() else 0.
    char               Unknown231[0x3];  // +0x231  no access found
    CTextureAnimation* SpellIcons;       // +0x234  ctor FindAnimation("A_SpellIcons"); SetSpell
    CTextureAnimation* DragItem;         // +0x238  ctor FindAnimation("A_DragItem"); SetItem

};                                                                // 0x23C bytes

#define g_pItemDisplayWnd      g_0x0063d5e0   // 0x0063d5e0  new CItemDisplayWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CItemDisplayWnd* g_0x0063d5e0;   // g_pItemDisplayWnd

#endif // CITEMDISPLAYWND_H
