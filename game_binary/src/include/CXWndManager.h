// CXWndManager.h -- shared class header.
// Layout and member-object forms copied from the ctor 0x0059dcf0 (its g_0x0059dcf0_t) and dtor 0x0059de80;
// vtable 0x005eb24c has ONE slot (the virtual dtor; read from the binary). Field names: the Phase 10 cosmetic pass
//; a field still UnknownXXX says why on its line.
#ifndef CXWNDMANAGER_H
#define CXWNDMANAGER_H

#include "CXWnd.h"
#include "CXPoint.h"
#include "ArrayClass.h"

class CTextureFont;
class CTextureAnimation;

// +0x90 of CXWndManager, 0x24 bytes. Mac: OnClickStick(CClickStickInfo*, unsigned int, bool) and
// QueryClickStickDropOK(CClickStickInfo*); CXWndManager passes the address of this member to OnClickStick
// (HandleLButtonDown 0x0059f270, HandleRButtonDown 0x005a02f0). Out-of-line ctor 0x005c3530 and dtor 0x005c3590.
class CClickStickInfo {   // vtable 0x005ebe24 (1 slot: the scalar deleting dtor 0x005c3570)
// MMOBUGS's and Mac's CClickStickInfo (EQClasses.h:1202-1209: constructor, virtual destructor; Mac ClickStickInfo.o, PPC the same):
// the record CXWnd's OnClickStick / OnClickStickCursor / QueryClickStickDropOK take (Zeal names those slots: 0x005749f0, 0x005749c0,
// 0x00574a20); the name is ours
public:
    CXWnd* SourceWnd;                          // +0x04 (the vptr is +0x00) DrawCursor 0x0059e320 calls its DrawCursor virtual (CXWnd's 0x00572660) in cursor mode 0x17; HandleRButtonDown 0x005a02f0 copies it to TargetWnd
    CXWnd* TargetWnd;                          // +0x08 HandleLButtonDown 0x0059f270 stores the clicked window before OnClickStick 0x005749f0
    CXRect Points;                             // +0x0C left/top = the source point, right/bottom = the target point (HandleLButtonDown 0x0059f270 stores the mouse there; HandleRButtonDown 0x005a02f0 copies left/top); the ctor 0x005c3530 zero-constructs it before its vtable store, then sets -1s
    int    Unknown01C;                         // +0x1C still unknown: nothing reads or writes it but the ctor (-1)
    int    StickData;                          // +0x20 DrawCursor 0x0059e320, HandleLButtonDown 0x0059f270 and HandleRButtonDown 0x005a02f0 act only while it is not 0 (Zeal unknownB0); no store found in the manager
    CClickStickInfo();                         // 0x005c3530
    virtual ~CClickStickInfo();                // 0x005c3590 (scalar deleting dtor 0x005c3570; vtable slot 0)
};

