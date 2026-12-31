// CCompassWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041554e calls the CSidlScreenWnd ctor); `new 0x160`; vtable 0x005e46f8.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCOMPASSWND_H
#define CCOMPASSWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CCompassWnd : public CSidlScreenWnd {   // vtable 0x005e46f8
public:
    void PickNewTarget();                                                     // 0x004157ca (MMOBUGS's list's name; ours: CalculateCompassNeedleVariation)
    virtual ~CCompassWnd();
    CCompassWnd(int* parent);
    void SetSpeed();                                                          // 0x0041584e (MMOBUGS's list's name; ours: UpdateRotationSpeed)
    void SenseHeading();                                                      // 0x004158a8
    void Activate();                                                          // 0x0041562a (ordinary member; not a base virtual)
    virtual int Draw();                                                       // 0x00413b14 (override of CXWnd::Draw, vtable +0x0c; eqgame folds it with the return-0 function there -- defined in that file)
    virtual void Deactivate();                                                // 0x00419e3c (override of CXWnd::Deactivate, vtable +0x88; eqgame folds it with CExploreModeWnd::Deactivate -- defined in that file)
    virtual int OnProcessFrame();                                             // 0x0041564d (override of CXWnd::OnProcessFrame; vtable +0xac)

    unsigned char Activated;         // +0x134  our local name active; 2 reads, 2 writes: CCompassWnd, Activate
    char          Unknown135[0x3];   // +0x135  no access found
    CScreenPieceTemplate* CompassStrip1;   // +0x138  our local name compassStrip1; 1 reads, 1 writes: CCompassWnd 0x0041554e, OnProcessFrame 0x0041564d
    CScreenPieceTemplate* CompassStrip2;   // +0x13C  our local name compassStrip2; 1 reads, 1 writes: CCompassWnd 0x0041554e, OnProcessFrame 0x0041564d
    int           NeedleTarget;      // +0x140  our local name needleTarget; 5 reads, 3 writes: PickNewTarget 0x004157ca, OnProcessFrame 0x0041564d
    int           NeedleCurrent;     // +0x144  our local name needleCurrent; 5 reads, 6 writes: OnProcessFrame 0x0041564d, SetSpeed 0x0041584e
    int           LastTime;          // +0x148  our local name lastTime; 2 reads, 2 writes: OnProcessFrame 0x0041564d, CCompassWnd 0x0041554e
    char          Unknown14C[0x4];   // +0x14C  no access found
    double        RotationSpeed;     // +0x150  the needle's turn per second (OnProcessFrame 0x0041564d scales it by elapsed ms * 0.001; SetSpeed 0x0041584e sets it and flips its sign);our local name rotationSpeed; 2 reads, 3 writes: SetSpeed 0x0041584e, OnProcessFrame 0x0041564d
    int           SenseHeadingTime;  // +0x158  SenseHeading 0x004158a8 stores 5000; OnProcessFrame 0x0041564d counts it
    char          Unknown15C[0x4];   // +0x15C  no access found

};                                                                // 0x160 bytes

#define g_pCompassWnd          g_0x0063d69c   // 0x0063d69c  new CCompassWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CCompassWnd* g_0x0063d69c;   // g_pCompassWnd

#endif // CCOMPASSWND_H
