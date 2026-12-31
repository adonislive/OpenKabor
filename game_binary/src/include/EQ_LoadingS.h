// EQ_LoadingS.h -- shared class header.
// Base EQ_Overlay (the ctor 0x00452912 calls the EQ_Overlay ctor); `new 0x2c8`; vtable 0x005e77c0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef EQ_LOADINGS_H
#define EQ_LOADINGS_H

#include "EQ_Overlay.h"
#include "CXStr.h"
#include "CXRect.h"

class EQ_LoadingS : public EQ_Overlay {   // vtable 0x005e77c0
public:
    EQ_LoadingS();                                                            // 0x00452912
    virtual ~EQ_LoadingS();         // 0x00452a30 (scalar deleting dtor 0x00452a14; vtable slot 3)
    virtual void Activate();                                                  // 0x00452dd9 (override of EQ_Overlay::Activate, vtable slot 1)
    virtual void DefineImages() {}   /* inline */                                              // 0x0043fd0c (the class's own virtual, vtable slot 4, eqgame's shared code, folded; Mac EQ_LoadingS::DefineImages(); was g_0x0043fd0c)
    void draw();                                                              // 0x00452a3b
    void WriteTextHD(char*, int, int, short, int);                            // 0x00452de9
    void SetProgressBar(int, const char*);                                    // 0x00452ff7 (const char*: Mac, PPC, MMOBUGS's list)
    int SetProgressBar2_();                                                   // 0x004530b2

    int   Unknown080;               // +0x80 unknown: draw stores 1 at its end, DoLoadScreen 0; no reader found
    int   Unknown084;               // +0x84 unknown: only 0 is stored (ctor, DoLoadScreen)
    char  Unknown088[0x20];         // +0x88 unknown: no access found in our code
    int   Unknown0A8[4];            // +0xA8 unknown: a rect only the ctor sets (SetRect 0x19, 0x125, 0x259, 0x15D); nothing reads it -- draw places the bar from constants (x 179..471, y 465..479)
    short Unknown0B8;               // +0xB8 unknown: only Activate stores it (0)
    char  Unknown0BA[0xA];          // +0xBA unknown: no access found in our code
    char  ProgressText[0x200];      // +0xC4 the text under the bar (SetProgressBar formats it; draw prints it)
    int   Progress;                 // +0x2C4 percent done, capped at 100 (SetProgressBar; draw sizes the bar from it)
};                                                                // 0x2C8 bytes

#define g_pLoadingS g_0x007f9594       // 0x007f9594  the loading screen (CEverQuest::DoLoadScreen news it); a C++ global, declared EQ_LoadingS* (link name _g_0x007f9594oadingS@@A)

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_LoadingS* g_0x007f9594;   // g_pLoadingS

#endif // EQ_LOADINGS_H