class CXWndManager {   // vtable 0x005eb24c (1 slot)
public:
    CXWndManager(class CSidlManager* param);   // 0x0059dcf0 (Mac, MMOBUGS's type; written class CSidlManager*, not after a forward declaration: CStmlWnd::ParseSTMLTable 0x00584540 includes this header inside its namespace pstml, where class CSidlManager; would declare a second CSidlManager)
    virtual ~CXWndManager();                   // 0x0059de80 (scalar deleting dtor 0x0059de60)
    void CheckInvalidateLastFoundWnd();        // 0x0059e6d0 (Mac, MMOBUGS; our earlier name: ResetMouseState)
    unsigned int GetKeyboardFlags() const;     // 0x0059e6f0 (const: Mac, MMOBUGS)
    int RemoveWnd(CXWnd* pWnd);                // 0x0059e610
    CXWnd* SetFocusWnd(CXWnd* wnd);            // 0x005a0770 (Mac, MMOBUGS's type)
    CXWnd* GetFocusWnd() const;                // 0x005a07c0 (Mac, MMOBUGS's type)
    CXWnd* GetFirstChildWnd(const CXWnd* parent) const;   // 0x005a0cc0 (Mac, MMOBUGS's type)
    bool IsWindowActive(const CXWnd* wnd) const;   // 0x005a0d90 (Mac, MMOBUGS's type)
    int AddFont(CTextureFont* font);           // 0x005a0e10
    void SetSystemFont(CTextureFont* font);    // 0x005a1030 (Mac, MMOBUGS's type)
    CTextureFont* GetFont(int fontIndex);      // 0x00538eaa (the font at that index; past the ends, the first)
    bool OkayToSendMouseMessage(CXWnd* wnd) const;   // 0x0059e990 (MMOBUGS, the type too; our earlier name: IsWindowInteractable)
    int HandleWheelMove(int wheelDelta);       // 0x0059f1c0
    bool IsWindowPieceDown(const CXWnd* pWnd, int piece) const;   // 0x0059fb10 (Mac, MMOBUGS's type)
    int OnWindowCloseBox(CXWnd* wnd);          // 0x0059fc50 (Mac, MMOBUGS; our earlier name: HideWindow)
    int OnWindowMinimizeBox(CXWnd* wnd);       // 0x0059fce0 (Mac, MMOBUGS; our earlier name: MinimizeWindow)
    int OnWindowTileBox(CXWnd* wnd);           // 0x0059fd30 (MMOBUGS; our earlier name: MaximizeWindow)
    char IsWindowMovingOrSizing(CXWnd* wnd) const;   // 0x005a0dc0 (Mac, MMOBUGS, the parameter and const too; our earlier name: the IsWindowActive(int) overload). Left on purpose (measured): char, not Mac / MMOBUGS's bool: as bool it compiles to 0x70 bytes, not 0x50; with CheckState bool too, 0x50 but other bytes; with CheckState char, 0x60
    void SetGlobalFadeDuration(unsigned int newDuration);   // 0x005a1050 (Mac, MMOBUGS's type)
    void SetGlobalFadeToAlpha(unsigned char newAlpha);   // 0x005a1290 (Mac, MMOBUGS, the type too; our earlier name: SetGlobalFadeAlpha)
    int HandleLButtonHeld(CXPoint pt);                        // 0x0059fd80 (Mac, MMOBUGS, the CXPoint too; our earlier name: HandleLeftMouseHold)
    int HandleLButtonUpAfterHeld(CXPoint pt);                 // 0x0059fe70 (Mac, MMOBUGS's CXPoint)
    int HandleRButtonDown(CXPoint pt);                        // 0x005a02f0 (Mac, MMOBUGS, the CXPoint too; our earlier name: ShowContextMenu, from Zeal's call handle CXWndShowContextMenu)
    int HandleLButtonUp(CXPoint pt);                          // 0x005a0160 (Mac, MMOBUGS, the CXPoint too; our earlier name: handleLeftMouseClick)
    int HandleRButtonHeld(CXPoint pt);                        // 0x0059ff70 (Mac, MMOBUGS, the CXPoint too; our earlier name: HandleRightMouseHold)
    int HandleRButtonUpAfterHeld(CXPoint pt);                 // 0x005a0060 (Mac, MMOBUGS's CXPoint)
    void OnWindowShown(CXWnd* wnd, char param2);            // 0x005a0ac0. Left on purpose (measured): char, not Mac / MMOBUGS's bool: with bool, CXWnd::Show 0x00572310, which passes its own char show, compiles to other bytes (the same 0x80)
    void BringWndToTop(CXWnd* pWnd, bool bShowChildren);    // 0x005a0b40 (Mac, MMOBUGS's bool)
    void UpdateChildAndSiblingInfo();                       // 0x0059e720 (Mac, MMOBUGS, eqgame.h 0x59E720; our earlier name: UpdateWindowManagerHierarchy)
    bool IsAllValid();                                      // 0x005a1390 (Mac, MMOBUGS's bool)
    int AddWnd(CXWnd* pWnd);                                // 0x0059e410 (Mac, MMOBUGS; our earlier name: addWindowToZOrderArray)
    CXWnd* FindWnd(CXPoint pt, int* pHitTest) const;        // 0x005a0530
    int ActivateWnd(CXWnd* w);                              // 0x005a0d50
    unsigned int GetGlobalFadeDuration() const;   // 0x005a10f0 (Mac, MMOBUGS; returns LoadIntFromUIIniFile 0x0043756d)
    unsigned long GetGlobalFadeDelay() const;   // 0x005a11b0 (Mac, MMOBUGS; returns LoadIntFromUIIniFile 0x0043756d)
    unsigned char GetGlobalAlpha() const;       // 0x005a1270 (Mac, MMOBUGS; returns LoadIntFromUIIniFile 0x0043756d)
    unsigned char GetGlobalFadeToAlpha() const;   // 0x005a1370 (Mac, MMOBUGS; returns LoadIntFromUIIniFile 0x0043756d)
    void SetGlobalFadeDelay(unsigned long delayMs);         // 0x005a1110 (Mac, MMOBUGS's type)
    void SetGlobalAlpha(unsigned char newAlpha);            // 0x005a11d0 (Mac, MMOBUGS, the type too; our earlier name: SetGlobalAlphaForAllWindows)
    CTextureFont* GetFont(CXStr fontName);                  // 0x005a0f40 (Mac, MMOBUGS, the type too; our earlier name: FindFontByName)
    int DrawCursor() const;                                 // 0x0059e320 (const: Mac, MMOBUGS)
    CXWnd* GetNextSib(const CXWnd* target) const;           // 0x005a0d00 (Mac, MMOBUGS, the type too; our earlier name: GetNextSibling)
    int NotifyAllWindows(CXWnd* sender, unsigned int msg, void* data);   // 0x005a0c00 (Mac, MMOBUGS's types)
    void CleanupWindows();                                  // 0x005a0c70 (MMOBUGS; our earlier name: ProcessWindowDestructionTimers)
    void DestroyAllWindows();                               // 0x0059dfc0 (Mac, MMOBUGS; our earlier name: cleanupWindowReferences)
    int HandleKeyboardMsg(unsigned int keyCode, bool isKeyPressed);  // 0x0059e780 (Mac, MMOBUGS's type)
    int HandleRButtonUp(CXPoint pt);                          // 0x005a0440 (Mac, MMOBUGS's CXPoint)
    int ProcessFrame();                                     // 0x005a07d0 (Mac, MMOBUGS; our earlier name: ProcessWindowTransitions)
    int DrawWindows() const;                                // 0x0059e000 (const: Mac, MMOBUGS)
    int HandleLButtonDown(CXPoint pt);                        // 0x0059f270 (Mac, MMOBUGS, the CXPoint too; our earlier name: HandleLeftMouseDown)
    int HandleMouseMove(CXPoint pt);                        // 0x0059e9e0
    const CTextureAnimation* GetCursorToDisplay() const;    // 0x005a0690 (Mac, MMOBUGS's type; the cursor to show: the window's own, a move or resize cursor, or the default)

