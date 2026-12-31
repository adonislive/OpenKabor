// CXWnd.h -- shared class header.
// Virtual slot order: copied from vtable_classes.h lines 26-153 (a generated header, retired; tools/gen_vtable_classes.py;
// signatures Zeal / MMOBUGS, slot addresses from the binary vtable 0x005eaa94).
// Data members +0x04..+0xFB: copied from lines 19-86 (its +0xFC
// line moved to the derived classes, X3).
#ifndef CXWND_H
#define CXWND_H

#include "CXRect.h"

#include "CXStr.h"   // CXStr members (+0x60 / +0x64 / +0x84; ctor 0x00570e20)
struct CXPoint;
struct CXSize;
struct HICON__;
typedef HICON__* HCURSOR;   // as windows.h (STRICT): HCURSOR = HICON. No compiled file uses it; left on purpose (measured): without these two lines CEverQuest::DoMainLoop 0x0053df6e compiles 3 bytes shorter
class CXWndManager; struct SDragDropInfo; class CClickStickInfo;   // SDragDropInfo a struct, as MMOBUGS has it (EQClasses.h:501, 504, 538); CClickStickInfo a class, as MMOBUGS has it (EQClasses.h:56, 1202)
class CXWndDrawTemplate;
class CTextureFont;
class CTAFrameDraw;
class CButtonDrawTemplate;
class CTextureAnimation;

