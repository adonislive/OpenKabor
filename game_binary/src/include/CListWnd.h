// CListWnd.h -- shared class header.
// Binary facts: ctor 0x00578a60 calls CXWnd::CXWnd 0x00570e20, builds its members, stores the vtable
// 0x005eab90; size 0x17C (operator new(0x17c) before the ctor at 0x005c3bf0 and 0x0059bc40); 72 vtable slots
// (CXWnd's 63 + 9). Override names = CXWnd's slot names (an override carries its base slot's name); the 9 new
// slot names are Zeal / MMOBUGS (from the vtables). Other member names: the callgraph's labels, except the eqmac names
// CalculateVSBRange 0x0057b8f0 / GetColumnLabel 0x00579360 / GetItemColor 0x00578fd0, and MMOBUGS's ClearSel 0x00579d10, GetColumnAnimation
// 0x00579410 / ...Selected 0x00579470 / ...MouseOver 0x005794d0 and SetColumnLabel 0x0057a210, and CalculateLineHeights 0x0057b880;
// signatures: the definitions'. SListWndLine (eqmac) / SListWndColumn (PPC): declared only. Fields: UnknownXXX.
#ifndef CLISTWND_H
#define CLISTWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CUITextureInfo.h"   // the +0x158 member

struct SListWndLine;      // eqmac: CListWnd::AddLine(SListWndLine), ArrayClass<SListWndLine>; 0x1C B, element dtor 0x00579760
struct SListWndColumn;    // PPC: SListWndColumn::SListWndColumn(CXStr, int, CTextureAnimation*, ...); 0x24 B, element dtor 0x005841e0
class CTextureAnimation;   // as CTextureAnimation.h defines it
class CEditBaseWnd;
class CEditWnd;

#include "ArrayClass.h"

