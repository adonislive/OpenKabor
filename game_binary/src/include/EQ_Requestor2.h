// EQ_Requestor2.h -- shared class header.
// Base EQ_Overlay (the ctor 0x00497293 calls the EQ_Overlay ctor); `new 0x1d0`; vtable 0x005e797c.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_REQUESTOR2_H
#define EQ_REQUESTOR2_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_Requestor2 : public EQ_Overlay {   // vtable 0x005e797c
public:
    EQ_Requestor2();                                                          // 0x00497293 (definer's signature)
    virtual ~EQ_Requestor2();                                                 // 0x00497711 (vtable slot 3)
    void draw();                                                              // 0x00497400
    void DrawText();                                                          // 0x00497503
    virtual void ProcessButton(short, short);                                 // 0x00497685 (override of EQ_Overlay::ProcessButton; vtable slot 0)
    virtual void Activate();                                                  // 0x004976d7 (override of EQ_Overlay::Activate)
    virtual void Deactivate();                                                // 0x004976df (override of EQ_Overlay::Deactivate)

    int   YesRect[4];               // +0x80 the first button (the ctor adds it as button 0)
    int   NoRect[4];                // +0x90 the second button (button 1)
    int   MouseDown;                // +0xA0 set while the mouse is down on the dialog; ProcessButton then only records PressedButton
    short PressedButton;            // +0xA4 the button held down, -1 = none (draw)
    char  Unknown0A6;               // +0xA6 unknown: only stored (the ctor 0 then -1, Deactivate 0); no reader
    char  Unknown0A7[0x1];          // +0xA7 unknown: no access found in our code
    short Unknown0A8;               // +0xA8 unknown: only 0 is stored (ctor, Deactivate)
    char  Unknown0AA[0x2];          // +0xAA unknown: no access found in our code
    int   ExpireTime;               // +0xAC when the dialog expires (draw then Deactivates it)
    char  Unknown0B0;               // +0xB0 unknown: EQ_CharSelS::ProcessButton stores 1 as it opens the dialog, the ctor / Deactivate 0; no reader
    char  Text[0x100];              // +0xB1 the dialog text (DrawText; Deactivate empties it)
    char  Unknown1B1[0x1F];         // +0x1B1 unknown: only the ctor touches it (strcpy of the empty string); no reader
};                                                                // 0x1D0 bytes

#define g_pRequestor2 g_0x007f9520     // 0x007f9520  the character select message dialog (CEverQuest::DoCharacterSelection news it; EQ_CharSelS::ProcessButton fills and Activates it); declared EQ_Requestor2* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Requestor2* g_0x007f9520;   // g_pRequestor2

#endif // EQ_REQUESTOR2_H