// ArrayClass2_int (named for Mac's ArrayClass2<int>, eqmac.exe ArrayClass2<int>::Assure, ours 0x005706f0; until then a placeholder
// name) is CXWnd's RuntimeTypes, the layout of the
// attested template ArrayClass2<T> (eqmac.exe) with int elements (Mac IsType(EWndRuntimeType)): each window ctor appends its own int type id
// -- CXWnd 0, CEditWnd 2, CPageWnd 4, CTabWnd 5, CCheckBoxWnd 13, CSliderWnd 0xF, CLabel 0x10 ("unverified" before).
// Left on purpose (measured): it is not ArrayClass2.h's template. Typed ArrayClass2<int> -- ArrayClass2.h included here, the users on
// its member names, the dtor's fold line, name_va.txt row and dedefine.txt rows renamed -- every user and the CXWnd ctor / dtor compile to the
// same code, but CSidlScreenWnd::LoadIniInfo 0x0056f5a0 does not: at +0x333 its two Location sums take the other registers (12 bytes, 0 of 4).
// Six source forms of those two stores and the include placed after CXStr.h or just before the class leave the same swap. Derived from
// ArrayClass2<int> under this name instead, the CTrackingWnd ctor 0x00437f45 compiles to 850 bytes, not 848. So the layout stays written out.
// Its fields carry ArrayClass2.h's names. The page table (Pages / Count / PageCount, +0x0C) is a member of its own whose dtor frees the pages
// (measured): with that loop in the array's own dtor instead, ??1ArrayClass2_int (0x00580b70, 0x50 bytes) is made right after
// the CXWnd ctor 0x00570e20 instead of last in its object, and ~CXWnd 0x005711e0's object makes it 0x35 bytes long.
struct ArrayClass2_int_PageTable {   // +0x0C inside the array (+0xB8 in CXWnd; destroyed by ~CXWnd)
    int** Pages;
    int Count;
    int PageCount;
    ~ArrayClass2_int_PageTable() {
        int i = 0;
        while (i < PageCount) { delete Pages[i]; i++; }   // delete-expressions, as ~CXWnd 0x005711e0 needs
        delete Pages;
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};
struct ArrayClass2_int {
    int PageSize;
    int PageMask;
    int PageShift;
    ArrayClass2_int_PageTable PageTable;   // +0x0C Pages / Count / PageCount
    char Valid;
    ArrayClass2_int() {
        int zero = 0;
        PageSize = 1;
        PageShift = zero;
        do {
            PageSize <<= 1;
            PageShift++;
        } while (PageSize < 0x20);
        PageMask = PageSize - 1;
        PageTable.Pages = 0;
        PageTable.Count = zero;
        PageTable.PageCount = zero;
        Valid = 1;
    }
};

class CParamScreenPiece;   // SetAttributesFromSidl's parameter
class CXWnd {   // vtable 0x005eaa94
public:
    // [ 0] 0x004022fa sub_0x004022fa
    virtual bool IsValid();       // was "= 0" in the generated vtable_classes.h (retired); the binary slot has a body (0x004022fa)
    // [ 1] 0x005711c0 CXWnd_~CXWnd
    virtual ~CXWnd();             // was "void* Deconstructor(bool)"; real virtual dtor
    // [ 2] 0x005723b0 CXWnd_DrawNC
    virtual int DrawNC() const;
    // [ 3] 0x00402314 EQTRACE
    virtual int Draw() { return 0; }
    // [ 4] 0x00402314 EQTRACE
    virtual int PostDraw() { return 0; }
    // [ 5] 0x00572660 CXWnd::DrawCursor
    virtual int DrawCursor(CXPoint pt, CXRect rect, bool& show);   // 0x00572660 ret 0x1C; Mac DrawCursor(CXPoint, CXRect, bool&)
    // [ 6] 0x00558891 sub_0x00558891
    virtual int DrawChildItem(const CXWnd*, void*) const;   // slot 6 = 0x00558891 (xor eax,eax; ret 8), the code OnResize shares (Mac's parameters)
    // [ 7] 0x00402314 EQTRACE
    virtual int DrawCaret() { return 0; }
    // [ 8] 0x00574420 CXWnd::DrawBackground
    virtual int DrawBackground() const;
    // [ 9] 0x005747b0 CXWnd::DrawTooltip
    virtual int DrawTooltip(const CXWnd* wnd) const;
    // [10] 0x00573730 CXWnd::GetMinimizedRect
    virtual CXRect GetMinimizedRect() const;   // 0x00573730 (Mac const)
    // [11] 0x005729b0 CXWnd::DrawTitleBar
    virtual int DrawTitleBar(CXRect rect) const;
    // [12] 0x00573e80 CXWnd::GetCursorToDisplay
    virtual CTextureAnimation* GetCursorToDisplay() const;
    // [13] 0x005752f0 CXWnd::HandleLButtonDown. Slots 13-23 keep (int x, int y, unsigned int flags) and slot 24 (int x, int y, int delta, unsigned int flags): Mac / MMOBUGS's CXPoint forms make CEverQuest::DoMainLoop 0x0053df6e 0x13C6 bytes, not 0x13C9
    virtual int HandleLButtonDown(int x, int y, unsigned int flags);
    // [14] 0x00575320 CXWnd::HandleLButtonUp
    virtual int HandleLButtonUp(int x, int y, unsigned int flags);
    // [15] 0x00575350 CXWnd::HandleLButtonHeld
    virtual int HandleLButtonHeld(int x, int y, unsigned int flags);
    // [16] 0x00575380 CXWnd::HandleLButtonUpAfterHeld
    virtual int HandleLButtonUpAfterHeld(int x, int y, unsigned int flags);
    // [17] 0x005753b0 CXWnd::HandleRButtonDown
    virtual int HandleRButtonDown(int x, int y, unsigned int flags);
    // [18] 0x005753e0 CXWnd::HandleRButtonUp
    virtual int HandleRButtonUp(int x, int y, unsigned int flags);
    // [19] 0x00575410 CXWnd::HandleRButtonHeld
    virtual int HandleRButtonHeld(int x, int y, unsigned int flags);
    // [20] 0x00575440 CXWnd::HandleRButtonUpAfterHeld
    virtual int HandleRButtonUpAfterHeld(int x, int y, unsigned int flags);
    // [21] 0x005754a0 CXWnd::HandleWheelButtonDown
    virtual int HandleWheelButtonDown(int x, int y, unsigned int flags);
    // [22] 0x005754d0 CXWnd::HandleWheelButtonUp
    virtual int HandleWheelButtonUp(int x, int y, unsigned int flags);
    // [23] 0x00575500 CXWnd::HandleMouseMove
    virtual int HandleMouseMove(int x, int y, unsigned int flags);
    // [24] 0x00574ec0 CXWnd::HandleWheelMove (its CXPoint form: the slot 13 note)
    virtual int HandleWheelMove(int x, int y, int delta, unsigned int flags);
    // [25] 0x00574e80 CXWnd::TranslateKeyboardMsg
    virtual int TranslateKeyboardMsg(unsigned int msg, unsigned int flags, bool down, bool& handled);   // Mac TranslateKeyboardMsg(unsigned int, unsigned int, bool, bool&); ret 0x10
    // [26] 0x00574ea0 CXWnd::HandleKeyboardMsg
    virtual int HandleKeyboardMsg(unsigned int msg, unsigned int flags, bool down);   // 0x00574ea0 Mac HandleKeyboardMsg(unsigned int, unsigned int, bool); ret 0xc
    // [27] 0x005749a0 CXWnd::OnDragDrop
    virtual int OnDragDrop(SDragDropInfo* info);
    // [28] 0x005749c0 CXWnd::GetDragDropCursor
    virtual CTextureAnimation* GetDragDropCursor(SDragDropInfo* info) const;
    // [29] 0x005749d0 CXWnd::QueryDropOK
    virtual bool QueryDropOK(SDragDropInfo* info) const;   // 0x005749d0 (Mac QueryDropOK(SDragDropInfo*) const)
    // [30] 0x005749f0 CXWnd::OnClickStick
    virtual int OnClickStick(CClickStickInfo* info, unsigned int flags, bool b);   // 0x005749f0 (Mac OnClickStick(CClickStickInfo*, unsigned int, bool))
    // [31] 0x005749c0 CXWnd::OnClickStickCursor (folded on GetDragDropCursor)
    virtual CTextureAnimation* OnClickStickCursor(CClickStickInfo* info) const;
    // [32] 0x00574a20 CXWnd::QueryClickStickDropOK
    virtual bool QueryClickStickDropOK(CClickStickInfo* info) const;   // 0x00574a20 (Mac QueryClickStickDropOK(CClickStickInfo*) const)
    // [33] 0x00575470 CXWnd::WndNotification
    virtual int WndNotification(CXWnd* sender, unsigned int msg, void* data);
    // [34] 0x0056e0b0 sub_0x0056e0b0
    virtual void Deactivate();
    // [35] 0x00402314 EQTRACE
    virtual int OnShow() { return 0; }                 // returns int: CSidlScreenWnd::OnShow 0x0056f590 returns 0
    // [36] 0x00402301 sub_0x00402301
    virtual int OnMove(CXRect oldRect);                       // returns int: MoveAndInvalidate 0x00573600 returns it (X5)
    // [37] 0x00558891 sub_0x00558891
    virtual int OnResize(int w, int h);   // returns int: CSidlScreenWnd::OnResize 0x0056eb00 returns it
    // [38] 0x00402306 sub_0x00402306
    virtual void OnMinimizeBox();
    // [39] 0x00573aa0 CXWnd::OnTileBox
    virtual int OnTileBox();               // 0x00573aa0 (returns 0)
    // [40] 0x00402314 EQTRACE
    virtual int OnTile() { return 0; }                  // 0x00402314 = xor eax, eax; ret (binary)
    // [41] 0x00402317 sub_0x00402317
    virtual int OnSetFocus(CXWnd* old) { return 0; }    // 0x00402317 = xor eax, eax; ret 4 (binary)
    // [42] 0x00402317 sub_0x00402317
    virtual int OnKillFocus(CXWnd* next) { return 0; }  // 0x00402317 (binary)
    // [43] 0x00573490 CXWnd_OnProcessFrame
    virtual int OnProcessFrame();
    // [44] 0x005744d0 CXWnd::OnVScroll
    virtual int OnVScroll(unsigned long action, int pos);   // MMOBUGS EScrollCode (typedef DWORD); see 0x005744d0
    // [45] 0x005745c0 CXWnd::OnHScroll
    virtual int OnHScroll(unsigned long action, int pos);   // MMOBUGS EScrollCode (typedef DWORD); see 0x005744d0
    // [46] 0x005a7400 CXWnd::OnBroughtToTop
    virtual int OnBroughtToTop();
    // [47] 0x00402317 sub_0x00402317
    virtual int OnActivate(CXWnd* old) { return 0; }    // 0x00402317 (binary)
    // [48] 0x00402317 sub_0x00402317
    virtual int AboutToDeleteWnd(CXWnd* wnd) { return 0; }   // 0x00402317 (binary)
    // [49] 0x005a7210 CXWnd::RequestDockInfo
    virtual int RequestDockInfo(int mode, CXWnd* wnd, CXRect* rect);   // 3 args: Move / MoveAndInvalidate push 3 (X5)
    // [50] 0x0040231c CXWnd_GetTooltip
    virtual CXStr GetTooltip() const;   // by value, as the definer DrawTooltipAtPoint 0x00574800 calls it (X4)
    // [51] 0x00571360 CXWnd::HitTest
    virtual int HitTest(CXPoint pt, int* result) const;   // CXPoint by value: GetChildWndAt 0x00573c80 / FindWnd 0x005a0530 (X5)
    // [52] 0x00571540 CXWnd::GetHitTestRect
    virtual CXRect GetHitTestRect(int which) const;                  // 0x00571540 (Mac / PPC GetHitTestRect(int) const)
    // [53] 0x005714b0 CXWnd_GetInnerRect
    virtual CXRect GetInnerRect() const;                         // 0x005714b0 (Mac / PPC GetInnerRect() const)
    // [54] 0x00572390 CXWnd::GetClientRect
    virtual CXRect GetClientRect() const;                        // 0x00572390 (Mac / PPC GetClientRect() const)
    // [55] 0x00573d50 CXWnd::GetMinSize
    virtual CXSize* GetMinSize(CXSize* out) const;            // Mac / MMOBUGS GetMinSize() const; the out pointer kept (measured, 0x00573d50)
    // [56] 0x0040234b sub_0x0040234b
    virtual CXSize GetUntileSize();
    // [57] 0x00402365 sub_0x00402365
    virtual bool IsPointTransparent(int x, int y);
    // [58] 0x0040236a sub_0x0040236a
    virtual void SetDrawTemplate(CXWndDrawTemplate* tmpl);
    // [59] 0x00402377 CXWnd_SetWindowTextA
    virtual void SetWindowTextA(CXStr text);
    // [60] 0x005746b0 CXWnd::SetVScrollPos
    virtual int SetVScrollPos(int pos);
    // [61] 0x00574f60 CXWnd_UpdateWindowPositionAndStyle
    virtual void SetAttributesFromSidl(CParamScreenPiece* screenPiece);
    // [62] 0x0043fd0c sub_0x0043fd0c
    virtual void OnReloadSidl() {}   /* inline (pick any), as the original reading */

