// CSidlScreenWnd.h -- shared class header, HEADER ONLY (source; CTargetWnd work, user choice T1 (c)).
// Class + its 2 extra virtual slots copied from vtable_classes.h lines 162-165 (a generated header, retired; slots after CXWnd's 63;
// vtable 0x005ea98c). Fields +0x100..+0x133 copied from lines 123-141.
// CSidlScreenWnd class work: its ctors / dtor / GetChildItem / CreateChildren / GetSidlPiece
// define these names; +0x100..+0x123 member types fixed from the ctor/dtor bytes (sec. 4).
#ifndef CSIDLSCREENWND_H
#define CSIDLSCREENWND_H

#include "CXWnd.h"

class CScreenPieceTemplate;
class CListWnd;

// +0x108 array object: zeroed by the ctors, freed by the dtor 0x0056e680 (fields named as that dtor uses them). It is RadioGroups, the
// layout of ArrayClass<T> (ArrayClass.h) with CRadioGroup* elements (AddButtonToRadioGroup 0x0056f150 adds them); the byte ArrayClass
// keeps as its valid flag is the member Selector at +0x114 (the ctors store 1). Its name writes that instance as our file names do
// (it was a placeholder name).
// Left on purpose (measured): typed ArrayClass<CRadioGroup*> here (ArrayClass.h included, Selector and Unknown115 taken as the array's
// flag and padding), CSidlScreenWnd::LoadIniInfo 0x0056f5a0 compiles differently: at +0x333 its two Location sums take the other registers
// (re-measured; the same swap CXWnd.h's RuntimeTypes as ArrayClass2<int> gives, where six forms of those stores were tried). The
// data alone typed CRadioGroup** makes CTrackingWnd::CTrackingWnd 0x00437f45 0x352 bytes, not 0x350.
struct ArrayClass_CRadioGroupPtr {
    int** data;    // +0x00
    int   count;   // +0x04
    int   alloc;   // +0x08
    ArrayClass_CRadioGroupPtr() : data(0), count(0), alloc(0) {}
    ~ArrayClass_CRadioGroupPtr() { if (data) delete data; data = 0; alloc = 0; count = 0; }
};

class CButtonWnd;
class CSidlScreenWnd : public CXWnd {   // vtable 0x005ea98c
public:
    void AddButtonToRadioGroup(CXStr groupName, CButtonWnd* radioButton);    // 0x0056f150 (Mac, MMOBUGS; RadioGroups)
    CSidlScreenWnd(CXWnd* parent, CXStr templ, int flags, char* unknown4);  // 0x0056e1e0 (signature: MMOBUGS EQClasses.h:576)
    CSidlScreenWnd(CXWnd* parent, CXStr templ);                             // 0x0056e2b0 (2-argument form; used by CTextEntryWnd)
    CSidlScreenWnd(CXWnd* parent, unsigned int u, CXRect rect, CXStr templ); // 0x0056e0e0 (CXRect form)
#ifdef LINK_STEERING_CSidlScreenWnd   // link-steering only: defined by its producer file alone, so no other file sees this line
    explicit CSidlScreenWnd(int);   // link-steering only, defined in 0x0056e0e0_CSidlScreenWnd_CSidlScreenWnd.cpp
#endif
    virtual ~CSidlScreenWnd();                                              // 0x0056e680
    virtual void LoadIniInfo();
    virtual void StoreIniInfo();
    // X3: signatures = the definers'
    virtual int WndNotification(CXWnd* sender, unsigned int msg, void* data);   // 0x0056e920 (override of CXWnd slot 33)
    virtual int OnResize(int w, int h);       // 0x0056eb00 (override of CXWnd slot 37)
    virtual int DrawBackground() const;       // 0x0056ebb0 (override of CXWnd::DrawBackground 0x00574420, slot 8)
    virtual int OnShow();                     // 0x0056f590 (override of CXWnd slot 35)
    virtual int HandleRButtonDown(int x, int y, unsigned int flags);   // 0x005703f0 (override of CXWnd slot 17)
    void CreateChildren();                    // 0x0056f4f0
    int GetChildItem(CXStr name) const;             // 0x00570320
    CScreenPieceTemplate* GetSidlPiece(CXStr name) const;             // 0x0056efb0
    void EnableIniStorage(int param1, char* param2);   // 0x00570250
    void StoreIniVis();                       // 0x005701e0
    void Init1(CXWnd* parent, CXStr str, int enableIniStorage, char* iniStorageName);   // 0x0056e510
    void SetScreen(CXStr param);              // 0x0056e7a0
    void LoadSidlScreen();                    // 0x0056e810
    void Init(CXWnd* parent, unsigned int xmlIndex, CXRect rect, CXStr str, int opacity, char* pKeyBindStr);   // 0x0056e380
    void CalculateVSBRange();                 // 0x0056e9a0
    void CalculateHSBRange();                 // 0x0056ea50
    void LoadIniListWnd(CListWnd* listWnd, char* listName);    // 0x00570440
    void StoreIniListWnd(const CListWnd* listWnd, char* listName);   // 0x00570500
    int ConvertToRes(int pos, int size, int oldMax, int newMax);     // 0x005702a0 (thiscall: callers set ECX; `this` unused)
    static int DrawSidlPiece(CScreenPieceTemplate* pPiece, CXRect rect, CXRect clip);   // 0x0056ed00 (cdecl; callers clean 0x24)
    static CXRect CalculateSidlPieceCoordinates(CScreenPieceTemplate* piece, int offsetX, int offsetY);   // 0x0056f0f0 (definer's own parameter list; callers clean 0x18)

    // member data (+0x00..+0xFB are CXWnd's)
    unsigned char                     Unknown0FC;         // +0x0FC  a ctor stores 0; no reader
    unsigned char                     Unknown0FD[3];      // +0x0FD  no access
    CXStr                             SidlScreen;         // +0x100  ctor parameter; LoadSidlScreen
    CScreenPieceTemplate*             SidlPiece;          // +0x104  GetSidlPiece, CreateChildren
    ArrayClass_CRadioGroupPtr         RadioGroups;        // +0x108  the dtor frees each element. Zeal ties this area to AddButtonToRadioGroup 0x0056f150
    unsigned char                     Selector;           // +0x114  Zeal; the ctors store 1; no reader
    unsigned char                     Unknown115[3];      // +0x115  no access
    unsigned char                     IniVisible;         // +0x118  LoadIniInfo stores the saved value; StoreIniVis stores IsVisible != 0. Zeal: PushToSelector
    unsigned char                     Unknown119[3];      // +0x119  no access
    unsigned long                     EnableINIStorage;   // +0x11C  LoadIniInfo bits: 1 position, 2 size, 8 fade and lock, 0x10 BGTint, 0x100 visibility
    CXStr                             INIStorageName;     // +0x120  the ini section in LoadIniInfo and StoreIniInfo
    int                               IniResolutionX;     // +0x124  init 640; LoadIniInfo: sprintf("XPos%dx%d", this, IniResolutionY) and ConvertToRes. Zeal is wrong here
    int                               IniResolutionY;     // +0x128  init 480; "YPos%dx%d"
    int                               ContextMenu;        // +0x12C  Zeal menu id; init -2; HandleRButtonDown
    CXWnd*                            FirstVScrollChild;  // +0x130  CreateChildren stores the first child whose WindowStyleFlags has bit 1, which CControlTemplate sets from the XML Style_VScroll, and tests it only for 
};

#endif // CSIDLSCREENWND_H
