// CExploreModeWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x00419cbb calls the CSidlScreenWnd ctor); `new 0x140`; vtable 0x005e4d48.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CEXPLOREMODEWND_H
#define CEXPLOREMODEWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CLabel;
class CExploreModeWnd : public CSidlScreenWnd {   // vtable 0x005e4d48
public:
    CExploreModeWnd(int* parent);
    void Activate();                                                          // 0x00419d5d (ordinary member; not a base virtual)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate)

    unsigned char   Activated;           // +0x134  Activate sets it; the ctor clears it; the scan finds no reader
    char            Unknown135[0x3];     // +0x135  no access found
    CLabel*         CharInfoLabel;       // +0x138  GetChildItem("EXW_CharInfoLabel"), xml Label
    CSidlScreenWnd* ExploreModeWindow3;  // +0x13C  GetChildItem("EXW_ExploreModeWindow3"), xml Screen

};                                                                // 0x140 bytes

#endif // CEXPLOREMODEWND_H