    // non-virtual members (X4: names = callgraph CXWnd_*, signatures = the definers')
    CXWnd(CXWnd* parentWnd, unsigned int xmlIndex, CXRect rect);   // 0x00570e20 (Mac CXWnd(CXWnd*, unsigned int, CXRect))
    int Show(char show, char bringToTop);           // 0x00572310
    bool IsReallyVisible() const;                   // 0x00573c30 (MMOBUGS bool IsReallyVisible() const)
    CXRect GetScreenRect() const;                   // 0x005751c0 (Mac / PPC GetScreenRect() const)
    CXRect GetRelativeRect() const;                 // 0x005750c0 (Mac / PPC GetRelativeRect() const)
    void DrawTooltipAtPoint(CXPoint pt) const;      // 0x00574800 (Mac, MMOBUGS DrawTooltipAtPoint(CXPoint) const)
    int Resize(int width, int height);              // 0x005752a0
    int Move(CXPoint pt);                           // 0x00573560 (Mac Move(CXPoint), MMOBUGS int Move(CXPoint))
    int MoveAndInvalidate(CXRect r);                // 0x00573600 (Mac Move(CXRect), MMOBUGS Move1; kept: a second Move changes the CTrackingWnd ctor 0x00437f45, see 0x00573600)
    void Bottom();                                  // 0x00574a40 (Mac Bottom())
    void Center();                                  // 0x00574a80 (PPC Center())
    CXWnd* GetChildWndAt(CXPoint pt) const;         // 0x00573c80 (Mac, MMOBUGS CXWnd* GetChildWndAt(CXPoint) const)
    void SetZLayer(int z);                          // 0x00575690
    CXWnd* GetFirstChildWnd() const;                // 0x00573d10 (Mac, MMOBUGS GetFirstChildWnd() const)
    CXWnd* GetNextSib() const;                      // 0x00573d30 (PPC GetNextSib() const)
    CXWnd* GetNextChildWnd(CXWnd* child) const;     // 0x00573c60 (MMOBugs GetNextChildWnd(CXWnd*) const; PPC has none)
    int DrawChildren() const;                       // 0x00574330 (MMOBugs DrawChildren() const; PPC has none)
    CXWnd* GetChildItem(CXStr name) const;          // 0x00575530 (PPC GetChildItem(CXStr) const)
    void SetLookLikeParent();                       // 0x00574bf0
    const CTAFrameDraw* GetBorderFrame() const;               // 0x00575020 (PPC GetBorderFrame() const; MMOBUGS const CTAFrameDraw*)
    const CTAFrameDraw* GetTitlebarHeader() const;            // 0x00575040 (MMOBUGS const CTAFrameDraw* GetTitlebarHeader() const)
    const CButtonDrawTemplate* GetCloseBoxTemplate() const;          // 0x00575060 (MMOBUGS const CButtonDrawTemplate* GetCloseBoxTemplate() const)
    const CButtonDrawTemplate* GetMinimizeBoxTemplate() const;       // 0x00575080 (MMOBUGS const CButtonDrawTemplate* GetMinimizeBoxTemplate() const)
    const CButtonDrawTemplate* GetTileBoxTemplate() const;           // 0x005750a0 (MMOBUGS const CButtonDrawTemplate* GetTileBoxTemplate() const)
    CXStr GetWindowTextA() const;                   // 0x004082f6 (PPC GetWindowTextA() const; a copy of Text +0x60)
    void SetFirstChildPointer(CXWnd* p);            // 0x005756b0 (Mac / MMOBUGS SetFirstChildPointer(CXWnd*))
    void SetNextSibPointer(CXWnd* p);               // 0x005756c0 (Mac / MMOBUGS SetNextSibPointer(CXWnd*))
    CXRect GetClientClipRect() const;               // 0x00574c10 (Mac / PPC GetClientClipRect() const)
    CXRect GetScreenClipRect() const;               // 0x00574d30 (Mac / MMOBUGS GetScreenClipRect() const)
    CXWnd* SetFocus();                              // 0x00572290 (Mac SetFocus(), MMOBUGS CXWnd* SetFocus())
    bool HasFocus() const;                          // 0x005722f0 (PPC HasFocus() const; bool as MMOBUGS has it)
    void ClrFocus();                                // 0x005722c0 (PPC ClrFocus())
    char IsActive() const;                          // 0x00574e40 (MMOBUGS bool IsActive() const; PPC has none). char kept: as bool it is 16 bytes longer, converting CXWndManager::IsWindowActive 0x005a0d90's char
    void Left();                                    // 0x00574b50
    char SetMouseOver(bool val);                    // 0x005756d0 (Mac SetMouseOver(bool)). The char return stays: MMOBUGS's void changes the function's own bytes

