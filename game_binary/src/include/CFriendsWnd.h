// CFriendsWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041c285 calls the CSidlScreenWnd ctor); `new 0x164`; vtable 0x005e515c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CFRIENDSWND_H
#define CFRIENDSWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CEditWnd;
class CListWnd;
class CFriendsWnd : public CSidlScreenWnd {   // vtable 0x005e515c
public:
    CFriendsWnd(int* parent);
    void UpdateFriendsList();                                                 // 0x0041c56b
    void UpdateIgnoreList();                                                  // 0x0041c5d6
    void AddFriend();                                                         // 0x0041c6b2
    void AddIgnore();                                                         // 0x0041c7ba
    void Activate();                                                          // 0x0041c641 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x0041c664 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041c8c2 (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;           // +0x134  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown135[0x3];     // +0x135  no access found
    CXWnd*        AddButton;           // +0x138  GetChildItem("AddButton")
    CXWnd*        WhoButton;           // +0x13C  GetChildItem("WhoButton")
    CXWnd*        ContactButton;       // +0x140  GetChildItem("ContactButton")
    CXWnd*        DeleteButton;        // +0x144  GetChildItem("DeleteButton")
    CEditWnd*     NameInput;           // +0x148  GetChildItem("NameInput")
    CListWnd*     FriendsList;         // +0x14C  GetChildItem("FriendsList")
    CXWnd*        Subwindows;          // +0x150  GetChildItem("Subwindows")
    CXWnd*        IgnoreAddButton;     // +0x154  GetChildItem("IgnoreAddButton")
    CXWnd*        IgnoreDeleteButton;  // +0x158  GetChildItem("IgnoreDeleteButton")
    CEditWnd*     IgnoreNameInput;     // +0x15C  GetChildItem("IgnoreNameInput")
    CListWnd*     IgnoreList;          // +0x160  GetChildItem("IgnoreList")

    virtual ~CFriendsWnd();                                               // 0x0041c560 (deleting 0x0041c544)
};                                                                // 0x164 bytes

#define g_pFriendsWnd          g_0x0063d600   // 0x0063d600  new CFriendsWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CFriendsWnd* g_0x0063d600;   // g_pFriendsWnd

#endif // CFRIENDSWND_H
