// CFeedbackWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041acaf calls the CSidlScreenWnd ctor); vtable 0x005e4f54.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CFEEDBACKWND_H
#define CFEEDBACKWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CEditWnd;
class CLabel;
class CFeedbackWnd : public CSidlScreenWnd {   // vtable 0x005e4f54
public:
    void Activate();   // 0x0041adc2
    CFeedbackWnd(int* parent);
    virtual void Deactivate();                                                // 0x0041add7 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041adec (override of CSidlScreenWnd::WndNotification)

    CLabel*       UserName;         // +0x134  GetChildItem("FBKW_UserName"), xml Label
    CEditWnd*     FeedbackInput;    // +0x138  GetChildItem("FBKW_FeedbackInput"), xml Editbox
    CButtonWnd*   CancelButton;     // +0x13C  GetChildItem("FBKW_CancelButton"), xml Button
    CButtonWnd*   SendButton;       // +0x140  GetChildItem("FBKW_SendButton"), xml Button
    unsigned char Activated;        // +0x144  set by Activate, cleared by Deactivate; the selector buttons and Escape read it. Zeal Activated
    char          Unknown145[0x3];  // +0x145  no access found
};

#define g_pFeedbackWnd         g_0x0063d688   // 0x0063d688  new CFeedbackWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CFeedbackWnd* g_0x0063d688;   // g_pFeedbackWnd

#endif // CFEEDBACKWND_H
