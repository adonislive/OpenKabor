// CInspectWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00420e01 calls the CSidlScreenWnd ctor); `new 0x1a0`; vtable 0x005e5780.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CINSPECTWND_H
#define CINSPECTWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CEditWnd;
class CXWnd;
class EQPlayer;
class EQ_Item;
struct inspect;   // Packets.h (message 0x40B6)
class CInspectWnd : public CSidlScreenWnd {   // vtable 0x005e5780
public:
    CInspectWnd(int* parent);
    void Init();                                                              // 0x00420ee0 (MMOBUGS's list's name; ours: InitializeInspectWindowData)
    void Activate(inspect* msg);                                                    // 0x00420efe (Mac's, PPC's and MMOBUGS's list's name; ours: msg_inspect. Not a base virtual)
    void AcceptInspectText();                                                 // 0x004211c1
    void PlayerBeingDeleted(EQPlayer*);                                           // 0x00421238
    virtual int Draw();                                                       // 0x00413b14 (vtable slot 3: eqgame's shared return-0 Draw, folded)
    virtual void Deactivate();                                                // 0x004210d3 (override of CXWnd::Deactivate)
    virtual int OnProcessFrame();                                             // 0x00421112 (override of CXWnd::OnProcessFrame; vtable slot 43)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0042117c (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;        // +0x134  our local name visible; Activate 0x00420efe sets it, the ctor 0x00420e01 and Deactivate 0x004210d3 clear it, OnProcessFrame 0x00421112 reads it
    char          Unknown135[0x3];  // +0x135  no access found
    unsigned int  NextCheckTime;    // +0x138  our local name nextCheckTime; OnProcessFrame 0x00421112 uses it (through a pointer), Init 0x00420ee0 clears it
    EQPlayer*     TargetEntity;     // +0x13C  our local name targetEntity; the spawn inspected: Activate 0x00420efe stores g_EntityArray[id], ~EQPlayer 0x0050723d passes itself to PlayerBeingDeleted 0x00421238
    EQ_Item*      Slots[22];        // +0x140  Activate 0x00420efe fills 22 items (new EQ_Equipment); Deactivate 0x004210d3 frees them; ends exactly at Edit
    CEditWnd*     Edit;             // +0x198  GetChildItem("INSW_Edit"), xml Editbox
    CXWnd*        DoneButton;       // +0x19C  GetChildItem("DoneButton")

};                                                                // 0x1A0 bytes

#define g_pInspectWnd          g_0x0063d680   // 0x0063d680  new CInspectWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CInspectWnd* g_0x0063d680;   // g_pInspectWnd

#endif // CINSPECTWND_H
