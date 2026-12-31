// EQ_Requestor.h -- shared class header.
// Base EQ_Overlay (the ctor 0x00496498 calls the EQ_Overlay ctor); `new 0x62c`; vtable 0x005e7960.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_REQUESTOR_H
#define EQ_REQUESTOR_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"
#include "Packets.h"   // resurrectMsg (ResurrectPacket)

class EQ_Requestor : public EQ_Overlay {   // vtable 0x005e7960
public:
    EQ_Requestor();                                                           // 0x00496498
    virtual ~EQ_Requestor();                                                  // 0x004965d9 (vtable slot 3)
    virtual void ProcessButton(short, short);                                 // 0x00496acd (override of EQ_Overlay::ProcessButton 0x004d0c0e; vtable slot 0)
    virtual void Activate();                                                  // 0x0049717b (override of EQ_Overlay::Activate; vtable slot 1)
    virtual void Deactivate(int bExpire);                                     // 0x0049724b (the class's own virtual, vtable slot 4 +0x10; Mac EQ_Requestor::Deactivate(int))
    void ExpireRequestor();                                                   // 0x00496611
    void draw();                                                              // 0x004967a6
    void DrawText();                                                          // 0x004968ee

    int   YesRect[4];               // +0x80 the first button (Activate sets it; draw shows it pressed or not)
    int   NoRect[4];                // +0x90 the second button
    int   MouseDown;                // +0xA0 set while the mouse is down on the dialog (LMouseDown); ProcessButton then only records PressedButton
    short PressedButton;            // +0xA4 the button held down, -1 = none (draw; LMouseUp clears it)
    char  Unknown0A6[0x2];          // +0xA6 unknown: no access found in our code
    resurrectMsg ResurrectPacket;   // +0xA8 the resurrect offer (Packets.h), sent back as 0x419B with the yes / no answer in consent; the same as CConfirmationDialog +0x204
    _EQSuccessfulHit PendingHit;    // +0x18C a hit report (Packets.h): sent as 0x4058 and passed to ReportSuccessfulHit
    short GmTargetId;               // +0x1A4 request types 0xB / 0xC: the target's spawn id (packets 0x41C2 / 0x40D2)
    char  Unknown1A6[0x2];          // +0x1A6 unknown: no access found in our code
    float GmTargetLevel;            // +0x1A8 request type 0xB: the level in packet 0x41C2 ("Setting target level to %4.2f")
    int   GmBuffLevel;              // +0x1AC request type 0xC: the level in packet 0x40D2 ("Buffing up target to level %d.")
    int   GuildWarData;             // +0x1B0 the guild war / peace packet's +0x84, sent back with the answer
    unsigned char GuildRank;        // +0x1B4 the guild invite packet's +0x84 (ProcessButton reads it zero-extended)
    char  Unknown1B5[0x1];          // +0x1B5 unknown: no access found in our code
    short GuildId;                  // +0x1B6 the guild invite / war packet's +0x80
    int   ExpireTime;               // +0x1B8 when the dialog expires (draw then closes it with the expire answer)
    unsigned char RequestType;      // +0x1BC what the dialog asks (the switches in ProcessButton and ExpireRequestor)
    char  TargetName[30];           // +0x1BD CEverQuest::Kill's target name
    char  KillerName[30];           // +0x1DB CEverQuest::Kill's killer name
    char  Message[0x400];           // +0x1F9 the dialog text (DrawText)
    char  RequesterName[30];        // +0x5F9 the inviter (guild invite), or the guild name (guild war / peace)
    char  Surname[21];              // +0x617 CEverQuest::Surname's name, sent with the confirmation
};                                                                // 0x62C bytes

#define g_pRequestor g_0x007f9550      // 0x007f9550  the yes / no dialog (CEverQuest::InitOverlays news it; the message handlers fill it and Activate it); declared EQ_Requestor* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Requestor* g_0x007f9550;   // g_pRequestor

#endif // EQ_REQUESTOR_H
