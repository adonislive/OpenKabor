// CButtonWnd.h -- shared class header.
// Base CXWnd (the ctor 0x00594930 calls the CXWnd ctor); `new 0x14c`; vtable 0x005eaf00.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBUTTONWND_H
#define CBUTTONWND_H

#include "CXWnd.h"
#include "CXPoint.h"
#include "CXSize.h"
#include "CButtonDrawTemplate.h"
class CTextureAnimation;   // the ctor's texture parameters (Mac)
class CRadioGroup;   // RadioGroup's type (CRadioGroup.h)
class CParamScreenPiece;   // SetAttributesFromSidl's parameter
class CButtonWnd : public CXWnd {   // vtable 0x005eaf00
public:
    CButtonWnd(CXWnd*, unsigned int, CXRect, CXPoint, CXSize, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*);   // ctor 0x00594930 (Mac's parameters)
    explicit CButtonWnd(int);   // link-steering only, see its definition in 0x00594930
    virtual ~CButtonWnd();                           // 0x00594a90 (scalar deleting dtor 0x00594910; vtable slot 1 -- slot 0 is CXWnd's IsValid)
    char getEntityFlag();                                                      // 0x00595130 (no attested name -- file label getEntityFlag: returns IsEnabled)
    virtual void SetRadioGroup(CRadioGroup*);                                 // 0x00594900 (Mac, MMOBUGS SetRadioGroup(CRadioGroup*); CButtonWnd's own virtual, vtable slot 63 +0xfc)
    void SetCheck(bool);                                                      // 0x00595790
    virtual int Draw();                                                       // 0x00594b00 (override of CXWnd::Draw)
    virtual int OnProcessFrame();                                             // 0x00595140 (override of CXWnd::OnProcessFrame)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005951e0 (override of CXWnd::HandleLButtonUp)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x00595330 (override of CXWnd::HandleLButtonDown)
    virtual int HandleLButtonUpAfterHeld(int, int, unsigned int);             // 0x00595450 (override of CXWnd::HandleLButtonUpAfterHeld)
    virtual int HandleRButtonDown(int, int, unsigned int);                    // 0x00595500 (override of CXWnd::HandleRButtonDown)
    virtual int HandleRButtonUp(int, int, unsigned int);                      // 0x005955c0 (override of CXWnd::HandleRButtonUp)
    virtual int HandleRButtonHeld(int, int, unsigned int);                    // 0x00595670 (override of CXWnd::HandleRButtonHeld)
    virtual int HandleRButtonUpAfterHeld(int, int, unsigned int);             // 0x005956e0 (override of CXWnd::HandleRButtonUpAfterHeld)
    virtual void SetAttributesFromSidl(CParamScreenPiece*);                                // 0x005957b0 (override of CXWnd::SetAttributesFromSidl)
    virtual int HandleLButtonHeld(int, int, unsigned int);                    // 0x005953e0 (override of CXWnd::HandleLButtonHeld; vtable +0x3c)
    virtual int HandleMouseMove(int, int, unsigned int);                      // 0x00595170 (override of CXWnd::HandleMouseMove; vtable +0x5c)
    virtual bool IsPointTransparent(int, int);                                // 0x00589120 (override of CXWnd::IsPointTransparent, vtable +0xe4; eqgame folds it with the return-0 function there -- defined in that file)

    int                MouseButtonState;   // +0x0FC  HandleLButtonDown ORs bit 0; HandleMouseMove tests bits 0 and 1
    unsigned char      DrawTextures;       // +0x100  ctor 1; Draw skips the background and decal while 0; behaviour name
    char               Unknown101[0x3];    // +0x101  no access found
    CRadioGroup*       RadioGroup;         // +0x104  the CRadioGroup the button is in: AddButtonToRadioGroup 0x0056f150 passes it to SetRadioGroup 0x00594900; 0 for none; Draw 0x00594b00 and HandleLButtonUp 0x005951e0 test it
    unsigned char      Checked;            // +0x108  Zeal; the options and alarm windows read it from check boxes
    unsigned char      Highlighted;        // +0x109  Zeal; ctor 0; OnProcessFrame 0x00595140 sets it from IsMouseOver
    char               Unknown10A[0x2];    // +0x10A  no access found
    CXPoint             DecalOffset;        // +0x10C  ctor parameter CXPoint pt; SIDL Button DecalOffset
    CXSize              DecalSize;          // +0x114  ctor parameter CXSize sz; SIDL Button DecalSize
    unsigned long       DecalTint;          // +0x11C  ctor -1; Draw passes it as the decal colour
    CButtonDrawTemplate ButtonTemplate;     // +0x120  the ctor's ten textures (SIDL ButtonDrawTemplate order); the dtor frees its Name

};                                                                // 0x14C bytes

#endif // CBUTTONWND_H