    // The CXWnd functions not declared above.
    // Names / parameters per the map (Mac / PPC / MMOBugs as noted there); return types not yet checked against each definer.
    bool IsType(int type) const;                    // 0x00571300 (Mac IsType(EWndRuntimeType) const; int as its definer has it)
    int DrawCloseBox() const;                       // 0x005726b0 (Mac DrawCloseBox() const)
    int DrawMinimizeBox() const;                    // 0x005727b0 (Mac DrawMinimizeBox() const)
    int DrawTileBox() const;                        // 0x005728b0 (Mac DrawTileBox() const)
    int DrawVScrollbar(int scrollMax, int scrollPos, int downPiece) const;  // 0x00572c30 (Mac DrawVScrollbar(int, int, int) const)
    int DrawHScrollbar(int scrollMax, int scrollPos, int pressedPiece) const;  // 0x00573060 (Mac DrawHScrollbar(int, int, int) const)
    void Refade();                                  // 0x00573550 (Mac Refade())
    int ProcessTransition();                        // 0x00573780 (Mac ProcessTransition())
    void BringToFront(bool top);                    // 0x00573a80 (Zeal BringToFront; MMOBUGS, Mac BringToTop(bool))
    void StartFade(unsigned char alpha, unsigned int duration);   // 0x00573af0 (MMOBugs StartFade(unsigned char, unsigned int))
    int Minimize(bool minimize);                    // 0x00573b30 (Mac Minimize(bool))
    int DoAllDrawing() const;                       // 0x00573fb0 (PPC DoAllDrawing() const)
    static int DrawLasso(CXRect r, unsigned long color, CXRect clip);         // 0x005741b0 (Mac static DrawLasso)
    void BringChildWndToTop(CXWnd* child);          // 0x00574370 (Mac BringChildWndToTop(CXWnd*))
    static int DrawColoredRect(CXRect r, unsigned long color, CXRect clip);   // 0x00574380 (Mac static DrawColoredRect)
    static CXRect GetTooltipRect(CXSize size);      // 0x005746f0 (Mac static GetTooltipRect(CXSize))
    static CXRect GetTooltipRect(CXPoint pt, CXSize size);   // 0x00574750 (MMOBugs static GetTooltipRect(CXPoint, CXSize))
    bool IsDescendantOf(const CXWnd* wnd) const;    // 0x00574e50 (Mac IsDescendantOf(const CXWnd*) const)
    void SetKeyTooltip(int key, int mod);           // 0x005756f0 (Mac SetKeyTooltip(int, int))
    CXStr GetXMLTooltip() const;                    // 0x005757f0 (PPC GetXMLTooltip() const)
    void SetTooltip(CXStr text);                    // 0x00408365 (PPC SetTooltip(CXStr))
    void SetXMLTooltip(CXStr text);                 // 0x0059cb30 (PPC SetXMLTooltip(CXStr))
    static CXWndManager* sm_pMgr;                   // 0x00809c34 (Mac CXWnd::sm_pMgr)
    static CXWndDrawTemplate sm_wdtDefaults;        // (Mac CXWnd::sm_wdtDefaults; address not read yet)
    static unsigned char sm_byCurrentAlpha;         // (Mac CXWnd::sm_byCurrentAlpha, MMOBUGS EQClasses.h:564): 0x0062a864, our g_0x0062a864, the current
                                                    //   drawing alpha: the unsigned char DoAllDrawing 0x00573fb0 saves, sets for the window and restores

