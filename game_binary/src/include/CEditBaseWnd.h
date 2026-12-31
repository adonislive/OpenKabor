// CEditBaseWnd.h -- shared class header.
// Base CXWnd; base of CEditWnd (CEditWnd's dtor calls ~CEditBaseWnd 0x005a7460); no own `new`, so no size � no padding here.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CEDITBASEWND_H
#define CEDITBASEWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CEditBaseWnd : public CXWnd {   // vtable 0x005eb464 (the binary: ~CEditBaseWnd 0x005a7460 stores it; CEditWnd's ctor 0x005a1ed0 stores it before CEditWnd's own; masked-bytes work)
public:
    virtual ~CEditBaseWnd();                                                  // 0x005a7460
    __forceinline CEditBaseWnd(CXWnd* parent, unsigned int id, CXRect rect)   // no copy of its own in eqgame: CEditWnd's ctor 0x005a1ed0 inlines it
        : CXWnd(parent, id, rect)   // 0x00570e20
    {
        Unknown0FC = 0;
        MaxChars = -1;
        Unknown10C = -1;
    }
    virtual int Draw() = 0;                                                   // vtable +0x0c: eqgame __purecall 0x005c96ab (abstract here; CEditWnd overrides)
    virtual int DrawCaret() = 0;                                              // vtable +0x1c: __purecall
    virtual int HandleLButtonDown(int, int, unsigned int) = 0;                // vtable +0x34: __purecall
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool) = 0;      // vtable +0x68: __purecall
    virtual int OnKillFocus(CXWnd*);                                          // 0x005a7550 (override of CXWnd::OnKillFocus; vtable +0xa8)
    // its own virtuals, slots 63-67 (vtable +0xfc..+0x10c): __purecall in eqgame's table 0x005eb464, CEditWnd's 0x005eb34c fills them
    // (names / types: the CEditWnd definers'; const: Mac, MMOBUGS)
    virtual int GetHorzOffset() const = 0;                                    // slot 63 (CEditWnd 0x005a4300)
    virtual CXStr GetDisplayString() const = 0;                                // slot 64 (CEditWnd 0x005a3890; Mac, MMOBUGS; our earlier name: GetMaskedText)
    virtual CXPoint GetCaretPt() const = 0;                                  // slot 65 (CEditWnd 0x005a3c90)
    virtual CXPoint PointFromPrintableChar(int) const = 0;                     // slot 66 (CEditWnd 0x005a23e0)
    virtual int ResetWnd() = 0;                                           // slot 67 (CEditWnd 0x005a21f0, return 0)
    void SetMaxChars(int);                                                    // 0x0040401c
    void SetSel(int, int);                                                    // 0x005a74f0

    // ~CEditBaseWnd 0x005a7460 destroys +0x110 and the ten strings at +0x1DC, so all of this is the base's
    int           Unknown0FC;           // +0x0FC  the ctor sets 0; CEditWnd::GetHorzOffset: 1 centres the text, 2 right-aligns it. Still unknown: nothing in our
                                        //         code writes 1 or 2 (CreateXWndFromTemplate's edit window leaves it 0), and Zeal's +0xFC holds other controls' fields
    int           Caret_Start;          // +0x100  Zeal; ctor 0
    int           Caret_End;            // +0x104  Zeal; ctor 0
    int           MaxChars;             // +0x108  our local name m_MaxChars; 1 reads, 1 writes: SetMaxChars, SetSel
    int           Unknown10C;           // +0x10C  the ctor sets -1 (no reader found)
    CXStr         InputText;            // +0x110  Zeal
    int           LinkStartIndex[10];   // +0x114  Zeal
    int           LinkEndIndex[10];     // +0x13C  Zeal
    int           LinkStartTagged[10];  // +0x164  ProcessText 0x005a2a00: LinkStartIndex + the hidden tag length so far; our local linkStartsAdj
    int           LinkEndTagged[10];    // +0x18C  as above for LinkEndIndex; our local linkEndsAdj
    int           LinkTagType[10];      // +0x1B4  the digit after the 0x12 mark; our local linkNums
    CXStr         LinkText[10];         // +0x1DC  our local linkStrings; the ctor builds 10 CXStr here
    int           item_link_count;      // +0x204  Zeal; our local linkCount; ProcessText 0x005a2a00
    unsigned char SelRevFlag;           // +0x208  our local name selRevFlag; 5 reads, 5 writes: HandleLButtonDown, HandleLButtonHeld
    unsigned char MouseInsideFlag;      // +0x209  our local name mouseInsideFlag; 1 reads, 11 writes: HandleKeyboardMsg, HandleLButtonDown
    unsigned char ScrollToEnd;          // +0x20A  ctor 1; CalculateScrollRange runs only while set and moves the view to the last line; behaviour name
    unsigned char Editable;             // +0x20B  SetEditable; our local editable
};
typedef char CEditBaseWnd_size_check[sizeof(CEditBaseWnd) == 0x20C ? 1 : -1];   // the layout above ends at +0x20C

#endif // CEDITBASEWND_H
