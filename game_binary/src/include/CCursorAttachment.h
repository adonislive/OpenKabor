// CCursorAttachment.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00418840 calls the CSidlScreenWnd ctor); vtable 0x005e4c44.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCURSORATTACHMENT_H
#define CCURSORATTACHMENT_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CTextureAnimation;
class CSpellGemWnd;
class CStaticAnimationTemplate;
class CTextureFont;
class CCursorAttachment : public CSidlScreenWnd {   // vtable 0x005e4c44
public:
    bool RemoveAttachment();   // 0x00419474 (bool: MMOBUGS's list; ours was char)
    bool IsOkToActivate(int);   // 0x00419444 (bool: MMOBUGS's list; ours was char)
    virtual ~CCursorAttachment();
    CCursorAttachment(int* parent);
    void Activate(CTextureAnimation*, int, int, int);                         // 0x00418abb (CTextureAnimation*: Mac, PPC, MMOBUGS's list; ours was TexAnim*, an empty stand-in)
    void Init();                                                              // 0x00418aac (MMOBUGS's list's name; ours: InitializeCursorAttachmentState. Not a base virtual)
    void DrawButtonText();                                                    // 0x00419176 (Mac's and MMOBUGS's list's name; ours: DrawCursorAttachmentBackground)
    void DrawQuantity();                                                      // 0x00419261 (Mac's, PPC's and MMOBUGS's list's name; ours: DrawCursorAttachmentText)
    virtual void Deactivate();                                                // 0x00419147 (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x00419396 (override of CXWnd::OnProcessFrame)
    virtual int Draw();                                                       // 0x00419163 (override of CXWnd::Draw; vtable +0x0c)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x005586ed (override of CSidlScreenWnd::WndNotification, vtable +0x84; return 0 -- defined in that file as a fold)

    unsigned char Activated;        // +0x134  our local name bActive; 9 reads, 3 writes: CHotButtonWnd_WndNotification, CCursorAttachment
    char          Unknown135[0x3];  // +0x135  no access found
    int           AttachType;       // +0x138  our local name attachType; 11 reads, 2 writes: CCastSpellWnd_HandleSpellLeftClick 0x0040a4f5, Init 0x00418aac
    int           Index;            // +0x13C  Activate parameter index; CHotButtonWnd and CCastSpellWnd read it
    int           Quantity;         // +0x140  Activate 0x00418abb parameter; DrawQuantity 0x00419261 draws it when >= 1
    CXStr         ButtonText;       // +0x144  Activate 0x00418abb clears it; DrawButtonText 0x00419176 draws it with ButtonFont
    CTextureFont* ButtonFont;       // +0x148  ctor 0x00418840 new font size 2; DrawButtonText 0x00419176 draws ButtonText with it
    CStaticAnimationTemplate* Anim;   // +0x14C  ctor GetSidlPiece("CA_Anim"), new CTextureAnimation as its Animation; Activate sets the icon on it
    CStaticAnimationTemplate* Anim2;  // +0x150  ctor GetSidlPiece("CA_Anim2"), new CTextureAnimation as its Animation; Activate copies Anim into it
    CSpellGemWnd* SpellGem;         // +0x154  GetChildItem("CA_SpellGem"), xml SpellGem
    CTextureFont* QuantityFont;     // +0x158  ctor 0x00418840 new font size 1; DrawQuantity 0x00419261 draws Quantity with it
};

#define g_pCursorAttachment    g_0x0063d640   // 0x0063d640  new CCursorAttachment

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CCursorAttachment* g_0x0063d640;   // g_pCursorAttachment

#endif // CCURSORATTACHMENT_H
