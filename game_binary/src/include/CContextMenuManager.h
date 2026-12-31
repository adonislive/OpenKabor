// CContextMenuManager.h -- shared class header.
// Base CXWnd (the ctor 0x00417ce6 calls the CXWnd ctor); `new 0x1148`; vtable 0x005e4b44.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCONTEXTMENUMANAGER_H
#define CCONTEXTMENUMANAGER_H

#include "CXWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CContextMenu;
class CContextMenuManager : public CXWnd {   // vtable 0x005e4b44
public:
    CContextMenuManager(CXWnd*, unsigned int, CXRect);                        // 0x00417ce6 (Mac's parameters)
    int GetDefaultMenuIndex();                                                // 0x004137c2
    int RemoveMenu(int, char);                                                // 0x00417e1b
    int AddMenu(void*);                                                       // 0x00417ed4
    int PopupMenu(int, int, int, CXWnd*);                                     // 0x0041822d (CXWnd*: Mac, MMOBUGS's list; ours was void*)
    void Flush();                                                             // 0x00418325 (MMOBUGS's list's name, by elimination; ours: CloseAllContextMenus)
    void CreateDefaultMenu();                                                 // 0x0041837e
    void WarnDefaultMenu(CXWnd*);                                             // 0x00418654 (CXWnd*: Mac, MMOBUGS's list; ours was void*)
    int HandleWindowMenuCommands(CXWnd*, int);                                // 0x004186da (Mac's, PPC's and MMOBUGS's list's name; ours: HandleContextMenuAction. The window menu's commands; CSidlScreenWnd::WndNotification 0x0056e920 message 0x13)
    virtual void Deactivate();                                                // 0x00417e16 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00417f32 (override of CXWnd::WndNotification)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x00418374 (override of CXWnd::HandleLButtonDown; vtable +0x34)
    virtual int HandleRButtonDown(int, int, unsigned int);                    // 0x00418374 (vtable +0x44; the same code -- folded, defined in that file)
    virtual int HandleWheelButtonDown(int, int, unsigned int);                // 0x00418374 (vtable +0x54; the same code -- folded, defined in that file)
    virtual int OnProcessFrame();                                             // 0x00413b14 (override of CXWnd::OnProcessFrame, vtable +0xac; eqgame folds it with the return-0 function there -- defined in that file)

    virtual ~CContextMenuManager();                                           // 0x00417db2

    CXWnd* NotifyWnd;         // +0x0FC  WndNotification 0x00417f32 sends it the chosen item (message 0x13); PopupMenu 0x0041822d sets it
    CContextMenu* OpenMenus[8];   // +0x100  PopupMenu; RemoveMenu; our local openMenus[8]; WndNotification: GetItemData, Activate
    int    OpenCount;         // +0x120  RemoveMenu loops to it
    int    ActiveOpenIndex;   // +0x124  PopupMenu sets 0; indexes OpenMenus; our local active
    CContextMenu* Menus[0x400];   // +0x128  Zeal; WndNotification opens them into OpenMenus
    int    MenuCount;         // +0x1128  Zeal
    CXWnd* ActiveMenu;        // +0x112C  our local m_pActiveMenu: the window the menu acts on (WndNotification sets its BGTint / alpha / Fades)
    int    ActiveMode;        // +0x1130  our local name m_activeMode; the ctor 0x00417ce6 and WndNotification 0x00417f32 set -1, HandleWindowMenuCommands 0x004186da sets 0xB-0xD (tint, the two alphas); WndNotification 0x00417f32 reads it
    int    DefaultMenuIndex;  // +0x1134  GetDefaultMenuIndex; CreateDefaultMenu stores the AddMenu result
    int    BackgroundItem;    // +0x1138  CreateDefaultMenu: item for eqstr 0x3A9A "Background"; WarnDefaultMenu
    int    MinimizeItem;      // +0x113C  item for eqstr 0x3A99 "Minimize"; WarnDefaultMenu
    int    CloseItem;         // +0x1140  item for eqstr 0x3A98 "Close"; WarnDefaultMenu
    int    LockItem;          // +0x1144  CreateDefaultMenu: item for eqstr 0x19F9 "Lock"; WarnDefaultMenu
};                                                                // 0x1148 bytes

#define g_pContextMenuManager  g_0x0063d5cc   // 0x0063d5cc  new CContextMenuManager

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CContextMenuManager* g_0x0063d5cc;   // g_pContextMenuManager

#endif // CCONTEXTMENUMANAGER_H
