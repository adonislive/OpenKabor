// CComboWnd.h -- shared class header.
// Base CXWnd (the ctor 0x005a1420 calls the CXWnd ctor 0x00570e20 first); `new 0x134` in CSidlManager 0x0059bc40
// (push 0x134 at 0x0059c86f); vtable 0x005eb250. Members: the folder's definers, with Mac's / MMOBUGS's names
// and types (MMOBUGS EQClasses.h:1243-1269); the CXWnd overrides keep CXWnd's slot forms.
#ifndef CCOMBOWND_H
#define CCOMBOWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"
#include "CButtonDrawTemplate.h"   // the +0x108 member

class CListWnd;

class CComboWnd : public CXWnd {   // vtable 0x005eb250
public:
    CComboWnd(CXWnd* parentWnd, unsigned int windowId, CXRect rect, int listParam, CButtonDrawTemplate templateArg, CListWnd* listWndPtr);   // 0x005a1420
    virtual ~CComboWnd();                                                     // 0x005a1650 (scalar deleting dtor 0x005a1630; vtable slot 1)
    int getWidthFromObject();                                                 // 0x005a1620
    CXRect GetListRect() const;                                               // 0x005a16c0 (const: MMOBUGS)
    void SetColors(unsigned long, unsigned long, unsigned long);              // 0x005a1720 (Mac, MMOBUGS)
    void InsertChoice(CXStr);                                                 // 0x005a1750
    void SetChoice(int);                                                      // 0x005a1860
    int GetItemCount();                                                       // 0x005a1890 (Mac, MMOBUGS; our earlier name: GetComboItemCount)
    int GetCurChoice() const;                                                 // 0x005a18a0 (const: Mac, MMOBUGS; int: every caller's spelling; forwards CListWnd::GetCurSel 0x00578e40)
    CXStr GetCurChoiceText() const;                                           // 0x005a18b0 (Mac, MMOBUGS, const; our earlier name: GetSelectedItemText)
    void DeleteAll();                                                         // 0x005a18e0
    CXRect GetButtonRect() const;                                     // 0x005a1910 (const: MMOBUGS)
    CXRect GetTextRect() const;                                       // 0x005a1970 (const: Mac, MMOBUGS)
    virtual CXSize* GetMinSize(CXSize*) const;                                // 0x005a19e0 (override of CXWnd::GetMinSize 0x00573d50)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x005a1a10 (override of CXWnd::HandleLButtonDown)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x005a1cb0 (override of CXWnd::WndNotification)
    virtual int OnResize(int, int);                                           // 0x005a1d60 (override of CXWnd::OnResize)
    virtual void SetDrawTemplate(CXWndDrawTemplate*);                                      // 0x005a1da0 (override of CXWnd::SetDrawTemplate)
    virtual int Draw();                                                       // 0x005a1ad0 (override of CXWnd::Draw; vtable +0x0c)
    virtual int OnMove(CXRect);                                               // 0x005a1d20 (override of CXWnd::OnMove; vtable +0x90)
    virtual int HitTest(CXPoint, int*) const;                                 // 0x005a1dc0 (override of CXWnd::HitTest 0x00571360; vtable +0xcc)

    CListWnd*           ListWnd;         // +0x0FC  ctor: new CListWnd; Zeal CmbListWnd
    int                 MaxListHeight;   // +0x100  InsertChoice caps ListHeight at it
    int                 ListHeight;      // +0x104  InsertChoice adds the font height per line
    CButtonDrawTemplate ButtonTemplate;  // +0x108  ctor parameter CButtonDrawTemplate

};                                                                  // 0x134 bytes

#endif // CCOMBOWND_H
