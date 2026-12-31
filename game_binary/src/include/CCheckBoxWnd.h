// CCheckBoxWnd.h -- shared class header.
// Base CButtonWnd (the ctor 0x005c3040 calls the CButtonWnd ctor); `new 0x150`; vtable 0x005ebd24.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCHECKBOXWND_H
#define CCHECKBOXWND_H

#include "CButtonWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CCheckBoxWnd : public CButtonWnd {   // vtable 0x005ebd24
public:
    CCheckBoxWnd(CXWnd*, unsigned int, CXRect, CXPoint, CXSize, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*, CTextureAnimation*);   // 0x005c3040 (Mac's parameters)
#ifdef LINK_STEERING_CCheckBoxWnd   // link-steering only: defined by its producer file alone, so no other file sees this line
    explicit CCheckBoxWnd(int);   // link-steering only, defined in 0x005c3040_CCheckBoxWnd_CCheckBoxWnd.cpp
#endif
    virtual ~CCheckBoxWnd();                                                  // 0x005c3220 (scalar deleting dtor 0x005c3020; vtable slot 1)
    virtual void SetRadioGroup(CRadioGroup*);                                 // 0x005c3000 (Mac SetRadioGroup(CRadioGroup*); override of CButtonWnd::SetRadioGroup 0x00594900, slot 63)
    virtual int HandleMouseMove(int, int, unsigned int);                      // 0x005c32b0 (override of CXWnd::HandleMouseMove)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x005c3480 (override of CButtonWnd::HandleLButtonDown; vtable +0x34)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005c3320 (override of CButtonWnd::HandleLButtonUp; vtable +0x38)

    void SetRadioLook();   // 0x005c3230 (MMOBUGS EQClasses.h:1187): unless DrawTextures, ButtonTemplate = the radio template CCheckBoxWnd_sm_bdtRadio; SetRadioGroup 0x005c3000 calls it
    unsigned char PrevChecked;      // +0x14C  HandleLButtonDown saves Checked; HandleMouseMove and HandleLButtonUp read it
    char          Unknown14D[0x3];  // +0x14D  no access found

};                                                                // 0x150 bytes

// CCheckBoxWnd data (defined once in CCheckBoxWnd_data.cpp; data_names.txt points at the line below so the name map knows its address):
extern "C" CButtonDrawTemplate CCheckBoxWnd_sm_bdtRadio;   // 0x0080a138  CCheckBoxWnd::sm_bdtRadio (MMOBUGS EQClasses.h:1199, Mac), the radio template SetRadioLook 0x005c3230 copies

#endif // CCHECKBOXWND_H
