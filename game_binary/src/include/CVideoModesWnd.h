// CVideoModesWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0043b198 calls the CSidlScreenWnd ctor); vtable 0x005e7584.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CVIDEOMODESWND_H
#define CVIDEOMODESWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CButtonWnd;
class CComboWnd;
class CListWnd;
class CVideoModesWnd : public CSidlScreenWnd {   // vtable 0x005e7584
public:
    CVideoModesWnd(int* parent);
    void Init();                                                              // 0x0043b408
    void UpdateSelection(unsigned int);                                       // 0x0043b77a
    void RestoreOldMode();                                                    // 0x0043bbe2
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0043b958 (override of CSidlScreenWnd::WndNotification)
    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    void Activate();                                                          // 0x0043b943
    virtual void Deactivate();                                                // 0x00419e3c (slot 34: folded with CExploreModeWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x00416d99 (slot 43: the CXWnd::OnProcessFrame tail jump, folded)

    unsigned char Activated;             // +0x134  our local name m_active; 2 reads, 2 writes: CVideoModesWnd, _Activate
    char          Unknown135[0x3];       // +0x135  no access found
    CListWnd*     VideoResolutionsList;  // +0x138  GetChildItem("VIDW_VideoResolutionsList"), xml Listbox
    CComboWnd*    RefreshRateCombobox;   // +0x13C  GetChildItem("VIDW_RefreshRateCombobox"), xml Combobox
    CComboWnd*    BitDepthCombobox;      // +0x140  GetChildItem("VIDW_BitDepthCombobox"), xml Combobox
    CButtonWnd*   AcceptButton;          // +0x144  GetChildItem("VIDW_AcceptButton"), xml Button
};

#define g_pVideoModesWnd       g_0x0063d690   // 0x0063d690  new CVideoModesWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CVideoModesWnd* g_0x0063d690;   // g_pVideoModesWnd

#endif // CVIDEOMODESWND_H