    ArrayClass<CXWnd*> Windows;                // +0x04  the window list (AddWnd 0x0059e410, NotifyAllWindows 0x005a0c00, the dtor 0x0059de80)
    int            LastKeyCode;                // +0x14  HandleKeyboardMsg 0x0059e780 stores the key; ProcessFrame 0x005a07d0 repeats it
    unsigned int   LastKeyTime;                // +0x18  HandleKeyboardMsg's GetTickCount; the repeat timing reads it
    unsigned int   LastClickTime;              // +0x1C  HandleLButtonDown 0x0059f270: the tick minus this is the double-click delta
    unsigned int   LastMouseMoveTime;          // +0x20  HandleMouseMove stores GetTickCount; DrawWindows tests it against 0x1F4
    int            KeyRepeatCount;             // +0x24  HandleKeyboardMsg 0x0059e780 sets 1; ProcessFrame 0x005a07d0 counts it up
    CXWnd*         LastClickWnd;               // +0x28  HandleLButtonDown 0x0059f270: a double click needs the same window; RemoveWnd 0x0059e610 clears it
    CXWnd*         Unknown02C;                 // +0x2C  still unknown because no store but the ctor's was found: RemoveWnd clears it, DrawWindows calls its Draw only while DrawWindowsEnabled is 0
    CXWnd*         FocusWnd;                   // +0x30  GetFocusWnd, SetFocusWnd
    CXWnd*         ActiveWnd;                  // +0x34  HandleMouseMove 0x0059e9e0 and HandleLButtonDown 0x0059f270 work on it; ActiveWndCount counts it
    CXWnd*         ModalWnd;                   // +0x38  IsWindowActive, ActivateWnd, RemoveWnd
    CXWnd*         Hovered;                    // +0x3C  RemoveWnd, HandleMouseMove
    char           Unknown040;                 // +0x40  still unknown because nothing in our code reads or writes it
    unsigned char  OwnsSidlManager;            // +0x41  ctor: 1 if it created the CSidlManager; the dtor deletes it only then
    char           Unknown042[2];              // +0x42  still unknown because nothing in our code reads or writes it
    int            ActiveWndCount;             // +0x44  HandleLButtonDown 0x0059f270 counts ActiveWnd up; OnWindowMinimizeBox 0x0059fce0 / OnWindowTileBox 0x0059fd30 / OnWindowShown 0x005a0ac0 / OnWindowCloseBox 0x0059fc50 count down
    unsigned char  MouseIsRelative;            // +0x48  ctor 1, InitNewUI 0; HandleMouseMove adds the move to AbsMouse while set
    char           Unknown049[3];              // +0x49  still unknown because nothing in our code reads or writes it
    CXPoint        AbsMouse;                   // +0x4C  the mouse position (Zeal AbsMouseX / AbsMouseY); ctor 0x140 / 0xF0; HandleMouseMove
    unsigned char  CapsLockState;              // +0x54  HandleKeyboardMsg toggles it on scan code 0x3A
    unsigned char  ShiftKeyState;              // +0x55  scan codes 0x2A / 0x36; GetKeyboardFlags bit 1
    unsigned char  ControlKeyState;            // +0x56  scan codes 0x1D / 0x9D; GetKeyboardFlags bit 2
    unsigned char  AltKeyState;                // +0x57  scan code 0x38; GetKeyboardFlags bit 4
    unsigned char  RightAltKeyState;           // +0x58  scan code 0xB8; GetKeyboardFlags bit 8
    unsigned char  Unknown059;                 // +0x59  still unknown because nothing reads it: the ctor 0x0059dcf0 and ProcessFrame 0x005a07d0 store 0
    unsigned char  DrawWindowsEnabled;         // +0x5A  ctor 1; DrawWindows draws the window list only while set
    unsigned char  EdgeHitCounts;              // +0x5B  HandleMouseMove keeps 2-bit counts in it of the cursor passing the screen edges
    int            CursorMode;                 // +0x5C  HandleLButtonDown 0x0059f270 sets it; HandleMouseMove 0x0059e9e0 switches on it
    int            PressedPiece;               // +0x60  HandleLButtonDown 0x0059f270; IsWindowPieceDown 0x0059fb10 compares it in mode 0x15
    CXPoint        DragPoint;                  // +0x64  HandleLButtonDown 0x0059f270 stores it; HandleMouseMove 0x0059e9e0 reads it as a point
    int            Unknown06C[2];              // +0x6C  still unknown because nothing reads it directly: HandleLButtonUp 0x005a0160 passes this address (the block up to +0x8F) to OnDragDrop 0x005749a0
    CXWnd*         DragTargetWnd;              // +0x74  HandleLButtonUp 0x005a0160 stores the target window in mode 0x16, then calls its OnDragDrop 0x005749a0
    int            DragStartX;                 // +0x78  GetCursorToDisplay, mode 0x16: the drag cursor shows once the mouse leaves this point
    int            DragStartY;                 // +0x7C  as DragStartX
    CXPoint        DragPos;                    // +0x80  HandleMouseMove 0x0059e9e0 copies AbsMouse here; HandleLButtonUp 0x005a0160 stores it before OnDragDrop 0x005749a0
    char           Unknown088[8];              // +0x88  still unknown because nothing in our code reads or writes it
    CClickStickInfo            ClickStickInfo; // +0x90  HandleLButtonDown 0x0059f270 and HandleRButtonDown 0x005a02f0 pass its address to OnClickStick 0x005749f0; DrawCursor 0x0059e320
    unsigned char  ModalOn;                    // +0xB4  OkayToSendMouseMessage 0x0059e990; the ctor 0x0059dcf0 sets 0
    char           Unknown0B5[3];              // +0xB5  still unknown because nothing in our code reads or writes it
    CXStr          Unknown0B8;                 // +0xB8  still unknown because only the ctor and dtor touch it
    int            ScreenWidth;                // +0xBC  HandleMouseMove clamps the cursor to it; DrawCursor's clip rect
    int            ScreenHeight;               // +0xC0  as ScreenWidth
    ArrayClass<CTextureFont*> Fonts;           // +0xC4  AddFont, GetFont
    CTextureFont*  SystemFont;                 // +0xD4  SetSystemFont; DrawWindows
};                                             // 0xD8 bytes

// The window manager: CDisplay::InitNewUI 0x004a5866 news it here (our code's earlier name g_pCXWndManager; MMOBUGS
// pinstCXWndManager at the same address). An alias, so the link name stays g_0x00809db4.
#define g_pCXWndManager g_0x00809db4   // 0x00809db4

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CXWndManager* g_0x00809db4;   // g_pCXWndManager

// FindWnd 0x005a0530's last-found cache, which CheckInvalidateLastFoundWnd 0x0059e6d0 clears: its hit type is Mac's
// g_nLastFoundHTCode (an alias, so the link name stays g_0x00809dc8). Mac's g_ptLastFound is our g_FindWndLastPointX / Y (0x00809dd0,
// two ints) and its g_pwndLastFound our mouse_hover_window (EQMisc.h, 0x00809dd8).
// Left on purpose (measured): only the alias is here; its three users declare g_0x00809dc8 themselves. With the
// declaration here instead (extern int g_0x00809dc8, the users' own removed), the link put g_0x00809dc8 at 0x0080a328, not
// 0x00809dc8 (0 of 4).
#define g_nLastFoundHTCode g_0x00809dc8   // 0x00809dc8

#endif // CXWNDMANAGER_H