class CListWnd : public CXWnd {   // vtable 0x005eab90
public:
    CListWnd(CXWnd* parent, unsigned int id, CXRect rect);     // 0x00578a60 (Mac, MMOBUGS CListWnd(CXWnd*, unsigned int, CXRect))
    virtual ~CListWnd();                                       // 0x00578d50 (slot 1: deleting dtor 0x00578d30)
    // overrides of CXWnd slots (CXWnd's declarations)
    virtual int Draw();                                        // slot 3   0x0057b370
    virtual int DrawBackground() const;                        // slot 8   0x0057cf50
    virtual CTextureAnimation* GetCursorToDisplay() const;     // slot 12  0x0057d070
    virtual int HandleLButtonDown(int x, int y, unsigned int flags);        // slot 13  0x0057bff0
    virtual int HandleLButtonUp(int x, int y, unsigned int flags);          // slot 14  0x0057c440
    virtual int HandleLButtonUpAfterHeld(int x, int y, unsigned int flags); // slot 16  0x0041882c (PPC name; also CContextMenu's slot 16)
    virtual int HandleRButtonDown(int x, int y, unsigned int flags);        // slot 17  0x0057c650
    virtual int HandleMouseMove(int x, int y, unsigned int flags);          // slot 23  0x0057bef0
    virtual int WndNotification(CXWnd* sender, unsigned int msg, void* data);       // slot 33  0x0057d090
    virtual int OnMove(CXRect oldRect);                        // slot 36  0x0057c8a0
    virtual int OnResize(int w, int h);                        // slot 37  0x0057c9d0
    virtual int OnVScroll(unsigned long action, int pos);      // slot 44  0x0057c780
    virtual int SetVScrollPos(int pos);                        // slot 60  0x0057d0d0
    // new slots 63..71 (names Zeal / MMOBUGS)
    virtual int OnHeaderClick(CXPoint pt);                     // slot 63  0x0057be40
    virtual int DrawColumnSeparators() const;                  // slot 64  0x0057abd0
    virtual int DrawSeparator(int row) const;                  // slot 65  0x0057aca0
    virtual int DrawLine(int row) const;                       // slot 66  0x0057a830
    virtual int DrawHeader() const;                            // slot 67  0x0057ad80
    virtual int DrawItem(int row, int drawFlags, int col) const;   // slot 68  0x0057a2e0
    virtual void DeleteAll();                                  // slot 69  0x00579530
    virtual int Compare(const SListWndLine& item1, const SListWndLine& item2) const;   // slot 70  0x0057cd10
    virtual void Sort();                                       // slot 71  0x0057cb00
    // non-virtual members
    int GetCurSel() const;                                     // 0x00578e40
    int GetCurCol() const;                                     // 0x00578e60
    unsigned int GetItemData(int row) const;                   // 0x00578e80
    CXStr GetItemText(int row, int col) const;                 // 0x00578ed0
    const CTextureAnimation* GetItemIcon(int row, int col) const;   // 0x00578f70
    unsigned long GetItemColor(int row, int col) const;        // 0x00578fd0
    unsigned int GetColumnFlags(int col) const;                // 0x00579030
    int GetColumnWidth(int col) const;                         // 0x00579090
    void SetColumnWidth(int col, int width);                   // 0x00579120
    void ShiftColumnSeparator(int col, int delta);             // 0x00579170
    int GetColumnMinWidth(int col) const;                      // 0x00579200
    int GetColumnJustification(int col) const;                 // 0x00579270
    void SetColumnJustification(int column, int justification);   // 0x005792d0
    CXStr GetColumnLabel(int col) const;                       // 0x00579360 (PPC GetColumnLabel(int) const)
    const CTextureAnimation* GetColumnAnimation(int col) const;   // 0x00579410 (MMOBUGS GetColumnAnimation(int) const)
    const CTextureAnimation* GetColumnAnimationSelected(int col) const;   // 0x00579470 (MMOBUGS GetColumnAnimationSelected(int) const)
    const CTextureAnimation* GetColumnAnimationMouseOver(int col) const;   // 0x005794d0 (MMOBUGS GetColumnAnimationMouseOver(int) const): SListWndColumn +0x20
    int AddLine(SListWndLine line);                            // 0x00579570
    int AddString(CXStr str, unsigned long color, unsigned int data, const CTextureAnimation* icon);   // 0x005797a0
    void RemoveString(int row);                                // 0x00579970
    void SetCurSel(int sel);                                   // 0x00579af0
    void ToggleSel(int row);                                   // 0x00579b10
    void ExtendSel(int row);                                   // 0x00579be0
    void ClearAllSel();                                        // 0x00579cc0
    void ClearSel(int row);                                    // 0x00579d10 (MMOBUGS ClearSel(int); was ours, EnableLine2)
    void SetItemData(int row, unsigned int data);              // 0x00579d70
    void SetItemText(int row, int col, CXStr text);            // 0x00579dc0
    void SetItemColor(int row, int col, unsigned long color);   // 0x00579eb0
    char IsLineEnabled(int index) const;                       // 0x00579f40 (MMOBUGS bool; char kept, see its file)
    void EnableLine(int row, bool bEnable);                    // 0x00579f90
    int AddColumn(CXStr text, int width, unsigned int flags, unsigned int d);   // 0x00579ff0 (Mac, MMOBUGS AddColumn(CXStr, int, unsigned int, unsigned int))
    int AddColumn(CXStr text, CTextureAnimation* a, int b, unsigned int c, unsigned int d, CTextureAnimation* e, CTextureAnimation* f);   // 0x0057a070 (Mac, MMOBUGS: the 7-argument overload)
    void SetColumnLabel(int col, CXStr label);                 // 0x0057a210 (MMOBUGS SetColumnLabel(int, CXStr); was ours, SetComboBoxText)
    int GetItemHeight(int itemIndex) const;                    // 0x0057b6d0
    void CalculateLineHeights();                               // 0x0057b880 (MMOBUGS CalculateLineHeights(); was ours, UpdateListItemHeights)
    void CalculateVSBRange();                                  // 0x0057b8f0
    void CalculateFirstVisibleLine();                          // 0x0057ba10
    void EnsureVisible(int itemIndex);                         // 0x0057ba60
    CXRect GetItemRect(int row, int col) const;                // 0x0057bb40
    int GetItemAtPoint(CXPoint pt) const;                      // 0x0057bd00 (Mac, MMOBUGS GetItemAtPoint(CXPoint) const)
    void GetItemAtPoint(CXPoint pt, int* outRowIndex, int* outColumnIndex) const;   // 0x0057bd70 (Mac, MMOBUGS GetItemAtPoint(CXPoint, int*, int*) const)
    void CloseAndUpdateEditWindow();                           // 0x0057c530
    void SetColors(unsigned long textColor, unsigned long highlightColor, unsigned long selectedColor);   // 0x0057c7b0 (Mac, MMOBUGS)
    CXRect GetSeparatorRect(int columnIndex) const;            // 0x0057c7d0 (Mac, MMOBUGS GetSeparatorRect(int) const)
    CXRect GetHeaderRect(int unused) const;                    // 0x0057cf00 (MMOBUGS GetHeaderRect(int) const)