    // member data (vfptr at +0x00 is the compiler's)
    unsigned long             MouseHoverTimer;      // +0x004  Zeal; OnProcessFrame; ctor
    unsigned long             FadeDelay;            // +0x008  ini key "Delay"
    unsigned long             FadeDuration;         // +0x00C  ini key "Duration"
    unsigned char             FadedAlpha;           // +0x010  ini key "FadeToAlpha"
    unsigned char             IsNotFaded;           // +0x011  Zeal; OnProcessFrame, Show
    unsigned char             IsLocked;             // +0x012  ini key "Locked"; GetCursorToDisplay tests it
    unsigned char             LockEnable;           // +0x013  Zeal; LoadIniInfo tests it before reading Locked
    unsigned char             DisableRightClick;    // +0x014  Zeal; CChatWindow sets it
    unsigned char             Unknown015[3];        // +0x015  no access
    CXWnd*                    ParentLink;           // +0x018  ctor 0; CXWndManager::SetFocusWnd walks it up as a window chain; CSocialEditWnd links its colour buttons to itself; behaviour name
    CXWnd*                    ParentWnd;            // +0x01C  GetScreenRect and 90 others
    CXWnd*                    FirstChildWnd;        // +0x020  GetFirstChildWnd
    CXWnd*                    NextSiblingWnd;       // +0x024  GetNextSib
    unsigned char             HasChildren;          // +0x028  SetFirstChildPointer, GetFirstChildWnd
    unsigned char             HasSiblings;          // +0x029  SetNextSibPointer, GetNextSib
    unsigned char             Unknown02A[2];        // +0x02A  no access
    unsigned long             XMLIndex;             // +0x02C  the SidlPiece +0x24 value: class index in the high half, item index in the low half, as FindObject splits it; ctor parameter; LoadSidlScreen stores it; no reader. Zeal says Flags, MMOBUGS says XMLIndex
    CXRect                    Location;             // +0x030  Move, GetRelativeRect, ini XPos and YPos
    CXRect                    LocationPlaceholder;  // +0x040  Zeal: used when minimizing; ProcessTransition, StoreIniInfo
    unsigned char             IsVisible;            // +0x050  Show, StoreIniVis
    unsigned char             IsEnabled;            // +0x051  158 uses, mostly screens enabling their buttons
    unsigned char             IsMinimized;          // +0x052  Minimize, ProcessTransition
    unsigned char             IsTiled;              // +0x053  ctor; read 13 times by drawing code; OnTileBox reads it. MMOBUGS notes "ontilebox"
    unsigned char             IsOpen;               // +0x054  Zeal; only the ctor stores it. CXWndManager::BringWndToTop reads it: climbing the parents, it stops at one where this is 0
    unsigned char             ClipToParent;         // +0x055  GetClientClipRect and GetScreenClipRect use the parent while set; CGemsGameWnd sets 1
    unsigned char             IsMouseOver;          // +0x056  SetMouseOver; PostDraw code
    unsigned char             Unknown057;           // +0x057  no access
    unsigned long             WindowStyleFlags;     // +0x058  SidlPiece +0x60 ORed in; GetCursorToDisplay tests 0x200
    CTextureFont*                     FontPointer;          // +0x05C  Draw, ParseSTML
    CXStr                     Text;                 // +0x060  GetWindowTextA
    CXStr                     ToolTipText;          // +0x064  GetTooltip
    unsigned long             TextColor;            // +0x068  CLabel::Draw
    unsigned long             BGTint;               // +0x06C  LoadIniInfo fills it from ini keys "BGTint.red", "BGTint.green", "BGTint.blue". Zeal is wrong here; MMOBUGS has BGColor
    unsigned char             Unknown070;           // +0x070  CXWndManager::CleanupWindows 0x005a0c70 counts Unknown074 up while it is set; still unknown because nothing in our code sets it (the ctor 0x00570e20 stores 0)
    unsigned char             Unknown071[3];        // +0x071  no access
    int                       Unknown074;           // +0x074  CleanupWindows 0x005a0c70's frame count: raised each pass while Unknown070 is set, the window deleted once it passes 5; the ctor 0x00570e20 sets 0; still unknown by name with Unknown070 (was unsigned long: every use is signed)
    unsigned char             ResizeEdgeFlags;      // +0x078  GetCursorToDisplay tests one bit per edge and corner; screens set 0x11, 0x44, 0xFF
    unsigned char             Unknown079[7];        // +0x079  no access
    unsigned long             BGType;               // +0x080  MMOBUGS; ctor, DoAllDrawing reads it
    CXStr                     XmlToolTipText;       // +0x084  GetXMLTooltip
    int                       TopAnchorOffset;      // +0x088  GetRelativeRect; SIDL.xml TopAnchorOffset
    int                       BottomAnchorOffset;   // +0x08C  GetRelativeRect; SIDL.xml BottomAnchorOffset
    int                       LeftAnchorOffset;     // +0x090  GetRelativeRect; SIDL.xml LeftAnchorOffset
    int                       RightAnchorOffset;    // +0x094  GetRelativeRect; SIDL.xml RightAnchorOffset
    unsigned char             TopAnchorToTop;       // +0x098  GetRelativeRect picks the top rule; SIDL.xml TopAnchorToTop
    unsigned char             BottomAnchorToTop;    // +0x099  GetRelativeRect; SIDL.xml BottomAnchorToTop
    unsigned char             LeftAnchorToLeft;     // +0x09A  GetRelativeRect; SIDL.xml LeftAnchorToLeft
    unsigned char             RightAnchorToLeft;    // +0x09B  GetRelativeRect; SIDL.xml RightAnchorToLeft
    unsigned char             UnfadedAlpha;         // +0x09C  ini key "Alpha"
    unsigned char             Fades;                // +0x09D  ini key "Fades"; screens clear it on child windows
    unsigned char             AlphaTransparency;    // +0x09E  StartFade copies it to FadeStartAlpha; DoAllDrawing
    unsigned char             Unknown09F;           // +0x09F  no access
    int                       ZLayer;               // +0x0A0  SetZLayer
    CTextureAnimation*        TitlebarIcon;         // +0x0A4  ctor; the title bar draw uses it as a CTextureAnimation
    CXWndDrawTemplate*             DrawTemplate;         // +0x0A8  DrawTitleBar 0x005729b0, the scrollbar drawers 0x00572c30 / 0x00573060 and box drawers 0x005726b0 / 0x005727b0 / 0x005728b0; ctor default 0x809990
    ArrayClass2_int RuntimeTypes;         // +0x0AC  IsType walks it; Mac IsType(EWndRuntimeType)
    unsigned long             TransitionType;       // +0x0C8  StartFade stores 4; ProcessTransition switches on 1, 2, 4
    CXRect                    TransitionRect;       // +0x0CC  transition code stores a rect here; no reader found
    unsigned long             FadeTickCount;        // +0x0DC  StartFade stores GetTickCount()
    unsigned char             FadeStartAlpha;       // +0x0E0  StartFade copies AlphaTransparency
    unsigned char             FadeEndAlpha;         // +0x0E1  StartFade parameter endAlpha
    unsigned char             Unknown0E2;           // +0x0E2  no access
    unsigned char             Unknown0E3;           // +0x0E3  no access
    int                       TransitionDuration;   // +0x0E4  StartFade parameter duration
    int                       VScrollMax;           // +0x0E8  CalculateVSBRange
    int                       VScrollPos;           // +0x0EC  SetVScrollPos, EnsureVisible
    int                       HScrollMax;           // +0x0F0  CalculateHSBRange
    int                       HScrollPos;           // +0x0F4  scroll code
    unsigned char             ValidCXWnd;           // +0x0F8  IsValid() returns it
    unsigned char             Unknown0F9[3];        // +0x0F9  no access
    // CXWnd is 0xFC bytes: +0xFC is the derived class's (X3)
};

inline int CXWnd::OnResize(int w, int h) { return 0; }   // inline (pick any) again, as in the original; defined after the class, not in it: an in-class body changes LoadIniInfo 0x0056f5a0 at +0x333
inline int CXWnd::DrawChildItem(const CXWnd*, void*) const { return 0; }   // the same code as OnResize (xor eax,eax; ret 8); inline (pick any), after the class for the same reason

#endif // CXWND_H
