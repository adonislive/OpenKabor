// CChatWindow.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004137c9 calls the CSidlScreenWnd ctor); `new 0x240`; vtable 0x005e44dc.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCHATWINDOW_H
#define CCHATWINDOW_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CEditWnd;
class CChatManager;
class CStmlWnd;

class CXWnd;
class CChatWindow : public CSidlScreenWnd {   // vtable 0x005e44dc
public:
    CChatWindow(int*);                                                        // 0x004137c9 (the definer's ctor ??0CChatWindow@@QAE@PAH@Z)
    void AddOutputText(CXStr, short);                                         // 0x004139a2
    void HistoryBack();                                                       // 0x0041487d (Mac's, PPC's and MMOBUGS's list's name; ours: ScrollChatHistoryUp)
    void HistoryForward();                                                    // 0x004148fb (Mac's, PPC's and MMOBUGS's list's name; ours: HandleKeyboardInput)
    void AddHistory(CXStr);                                                   // 0x004149d4
    void PageUp();                                                            // 0x00414ad9 (Mac's, PPC's and MMOBUGS's list's name; ours: ScrollChatWindowUp)
    void PageDown();                                                          // 0x00414b17 (Mac's, PPC's and MMOBUGS's list's name; ours: ScrollChatWindowDown)
    void SetChatFont(int);                                                    // 0x00414b55
    void Clear();                                                             // 0x00414c1e (MMOBUGS's name at this address; Mac, PPC, MMOBUGS's list; ours: DisplayChatBuffer)
    CEditWnd* GetInputWnd();                                                  // 0x00414ce4 (PPC's and MMOBUGS's list's name; ours: GetChatInputBox)
    CXStr GetInputText();                                                     // 0x00414aa9 (PPC GetInputText(): the input box's text, else the window's)
    CStmlWnd* GetOutputWnd();                                                 // 0x004137bb returns CWChatOutput (MMOBUGS's list's name; ours: getUIElementInterface; CChatManager::GetAllVisibleText 0x00413598 calls it)
    virtual void Deactivate();                                                // 0x00413b17 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x00413be9 (override of CSidlScreenWnd::WndNotification)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw 0x00402314, vtable +0x0c; the primary of 0x00413b14's file, which the other return-0 bodies there fold onto)
    virtual int HandleRButtonDown(int, int, unsigned int);                    // 0x00413b5b (override of CSidlScreenWnd::HandleRButtonDown; vtable +0x44)
    virtual int OnSetFocus(CXWnd*);                                           // 0x004147d3 (override of CXWnd::OnSetFocus; vtable +0xa4)
    virtual int OnKillFocus(CXWnd*);                                          // 0x005586f7 (override of CXWnd::OnKillFocus, vtable +0xa8; return 0 -- defined in that file as a fold)
    virtual int OnProcessFrame();                                             // 0x004147f5 (override of CXWnd::OnProcessFrame; vtable +0xac)

    CChatManager* ChatMgr;            // +0x134  our local name m_chatMgr: the chat manager that made the window (its ctor and CreateChatWindow set it); WndNotification, Deactivate, OnProcessFrame
    CEditWnd*     CWChatInput;        // +0x138  GetChildItem("CWChatInput"); an edit box (WndNotification reads its text, CEditWnd slot 69)
    CStmlWnd*     CWChatOutput;       // +0x13C  GetChildItem("CWChatOutput"); the STML output (SetSTMLText, AddOutputText)
    int           ChannelType;        // +0x140  our local name m_channelType; 2 reads, 10 writes: WndNotification, CChatWindow
    int           ChannelData;        // +0x144  our local name m_channelData; 1 reads, 2 writes: WndNotification, CChatWindow
    char          ChannelName[0x40];  // +0x148  our local m_channelName[64]
    int           DefaultLang;        // +0x188  our local name m_defaultLang; 1 reads, 2 writes: WndNotification, CChatWindow
    unsigned char IsMainWindow;       // +0x18C  CChatManager ctor sets it on windows[0] only; WndNotification saves the default language to the ini only while 1
    char          Unknown18D[0x3];    // +0x18D  no access found
    CXStr         History[40];        // +0x190  our local history[40]
    int           CurrentIdx;         // +0x230  our local name currentIdx; 5 reads, 3 writes: AddHistory, CChatWindow
    int           ScrollIdx;          // +0x234  our local name scrollIdx; 2 reads, 4 writes: HistoryBack 0x0041487d, HistoryForward 0x004148fb
    int           FontSizeMember;     // +0x238  our local name fontSizeMember; 0 reads, 2 writes: CChatWindow, SetChatFont
    int           ContextMenuId;      // +0x23C  ctor -1; HandleRButtonDown reads it as menuId

};                                                                // 0x240 bytes

#endif // CCHATWINDOW_H