    ArrayClass<SListWndLine>   Lines;                   // +0x0FC  the line array: GetItemData indexes it, AddLine grows it; 0x100 is its count
    ArrayClass<SListWndColumn> Columns;                 // +0x10C  our header: ArrayClass<SListWndColumn>; GetColumnWidth indexes it
    int                        CurSel;                  // +0x11C  GetCurSel, SetCurSel. Zeal SelectedIndex
    int                        CurCol;                  // +0x120  GetCurCol
    int                        PressedLine;             // +0x124  HandleLButtonUp sends it to the parent, then sets -1
    int                        Unknown128;              // +0x128  0 reads; the CListWnd and CContextMenu ctors store 0; still unknown because nothing reads it
    int                        HeaderHeight;            // +0x12C  GetHeaderRect; ctor font height + 4
    int                        FirstVisibleLine;        // +0x130  CalculateFirstVisibleLine
    int                        SortColumn;              // +0x134  our header; DrawHeader
    char                       SortAscending;           // +0x138  AddLine picks the insert order from it
    char                       FixedHeight;             // +0x139  GetItemHeight returns LineHeight while set
    char                       OwnerDraw;               // +0x13A  CreateXWndFromTemplate sets 1 when CListboxTemplate +0x7C, the XML OwnerDraw, is set; DrawLine branches on it
    char                       RecalcHeights;           // +0x13B  CalculateLineHeights 0x0057b880 sets it; GetItemHeight 0x0057b6d0 skips the cache while set
    char                       ColumnsSizable;          // +0x13C  HandleMouseMove hit-tests the separators only while set
    char                       Unknown13D[0x3];         // +0x13D  no access found
    int                        LineHeight;              // +0x140  ctor font height; GetItemHeight
    int                        DraggingSeparator;       // +0x144  HandleMouseMove, HandleLButtonUp; -1 none
    int                        HoverSeparator;          // +0x148  HandleMouseMove stores the separator under the cursor; GetCursorToDisplay
    int                        HeaderTextColor;         // +0x14C  DrawHeader
    int                        HighlightColor;          // +0x150  SetColors; DrawItem
    int                        SelectedColor;           // +0x154  SetColors; DrawLine
    CUITextureInfo             BackgroundTexture;       // +0x158  our header; DrawBackground 0x0057cf50 tiles it
    unsigned long              BackgroundTint;          // +0x16C  the ctor sets -1; DrawBackground tiles BackgroundTexture with it as the colour
    CTextureAnimation*         SeparatorTexture;        // +0x170  ctor FindAnimation("A_DividerMiddle"); DrawSeparator draws it
    CTextureAnimation*         ColumnSeparatorTexture;  // +0x174  ctor FindAnimation("A_DividerVertical"); DrawColumnSeparators draws it
    CEditWnd*                  EditWnd;                 // +0x178  the cell edit box: CloseAndUpdateEditWindow 0x0057c530 calls its slots 64 / 67 (CEditBaseWnd's own), HandleLButtonDown 0x0057bff0 opens it

};   // 0x17C bytes

#endif // CLISTWND_H
