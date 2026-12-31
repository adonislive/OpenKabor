// CTabWnd.h -- shared class header.
// Base CXWnd (the ctor 0x005934f0 calls the CXWnd ctor); `new 0x12c`; vtable 0x005eae00.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CTABWND_H
#define CTABWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass.h"

class CTAFrameDraw;
class CPageWnd;
class CTabBoxTemplate;
class CTabWnd : public CXWnd {   // vtable 0x005eae00
public:
    CXRect GetPageClientRect() const;                             // 0x00593930 (MMOBUGS GetPageClientRect() const; was ours, GetTabContentRect)
    CXRect GetTabRect(int tabIndex) const;             // 0x00593780 (Mac, MMOBUGS GetTabRect(int) const; was ours, CalculateTabRectangle)
    CXRect GetTabInnerRect(int tabIndex) const;           // 0x00593890 (Mac, MMOBUGS GetTabInnerRect(int) const; was ours, CalculateTabContentRect)
    CXRect GetPageInnerRect() const;                     // 0x00593980 (Mac, MMOBUGS GetPageInnerRect() const; was ours, CalculateTabContentBounds)
    CTabWnd(CXWnd* parent, unsigned int id, CXRect rect, CTabBoxTemplate* tmpl);   // 0x005934f0 (Mac's parameters)
    virtual ~CTabWnd();                                                       // 0x00593680 (Mac, MMOBUGS ~CTabWnd())
    int GetNumTabs() const;                                                        // 0x00593740 (MMOBUGS GetNumTabs() const; was ours, GetTabCount)
    int GetCurrentTabIndex() const;                                                 // 0x00593750
    int GetActiveTab() const { return CurrentPage; }   // inline: Draw 0x00593d60 reads CurrentPage through it (the register choice depends on it)
    CPageWnd* GetCurrentPage() const;                                               // 0x00593760
    void SetPage(int, bool);                                            // 0x00593a10 (Mac, MMOBUGS SetPage(int, bool); was ours, SetActivePage)
    void SetPage(CPageWnd* page, bool notify);                                // 0x00593ad0 (Mac, MMOBUGS SetPage(CPageWnd*, bool))
    void InsertPage(CPageWnd* page, int index);                               // 0x00593b20
    void SetPageRect(CXRect);                                              // 0x00593c90 (Mac, MMOBUGS SetPageRect(CXRect); was ours, UpdateTabPages)
    void UpdatePage();                                                        // 0x00593e20
    int IndexInBounds(int) const;                                                 // 0x00593e90 (MMOBUGS bool IndexInBounds(int) const: as bool its code changes, measured; was ours, IsValidTabIndex)
    CPageWnd* GetPageFromTabIndex(int) const;                                            // 0x00593ec0 (MMOBUGS GetPageFromTabIndex(int) const; was ours, GetPageAtIndex)
    CPageWnd* GetPageFromTabPoint(CXPoint pt) const;                          // 0x00593f10 (MMOBUGS GetPageFromTabPoint(CXPoint) const; was ours, GetTabPageFromMousePosition)
    int DrawTab(int index) const;                                                   // 0x00593f80 (one tab; Draw 0x00593d60 passes each index)
    int DrawCurrentPage() const;                                              // 0x00594410 (Mac CTabWnd::DrawCurrentPage() const)
    virtual int Draw();                                                       // 0x00593d60 (override of CXWnd::Draw; vtable slot 3)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x00593dc0 (override of CXWnd::HandleLButtonDown)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005a3740 (vtable slot 14: eqgame folds it with CEditWnd::HandleLButtonUp, same code)
    virtual int OnShow();                                                     // 0x00593e10 (override of CXWnd::OnShow; vtable slot 35)
    virtual int OnResize(int, int);                                           // 0x00593e00 (override of CXWnd::OnResize; vtable slot 37)
    virtual int ReturnZeroForFlag(int);                                           // 0x00573ae0 (the class's own virtual, vtable slot 63 +0xfc, eqgame's shared return-0 code, folded; no attested name)

    CTAFrameDraw*          TabBorderTemplate;   // +0x0FC  ctor from the template; SIDL TabBox order; its pieces frame each tab
    CTAFrameDraw*          PageBorderTemplate;  // +0x100  ctor from the template; SIDL TabBox order; its pieces frame the page
    ArrayClass<CPageWnd*>  Pages;               // +0x104  InsertPage 0x00593b20 adds, GetNumTabs 0x00593740 reads the count (+0x108); valid flag +0x110 (the ctor sets 1)
    int                    CurrentPage;         // +0x114  ctor -1
    int                    TabHeight;           // +0x118  ctor font height + 8
    CXRect TabContentOffsets;   // +0x11C  our local tabContentOffsets; SetPageRect 0x00593c90 stores it, GetPageClientRect 0x00593930 adds the client origin (the ctor zeroes it bottom first)

};                                                                // 0x12C bytes

#endif // CTABWND_H
