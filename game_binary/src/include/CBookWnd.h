// CBookWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x004083a2 calls the CSidlScreenWnd ctor); `new 0x6f4`; vtable 0x005e3c98.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CBOOKWND_H
#define CBOOKWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
class CStaticTextTemplate;
class CBookWnd : public CSidlScreenWnd {   // vtable 0x005e3c98
public:
    CBookWnd(int* parent);
    void SetBook(const char*);                                                // 0x00408635
    bool CheckBook(const char*);                                              // 0x00408681
    void DisplayText();                                                       // 0x00408719
    void CleanPages();                                                        // 0x0040885a (MMOBUGS's list's name; ours: ClearBookStrings. Frees the 100 PageStrings)
    void ProcessText();                                                       // 0x0040887f (Mac's, PPC's and MMOBUGS's list's name; ours: ParseAndFormatBookContent. Breaks BookContent into the lines and pages that fit Page0)
    void ShowButtons();                                                       // 0x00408aa4
    void Activate();                                                          // 0x0040860b (ordinary member; not a base virtual)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x004086b2 (override of CSidlScreenWnd::WndNotification)
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);           // 0x00408b03 (override of CXWnd::HandleKeyboardMsg; vtable +0x68)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)

    virtual ~CBookWnd();                                                      // 0x00408596 (deleting 0x0040857a)

    unsigned char Activated;         // +0x134  our local name isActive; 3 reads, 2 writes: CBookWnd, Activate
    char          Unknown135[0x3];   // +0x135  no access found
    CXStr         BookContent;       // +0x138  our local name bookContent; 1 reads, 2 writes: ~CBookWnd, CBookWnd
    CXWnd*        RightButton;       // +0x13C  GetChildItem("RightButton")
    CXWnd*        LeftButton;        // +0x140  GetChildItem("LeftButton")
    CXWnd*        DoneButton;        // +0x144  GetChildItem("DoneButton")
    CXWnd*        Page0;             // +0x148  GetChildItem("Page0")
    CXWnd*        Page1;             // +0x14C  GetChildItem("Page1")
    CStaticTextTemplate* LeftPageNumber;    // +0x150  DisplayText writes CurrentPage + 1 into it
    CStaticTextTemplate* RightPageNumber;   // +0x154  DisplayText writes CurrentPage + 2 into it
    CXStr         PageStrings[100];  // +0x158  our local CXStr pageStrings[100]; ends exactly at CurrentPage
    int           CurrentPage;       // +0x2E8  our local currentPage; DisplayText prints + 1 and + 2; WndNotification steps it by 2
    unsigned char Unknown2EC;        // +0x2EC  0 reads, 1 writes: CBookWnd
    char          BookTitle[0x400];  // +0x2ED  SetBook passes it as a buffer; CheckBook; the gap to LastBook is 0x403
    char          Unknown6ED[0x3];   // +0x6ED  no access found
    const char*   LastBook;          // +0x6F0  our local name lastBook; 1 reads, 3 writes: CheckBook, CBookWnd

};                                                                // 0x6F4 bytes

#define g_pBookWnd             g_0x0063d5ec   // 0x0063d5ec  new CBookWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CBookWnd* g_0x0063d5ec;   // g_pBookWnd

#endif // CBOOKWND_H
