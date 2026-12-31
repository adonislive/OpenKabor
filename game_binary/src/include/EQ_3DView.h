// EQ_3DView.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0043bdc5 calls the EQ_Overlay ctor); `new 0x46c`; vtable 0x005e7688.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_3DVIEW_H
#define EQ_3DVIEW_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_3DView : public EQ_Overlay {   // vtable 0x005e7688
public:
    EQ_3DView();                                                              // 0x0043bdc5
    virtual ~EQ_3DView();                                                     // 0x0043be91 (scalar deleting dtor 0x0043be75; vtable slot 3)
    void UpdateRects();                                                       // 0x0043bec9
    void DisplaySpells();                                                     // 0x0043c1a7
    int MouseDown(short, short, short);                                       // 0x0043c895 (short, short, short: Mac, PPC)
    int MouseUp(short, short, short);                                         // 0x0043c8af
    virtual void ProcessButton(short, short);                                 // 0x0043c766 (override of EQ_Overlay::ProcessButton)

    int   BuffActive[16];           // +0x80 one per buff slot, set while the slot shows a buff (DisplaySpells fills it; UpdateRects adds a button for each set slot)
    int   BlinkToggle;              // +0xC0 flips every 500 ms (DisplaySpells xors 1); an ending buff (SpellType != 0, 0-3 ticks left) draws only while it is set
    short BuffSlot;                 // +0xC4 the buff slot of the last button press (ProcessButton)
    short ButtonType;               // +0xC6 the button type of the last press (ProcessButton)
    int   Unknown0C8;               // +0xC8 unknown: only the ctor stores it (0)
    int   BarRect[4];               // +0xCC where the air and casting bars draw (UpdateRects sets it; DisplaySpells copies it)
    short AirBarWidth;              // +0xDC the air bar's width, -1 = not shown (DisplaySpells computes it from the air supply)
    short CastBarWidth;             // +0xDE the casting bar's width, -1 = not shown (DisplaySpells computes it from the casting timeout)
    int   Unknown0E0;               // +0xE0 unknown: only the ctor stores it (0)
    char  Unknown0E4[0x80];         // +0xE4 unknown: no access found in our code
    int   BuffRects[16][4];         // +0x164 one rect per buff slot (UpdateRects sets them and adds them as buttons)
    char  Unknown264[0x200];        // +0x264 unknown: no access found in our code
    int   Unknown464;               // +0x464 unknown: only the ctor stores it (0)
    char  Unknown468[0x4];          // +0x468 unknown: no access found in our code
};                                                                // 0x46C bytes

#define g_p3DView g_0x007f951c         // 0x007f951c  the buff window (CEverQuest::InitOverlays 0x00544b75 / StartNetworkGame 0x0053cad1 new it; CDisplay::RealRender_World 0x004aaa1b calls DisplaySpells 0x0043c1a7 on it); declared EQ_3DView* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_3DView* g_0x007f951c;   // g_p3DView

#endif // EQ_3DVIEW_H
