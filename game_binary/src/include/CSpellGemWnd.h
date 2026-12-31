// CSpellGemWnd.h -- shared class header.
// Base CXWnd (the ctor 0x005a5be0 calls the CXWnd ctor); `new 0x188`; vtable 0x005eb574.
// Members: the folder's definers, with Mac's / MMOBUGS's names and types (MMOBUGS EQClasses.h:4196-4221); the CXWnd
// overrides keep CXWnd's slot forms.
#ifndef CSPELLGEMWND_H
#define CSPELLGEMWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CSpellGemDrawTemplate.h"

class CTextureAnimation;
class CParamScreenPiece;   // SetAttributesFromSidl's parameter
class CSpellGemWnd : public CXWnd {   // vtable 0x005eb574
public:
    CSpellGemWnd(CXWnd* parentWnd, unsigned int windowId, CXRect rect, CTextureAnimation* background, CTextureAnimation* holder,   // 0x005a5be0
                 CTextureAnimation* highlight, int iconOffsetX, int iconOffsetY, unsigned long tint);   // 0x005a5be0 (Mac, MMOBUGS)
    explicit CSpellGemWnd(int);   // link-steering only, see its definition in 0x005a5be0
    void Init();   // 0x005a5d50 (the ctor 0x005a5be0 calls it)
    void SetCheck(char value);                                                // 0x005a6960 (MMOBUGS; sets BrightnessBoost when it differs; char on purpose, its file's note)
    void SetSpellIconIndex(int icon);                                         // 0x005a5f60 (Mac, MMOBUGS; our earlier name: SetSpellIcon): spellicon, textureIcon's cell
    void SetSpellGemTint(unsigned long);                                      // 0x005a5fa0 (Mac, MMOBUGS)
    void SetGemTintStage(int);                                                // 0x005a6020
    virtual int Draw();                                                       // 0x005a6050 (override of CXWnd::Draw)
    virtual int OnProcessFrame();                                             // 0x005a6390 (override of CXWnd::OnProcessFrame)
    virtual void SetAttributesFromSidl(CParamScreenPiece*);                                // 0x005a63f0 (override of CXWnd::SetAttributesFromSidl)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005a6480 (override of CXWnd::HandleLButtonUp)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x005a6530 (override of CXWnd::HandleLButtonDown)
    virtual int HandleLButtonHeld(int, int, unsigned int);                    // 0x005a65e0 (override of CXWnd::HandleLButtonHeld)
    virtual int HandleLButtonUpAfterHeld(int, int, unsigned int);             // 0x005a6660 (override of CXWnd::HandleLButtonUpAfterHeld)
    virtual int HandleRButtonDown(int, int, unsigned int);                    // 0x005a6700 (override of CXWnd::HandleRButtonDown)
    virtual int HandleRButtonUp(int, int, unsigned int);                      // 0x005a67b0 (override of CXWnd::HandleRButtonUp)
    virtual int HandleRButtonHeld(int, int, unsigned int);                    // 0x005a6850 (override of CXWnd::HandleRButtonHeld)
    virtual int HandleRButtonUpAfterHeld(int, int, unsigned int);             // 0x005a68c0 (override of CXWnd::HandleRButtonUpAfterHeld)

    virtual ~CSpellGemWnd();                                                  // 0x005a5cc0 (deleting 0x005a5bc0)

    int                StoredColor;           // +0x0FC  our local name storedColor; 12 reads, 6 writes: HandleLButtonUp, HandleLButtonUpAfterHeld
    unsigned char      BrightnessBoost;       // +0x100  Zeal: set to 0 in Init, enables the mouse over brightness boost; Draw picks the tint from it
    char               Unknown101[0x3];       // +0x101  no access found
    int                Unknown104;            // +0x104  Init 0x005a5d50 sets 0; no reader found
    int                fadeBackground[0x0b];  // +0x108  Zeal: Calculated fading background tint values from SetSpellGemTin
    int                FadeAlpha[11];         // +0x134  the icon's alpha by gemTintStage (Draw): SetSpellGemTint sets [0] 0xFF and [1..10] from 0xEA down by 0x15
    int                spellIconOffsetX;      // +0x160  Zeal: Set by template parameter in constructor and SetAttributesFr
    int                spellIconOffsetY;      // +0x164  Zeal: Set by template parameter in constructor amd SetAttributesFr
    int                spellicon;             // +0x168  Zeal: same as in lucys db if this is equal to FFFFFFFF there is no
    int                spellstate;            // +0x16C  Zeal: 1 = cast in progress or refreshtime not met or gem is empty 
    int                gemTintStage;          // +0x170  Zeal; the two-line row
    CTextureAnimation* textureIcon;           // +0x174  Zeal: TextureAnimation for spell icon. Init 0x005a5d50 news it (a copy of "A_SpellGems"); SetSpellIconIndex 0x005a5f60 sets its cell; Draw 0x005a6050 draws it; the dtor 0x005a5cc0 frees it
    CSpellGemDrawTemplate GemTemplate;     // +0x178  the ctor's three textures; the dtor frees its Name

};                                                                // 0x188 bytes

#endif // CSPELLGEMWND_H
