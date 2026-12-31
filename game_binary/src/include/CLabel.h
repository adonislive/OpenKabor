// CLabel.h -- shared class header.
#ifndef CLABEL_H
#define CLABEL_H

#include "CXWnd.h"

// CLabel: 63 slots, 2 overrides
// Vtable: 0x005eb870  Constructor: 0x005a80c0
class CLabel : public CXWnd {   // vtable 0x005eb870
public:
    // SetAlignCenter 0x005a8330 / SetAlignRight 0x005a8320 / SetNoWrap 0x005a8310 keep char, not Mac's / MMOBUGS's bool (measured
    // with bool, CSidlManager::CreateXWndFromTemplate 0x0059bc40 is shorter and the code after it moves)
    void SetAlignCenter(char v);
    void SetAlignRight(char v);
    void SetNoWrap(char v);
    CLabel(CXWnd*, unsigned int, CXRect, int);  // 0x005a80c0 (Mac, MMOBUGS)
#ifdef LINK_STEERING_CLabel   // link-steering only: defined by its producer file alone, so no other file sees this line
    explicit CLabel(int);   // link-steering only, defined in 0x005a8300_CLabel_~CLabel.cpp
#endif
    // 0x005a82e0: its deleting destructor (the compiler's)
    virtual ~CLabel();              // 0x005a8300 real dtor
    virtual int Draw();             // 0x005a8340 (override of CXWnd::Draw 0x00402314: CXWnd's slot form, not Mac's / MMOBUGS's const)

    // member data

    unsigned char NoWrap;           // +0x0FC  SetNoWrap writes it
    unsigned char AlignRight;       // +0x0FD  SetAlignRight writes it. SIDL order would put AlignCenter here
    unsigned char AlignCenter;      // +0x0FE  SetAlignCenter writes it
    char          Unknown0FF[0x1];  // +0x0FF  no access found
    int           EQType;           // +0x100  ctor parameter; SIDL Label EQType
};

#endif // CLABEL_H
