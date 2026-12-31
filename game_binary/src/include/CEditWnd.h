// CEditWnd.h -- shared class header.
// Base CEditBaseWnd (the ctor 0x005a1ed0 calls the CEditBaseWnd ctor); `new 0x230`; vtable 0x005eb34c (corrected:
// the ctor stores 0x005eb464, CEditBaseWnd's, then 0x005eb34c, its own; ~CEditWnd 0x005a2220 stores 0x005eb34c).
// Members: the folder's definers, with Mac's / MMOBUGS's names and types (MMOBUGS EQClasses.h:1602-1648); the CXWnd
// overrides keep CXWnd's slot forms.
#ifndef CEDITWND_H
#define CEDITWND_H

#include "CEditBaseWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass2.h"

class CEditWnd : public CEditBaseWnd {   // vtable 0x005eb34c (was 0x005eb464, CEditBaseWnd's: see the head comment)
public:
    virtual ~CEditWnd();                                                      // 0x005a2220
    CEditWnd(CXWnd* parent, unsigned int id, CXRect rect, unsigned int flags);
    int GetLineForPrintableChar(int) const;                                   // 0x005a22e0 (MMOBUGS, const; our earlier name: GetLineIndexFromPosition)
    int GetLineLength(int) const;                                             // 0x005a2330 (const: Mac, MMOBUGS)
    CXPoint GetCharIndexPt(int textPosition) const;                           // 0x005a3a00 (MMOBUGS, const; our earlier name: PointFromTextPosition)
    CXPoint GetSelStartPt() const;                                            // 0x005a3cc0 (MMOBUGS, const; our earlier name: GetCaretPosition)
    CXPoint GetSelEndPt() const;                                              // 0x005a3ce0 (MMOBUGS, const; our earlier name: GetCaretEndPosition)
    int SelectableCharFromPoint(CXPoint pt) const;                            // 0x005a2660 (Mac, MMOBUGS: int, const)
    void AddItemTag(int, char*);                                              // 0x005a2920 (Mac)
    void FillIndexArray(CXStr textString) const;                              // 0x005a2570 (Mac, MMOBUGS, const; our earlier name: ProcessEditWindowText)
    void ProcessText();                                                       // 0x005a2a00 (Mac, MMOBUGS; our earlier name: ProcessEditWindowTags)
    void FilterInputStr(CXStr&);                                              // 0x005a3e30 (Mac, MMOBUGS)
    void ReplaceSelection(CXStr, bool);                                       // 0x005a3f00 (Mac, MMOBUGS)
    void ReplaceSelection(char, bool);                                        // 0x005a41b0 (Mac, MMOBUGS: the one-character form; our earlier name: AddItemTag)
    void CalculateScrollRange();                                              // 0x005a4230
    void EnsureCaretVisible();                                                // 0x005a44a0
    void SetEditable(bool);                                                   // 0x005a4560 (Mac, MMOBUGS)
    int ConvertIndexPrintableToTagged(int);                                   // 0x005a4780
    int ConvertIndexTaggedToPrintable(int);                                   // 0x005a47d0 (MMOBUGS; our earlier name: ConvertTaggedToPrintableIndex)
    virtual int DrawCaret();                                                  // 0x005a2f40 (override of CXWnd::DrawCaret)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x005a3660 (override of CXWnd::HandleLButtonDown)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005a3740 (override of CXWnd::HandleLButtonUp)
    virtual int HandleMouseMove(int, int, unsigned int);                      // 0x005a3770 (override of CXWnd::HandleMouseMove)
    virtual int OnKillFocus(CXWnd*);                                       // 0x005a3860 (override of CXWnd::OnKillFocus)
    virtual int Draw();                                                       // 0x005a2f30 (override of CXWnd::Draw; vtable +0x0c)
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);          // 0x005a3010 (override of CXWnd::HandleKeyboardMsg; vtable +0x68)
    virtual int OnMove(CXRect);                                               // 0x005a21e0 (override of CXWnd::OnMove; vtable +0x90)
    virtual int OnSetFocus(CXWnd*);                                           // 0x005a3830 (override of CXWnd::OnSetFocus; vtable +0xa4)
    virtual void SetWindowTextA(CXStr);                                       // 0x005a3d00 (override of CXWnd::SetWindowTextA; vtable +0xec)
    // slots 63-69 (declaration order = slot order): 63-67 fill CEditBaseWnd's pure virtuals, 68-69 are CEditWnd's own
    virtual int GetHorzOffset() const;                                        // 0x005a4300 slot 63 (const: Mac, MMOBUGS)
    virtual CXStr GetDisplayString() const;                                   // 0x005a3890 slot 64 (Mac, MMOBUGS, const; our earlier name: GetMaskedText)
    virtual CXPoint GetCaretPt() const;                                      // 0x005a3c90 slot 65 (const: Mac, MMOBUGS)
    virtual CXPoint PointFromPrintableChar(int) const;                   // 0x005a23e0 slot 66 (const: Mac, MMOBUGS)
    virtual int ResetWnd();                                               // 0x005a21f0 slot 67 (return 0)
    virtual int DrawMultiline() const;                                         // 0x005a2c00 slot 68 (const: Mac, MMOBUGS)
    virtual CXStr GetWindowTextA() const;                                     // 0x005a3df0 slot 69 (const: Mac, MMOBUGS)
    CXStr GetSTMLSafeText();                                                  // 0x005a4590 (Mac, MMOBUGS; our earlier name: GetEscapedText): the text with & and < escaped for STML

    CXStr            AcceptedChars;  // +0x20C  our local AcceptedChars
    int              FilterMode;     // +0x210  FilterInputStr reads it; our local FilterMode; 3 on numeric fields
    mutable ArrayClass2<int> LineBreaks;   // +0x214  mutable: Mac's const FillIndexArray 0x005a2570 fills it; the chunked array the dtor 0x005a2220 destroys; GetLineForPrintableChar 0x005a22e0 reads it
};                                                                // 0x230 bytes
typedef char CEditWnd_size_check[sizeof(CEditWnd) == 0x230 ? 1 : -1];         // the layout above ends at +0x230

#endif // CEDITWND_H
