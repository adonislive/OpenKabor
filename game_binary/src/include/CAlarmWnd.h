// CAlarmWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00403bc2 calls the CSidlScreenWnd ctor); `new 0x14c`; vtable 0x005e3638.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CALARMWND_H
#define CALARMWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CEditWnd;
class CAlarmWnd : public CSidlScreenWnd {   // vtable 0x005e3638
public:
    CAlarmWnd(int* parent);
    void DoNeverButton();                                                     // 0x00403d93 (MMOBUGS's name; ours: SaveAlarmWindowVisibilitySetting. Writes ShowAlarmWindow to eqclient.ini from NeverShowAgainCheckbox)
    void Activate();                                                          // 0x00403d13 (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x00403d82 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd* sender, unsigned int msg, void* data);          // 0x00403dc9 (override of CSidlScreenWnd::WndNotification; vtable +0x84)
    virtual int OnProcessFrame();                                             // 0x00403f34 (override of CXWnd::OnProcessFrame; vtable +0xac)

    CButtonWnd*   OkButton;                // +0x134  GetChildItem("ALRW_OkButton"), xml Button
    CButtonWnd*   CancelButton;            // +0x138  GetChildItem("ALRW_CancelButton"), xml Button
    CButtonWnd*   NeverShowAgainCheckbox;  // +0x13C  GetChildItem("ALRW_NeverShowAgainCheckbox"), xml Button
    CEditWnd*     HoursEditbox;            // +0x140  GetChildItem("ALRW_HoursEditbox"), xml Editbox
    CEditWnd*     MinutesEditbox;          // +0x144  GetChildItem("ALRW_MinutesEditbox"), xml Editbox
    unsigned char Unknown148;              // +0x148  0 reads, 3 writes: CAlarmWnd, Activate
    char          Unknown149[0x3];         // +0x149  no access found

};                                                                // 0x14C bytes

#define g_pAlarmWnd            g_0x0063d610   // 0x0063d610  new CAlarmWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CAlarmWnd* g_0x0063d610;   // g_pAlarmWnd

#endif // CALARMWND_H
