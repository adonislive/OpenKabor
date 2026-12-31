// EQ_Guide.h -- shared class header.
// Base EQ_Overlay (the ctor 0x0044d630 calls the EQ_Overlay ctor); `new 0x2970`; vtable 0x005e77a0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_GUIDE_H
#define EQ_GUIDE_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"
#include "Packets.h"   // petitionQtype, message 0x418E

class EQ_Guide : public EQ_Overlay {   // vtable 0x005e77a0
public:
    EQ_Guide();                                                               // 0x0044d630
    virtual ~EQ_Guide();            // 0x0044d7ad (scalar deleting dtor 0x0044d791; vtable slot 3)
    virtual void Activate();                                                  // 0x0044d7b8 (override of EQ_Overlay::Activate, vtable slot 1)
    void draw();                                                              // 0x0044dd0b
    void drawBorders();                                                       // 0x0044f664
    void Inquire(char*);                                                      // 0x0044f85a (char*: Mac, PPC)
    void Praise(char*);                                                       // 0x0044f954 (char*: Mac, PPC)
    void Warn(char*);                                                         // 0x0044fa75 (char*: Mac, PPC)
    void Edit(char*);                                                         // 0x0044fb96 (char*: Mac, PPC)
    virtual void Deactivate();                                                // 0x0044dcf9 (override of EQ_Overlay::Deactivate)
    virtual void ProcessButton(short, short);                                 // 0x0044ee1d (override of EQ_Overlay::ProcessButton)

    int   ApprovalTime;             // +0x80 when the name approval was asked (HandleWorldMessage EqGetTime); draw gives up after 0x61A8 ms
    int   Unknown084;               // +0x84 unknown: only the ctor stores it (0)
    int   PreviousPage;             // +0x88 the Page HandleWorldMessage saves; draw restores it; -1 none
    int   Page;                     // +0x8C the view: 0 the PETITION button, 1 the queue, 2 one petition, 3 name approval, 4 a soulmark inquiry
    int   ShowBorders;              // +0x90 drawBorders runs while set (the ctor 1)
    int   Unknown094;               // +0x94 unknown: only the ctor stores it (0)
    char  Unknown098[0x4];          // +0x98 unknown: no access found in our code
    int   WaitingForPetition;       // +0x9C set with "RETRIEVING PETITION" (ProcessButton); msg_pq_checkout 0x004e42cf clears it; ProcessButton returns while set
    int   UnavailableChecked;       // +0xA0 the UNAVAILABLE box (ProcessButton toggles it; draw colours the label)
    int   LogBugChecked;            // +0xA4 the LOG BUG box
    int   LogFeedbackChecked;       // +0xA8 the LOG FEEDBACK box
    int   LogGuideLogChecked;       // +0xAC the LOG GUIDELOG box
    int   ListUpdating;             // +0xB0 the queue is updating (msg_pq_update); ProcessButton refuses with "PROCESSING UPDATE AND SORT ON LIST"
    char  ApprovalHandle[30];       // +0xB4 string 0x877's first value ("Player handle %1 ... name %2")
    char  ApprovalName[30];         // +0xD2 string 0x877's second value
    int   ApprovalRace;             // +0xF0 string 0x878 ("The player is a %1 %2") through GetRaceDesc
    int   ApprovalClass;            // +0xF4 string 0x878 through GetClassDesc
    char  Unknown0F8[30];           // +0xF8 unknown: HandleWorldMessage copies the packet's +0x68 here; no reader
    char  Unknown116;               // +0x116 unknown: draw stores 1 on the approval timeout, HandleWorldMessage 0; no reader
    char  Unknown117[0x1];          // +0x117 unknown: no access found in our code
    petitionQtype Petition;         // +0x118 message 0x418E's record (0x8AC bytes, GmText included, to +0x9C4): msg_pq_checkout 0x004e42cf copies it in, draw shows its fields (strings 0x868 .. 0x876, 0x55D), ProcessButton sends 0x419E / 0x419F / 0x41A0..0x41A3 from it
    char  GmTextEdit[0x400];        // +0x9C4 the GM text being edited (strcpy from GmText)
    int   EntryIndex;               // +0xDC4 the soulmark entry shown (draw indexes Entries with it)
    int   PrevEntry;                // +0xDC8 draw shows PREV when >= 0
    int   NextEntry;                // +0xDCC draw shows NEXT when >= 0
    sMark         Entries[12];      // +0xDD0 the soulmark entries, Packets.h's sMark: HandleWorldMessage copies message 0x41D0's 12, ProcessButton sends them back as 0x41D1
    int   ButtonRects[100][4];      // +0x2330 the buttons' rects, indexed by button id (drawBorders)
};                                                                // 0x2970 bytes

#define g_pGuide g_0x007f9524          // 0x007f9524  the guide window (CEverQuest::InitOverlays news it); declared EQ_Guide* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Guide* g_0x007f9524;   // g_pGuide

#endif // EQ_GUIDE_H
