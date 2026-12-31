// CTextEntryWnd.h -- shared class header.
// Layout + addresses: (its inline CSidlScreenWnd -> CSidlScreenWnd.h).
// Real polymorphic class; no user-declared destructor.
#ifndef CTEXTENTRYWND_H
#define CTEXTENTRYWND_H

#include "CSidlScreenWnd.h"

class CEditBaseWnd;
class CEditWnd;
class CButtonWnd;

class CXStr;
class CXWnd;
class CTextEntryWnd : public CSidlScreenWnd {   // vtable 0x005e706c
public:
    CTextEntryWnd(CXWnd* parent);                                       // 0x004377db
    void Activate(CXWnd* owner, int filterMode, char* prompt, int minLen, int maxLen, char* initial);  // 0x00437958
    virtual void Deactivate();                                          // 0x00437a4a  slot 34
    void Callback(bool bActive);                                        // 0x00437a7f
    void UpdateButtons();                                                   // 0x00437b05 (MMOBUGS's list's name; ours: Activate2)
    virtual int WndNotification(CXWnd* sender, unsigned int msg, void* data);    // 0x00437b5f  slot 33
    CXStr GetEntryText();                                               // 0x00437be4  (its file left for CXStr's turn, E2)

    char          Activated;        // +0x134  our header
    char          Unknown135[0x3];  // +0x135  no access found
    int           MinLength;        // +0x138  our header
    int           MaxLength;        // +0x13C  our header
    CXStr         TextRep;          // +0x140  our header
    CXWnd*        NotifyWnd;        // +0x144  our header
    CEditWnd*     Entry;            // +0x148  GetChildItem("Entry")
    CXWnd*        Prompt;           // +0x14C  GetChildItem("Prompt")
    CButtonWnd*   OK;               // +0x150  GetChildItem("OK")
    CButtonWnd*   Cancel;           // +0x154  GetChildItem("Cancel")

};

#define g_pTextEntryWnd        g_0x0063d694   // 0x0063d694  new CTextEntryWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CTextEntryWnd* g_0x0063d694;   // g_pTextEntryWnd

#endif // CTEXTENTRYWND_H
