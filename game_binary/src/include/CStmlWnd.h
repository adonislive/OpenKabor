// CStmlWnd.h -- shared class header.
// Base CXWnd (the ctor 0x00580dd0 calls the CXWnd ctor 0x00570e20 first); `new 0x1a4`; vtable 0x005ead00 � its CXWnd overrides
// are declared in the class (each with its definer and vtable slot).
// Members: the folder's member-form definers (and stdcall / no-argument cdecl ones), Mac / PPC names; types from
// the definers with local string / rect / point stand-ins as CXStr / CXRect / CXPoint and other local pointers as
// void*. Left out: element functions that are not CStmlWnd's. A member that takes another local struct by value
// carries it as "the definer's own type" (forward-declared above the class).: ParseSTML, ParseSTMLTable and the
// 8 definers once listed here as not byte-identical on these types are members now; 5 of their files keep their own
// ArrayClass2 / CXStr / CXRect declaration under that header's include guard, and each says why.
#ifndef CSTMLWND_H
#define CSTMLWND_H

#include "CXWnd.h"
#include "CXStr.h"
#include "ArrayClass2.h"   // the members' paged arrays (masked-bytes work)

// the element types of the three paged arrays: forward declarations (the files that destroy them define them); masked-bytes
// work
struct stub_destroyStyledTextElementsArray;   // 0x1C B, dtor 0x00589460 (ArrayClass2<STextLine>, callgraph 0x005898e0)
struct stub_0x0058a1c0;                       // 0x14 B, dtor 0x0058a1c0 (ArrayClass2<SHistoryElement>, callgraph 0x00589c30)
struct STextLine;                             // a text line (0x1C B), DrawInRect's element type (its file defines it)
// Left on purpose: SmallList_st is ArrayClass<STable> (ArrayClass's layout; its Assure / SetElementIdx / Add are ArrayClass's)
// under the name its dtor's link name carries: ??1SmallList_st@@QAE@XZ (0x00589bf0; name_va.txt, compiler_generated.txt, dedefine.txt). Its
// ctor / dtor are written inline in the files that make them, after this header (the ctor 0x00580dd0; the dtor 0x00580f90, 0x00582450,
// 0x00586c00), as 0x005a9630 does
struct STable;   // the 0x3C-byte table element: ParseSTMLTable.cpp defines its members (rows, two strings); the files that free the tables
                 // define it as 0x3C bytes, and DrawInRect and the three mouse handlers as its rows array (+0x00) and the rest
struct SmallList_st {
    STable* data;    // +0x0  the tables (ParseSTMLTable adds them; DrawInRect and the mouse handlers read table i's rows as data[i].cont)
    int count;       // +0x4  the number of tables (DrawInRect and the mouse handlers bound a table index by it)
    int alloc;       // +0x8  the allocated count (ParseSTMLTable's Assure grows it)
    char flag;       // +0xC  valid (ArrayClass.h's names; 0x10 bytes)
    SmallList_st();
    ~SmallList_st();
    void Assure(int need);                   // ParseSTMLTable's grow, inline there (ParseSTMLTable.cpp, where STable is complete)
    void SetElementIdx(int index, void* value);
    void Add(void* value);
};

struct StyledHashTable;
struct ClickRect;
struct PagedContainer;
struct LoadPageArgs_5885b0;   // the definer's own type
struct CXStr_rel;   // the definer's own type
struct PageReqArgs_pr;   // the definer's own type
struct StmlCommand_5887f0;   // the definer's own type
struct RetStr;   // the definer's own type (8 B: the parsed text's extent)
class SParseVariables;   // the parse state (Mac / MMOBUGS's type): ParseSTML 0x005826a0's local layout, passed to the text-line helpers
template <class T> class StackClass;   // Mac's stack (InitializeTextPiece 0x00581160's font and link stacks; its dtor 0x00589370, freeLinkedList below)
class SFontTag;   // Mac's font-stack element
class CTextureFont;   // ParseTagFace 0x005819e0's result (CTextureFont.h)
enum ESTMLAlign;         // Mac's alignment value (ParseTagAlign 0x00581a70 stores 1, 2, 3; no source names the values)
enum ESTMLTargetValue;   // Mac's link target value (ParseLinkTarget 0x00581ea0 stores 0, 1; no source names the values)
struct CXSize;   // AppendSTML 0x00587090's result (CXSize.h)
struct ActionArgs_588410;   // the definer's own type (0x10 B: type, param, str, userData)
struct StyleRect_587f90;   // the definer's own type (16 B by-value rect: offsetX, offsetY, m2, m3)
struct StmlCmd_589130;   // the definer's own type (0x10 B: f0, f4, text, fC)
struct SLinkInfo;   // the link record (Mac / MMOBUGS SLinkInfo; SLinkInfo/0x00588570 defines it; 0x10 bytes, its destructor 0x005841e0): SetSTMLText 0x00588e50's source record, LinkElements' element (ArrayClass2<SLinkInfo>, its destructor 0x00589b50; was StmlElement_t)
struct HistLink_8be0;   // the definer's own type (0x10 B: type, flags, text, state; its unwind destroys the CXStr at +8)
class CStmlWnd : public CXWnd {   // vtable 0x005ead00 (the ctor 0x00580dd0 / dtor 0x00580f90 store it; masked-bytes work)
public:
    // Left on purpose (measured): the CXStr parameters below stay by value (Mac's form where Mac has the function);
    // MMOBUGS's CXStr& changes each one's code (section bytes ours -> with CXStr&):
    //   ParseSTMLTable 0x00584540 (and its caller ParseSTML 0x005826a0), ParseSTMLHead 0x00584220 0x320 -> 0x220,
    //   ParseTagColor 0x00581650 0x390 -> 0x430, ParseTagFace 0x005819e0 0x90 -> 0x50, FastForwardPastSpaces 0x00581f30 0xA0 -> 0x60,
    //   FastForwardPastSpacesAndQuotes 0x00581fd0 0xC0 -> 0x70, FastForwardPastQuotesAndGetNextTagPiece 0x005821b0 0xA0 -> 0x40,
    //   GetNextTagPiece 0x00582090 0x110 -> 0x90, FastForwardToEndOfTag 0x00582250 0x110 -> 0xC0, MakeWndNotificationTag 0x00581520 0x130 -> 0x110,
    //   GetNextChar 0x005825b0 0x90 -> 0x20, GetThisChar 0x00582640 0x60 -> 0x20.
    //   Pass 84's probes: UpdateHistoryString 0x00588d10 0xC0 -> 0x70, GetVisiableText 0x00586090 0x240 -> 0x220,
    //   ParseSTMLTableAttributes 0x00585cf0 0x3A0 -> 0x390.
    void ActivateLinkWndNotify(StmlCommand_5887f0 cmd);   // 0x005887f0
    void ActivateLinkReport(PageReqArgs_pr args, bool noHistory);   // 0x00588640 (Mac, MMOBUGS ActivateLinkReport(SLinkInfo, bool))
    void ActivateLinkMessageId(int a, int b, CXStr_rel str, int d);   // 0x00588620
    void ActivateLinkFile(LoadPageArgs_5885b0 args);   // 0x005885b0
    char IsLinkActive(StmlCmd_589130 cmd) const;   // 0x00589130 (sends the parent message 0x12, WndNotification, slot 33, CXWnd's 0x00575470; returns the reply's flag, 1 by default; Mac / MMOBUGS bool: as bool its code changes, measured)
    int HandleLButtonUpLinesInRect(CXPoint pt, unsigned int flags, PagedContainer* container, CXRect rect);   // 0x00587a80; PagedContainer: this file's own type
    int HandleLButtonDownLinesInRect(CXPoint pt, unsigned int flags, StyledHashTable* container, ClickRect rect);   // 0x00587540; StyledHashTable, ClickRect: this file's own types
    int HandleMouseMoveLinesInRect(CXPoint pt, unsigned int flags, ArrayClass2<stub_destroyStyledTextElementsArray>* lines, StyleRect_587f90 rect);   // 0x00587f90 (file name HandleMouseMoveLinesInRect; HandleMouseMove 0x00587f20 calls it with StyledElements; sets HoverElementId)
    void LoadPage(CXStr text, ESTMLTargetValue target, bool noHistory);   // 0x005889b0 (Mac LoadPage(CXStr, ESTMLTargetValue, bool))
    RetStr ParseSTML(CXStr text, ArrayClass2<STextLine>* lines, CXRect rect, unsigned int flags);   // 0x005826a0
    CXSize AppendSTML(CXStr s);   // 0x00587090 (returns TotalWidth / TotalHeight; MMOBUGS's CXSize)
    CXStr GetVisiableText(CXStr textBuffer, CXRect rect) const;   // 0x00586090 (Mac GetVisiableText(CXStr, CXRect) const)
    void ParseSTMLTable(CXStr sourceText, int* position, CXStr attributes, SParseVariables* parseVariables);   // 0x00584540
    void ParseSTMLHead(CXStr text);   // 0x00584220 (the TITLE tag: SetWindowTextA)
    CStmlWnd(CXWnd* parent, unsigned int u, CXRect rect);              // 0x00580dd0
    virtual ~CStmlWnd();                                               // 0x00580f90
    int DrawInRect(ArrayClass2<STextLine>* lines, CXRect r) const;    // 0x005862d0 (the signature its file names: CStmlWnd::DrawInRect(ArrayClass2<STextLine>*, CXRect) const)
    void InitializeTextPiece(SParseVariables*, StackClass<SFontTag>*, unsigned int, StackClass<int>*);                 // 0x00581160
    void InitializeTextLine(SParseVariables*, int);                            // 0x005811f0
    void AddTextPieceToLine(SParseVariables*);                                  // 0x00581250
    void AddNewTextLine(SParseVariables* textLayout, ArrayClass2<STextLine>* container);                    // 0x005812d0 (this unused)
    void ParseTagColor(CXStr, unsigned long*) const;                               // 0x00581650 (Mac (CXStr, unsigned long*) const; MMOBUGS's CXStr& measured, M1 above)
    void ParseTagFace(CXStr, const CTextureFont**) const;                             // 0x005819e0 (MMOBUGS const)
    void ParseTagAlign(CXStr, ESTMLAlign*) const;                                    // 0x00581a70 (Mac / MMOBUGS const)
    bool ParseAmpersand(CXStr, char*) const;                                       // 0x00581de0 (MMOBUGS const)
    void ParseLinkTarget(CXStr, ESTMLTargetValue*) const;                                   // 0x00581ea0 (Mac / MMOBUGS const)
    unsigned short FastForwardPastSpaces(CXStr, int*);                        // 0x00581f30
    unsigned short FastForwardPastSpacesAndQuotes(CXStr, int*);                               // 0x00581fd0
    unsigned short FastForwardPastQuotesAndGetNextTagPiece(CXStr, CXStr*, int*, bool);               // 0x005821b0
    unsigned short GetNextTagPiece(CXStr sourceText, CXStr* outputBuffer, int* currentPosition, bool (__cdecl* terminationCheckFunc)(unsigned short), bool skipWhitespace);   // 0x00582090
    unsigned short FastForwardToEndOfTag(CXStr, CXStr*, int*, char);        // 0x00582250
    static bool IsCharacterNotEquals(unsigned short);   // 0x00584120 (MMOBUGS static bool (unsigned short); Mac's parameter wchar_t, VC6's unsigned short)
    static int IsCharacterNotASpaceAndNotNULL(unsigned short);   // 0x00584130 (MMOBUGS static bool (unsigned short), Mac's parameter wchar_t; the int return kept: as bool its code changes, see its file)
    static bool IsCharacterNotQuotes(unsigned short);   // 0x005821a0 (MMOBUGS static bool (unsigned short); Mac's parameter wchar_t, VC6's unsigned short)
    static CXStr MakeStmlColorTag(unsigned long);   // 0x00581440 (MMOBUGS static; Mac the same parameter)
    static CXStr MakeWndNotificationTag(unsigned int, CXStr, CXStr);   // 0x00581520 (MMOBUGS static; Mac the same parameters)
    void ResetLinesStructure(void*);                                      // 0x00582360
    void InitializeTempVariables(SParseVariables*, int, int, int, int);                      // 0x00582420
    __declspec(nothrow) void InitializeTempVariables(SParseVariables*, CXRect);           // 0x00582420 the same code: the rect by value and nothrow, as ParseSTML 0x005826a0's calls show -- fold line
    void InitializeWindowVariables();                                              // 0x00582450
    void ResetTempVariablesForNewLine(SParseVariables*);                                        // 0x00582580
    unsigned short GetNextChar(int*, CXStr);                        // 0x005825b0
    unsigned short GetThisChar(int, CXStr);                      // 0x00582640
    void ParseSTMLTableAttributes(CXStr, STable*);                            // 0x00585cf0 (Mac ParseSTMLTableAttributes(CXStr, STable*))
    void CalculateVSBRange(int);                                              // 0x005869c0 (MMOBUGS CalculateVSBRange(int); was ours, UpdateVerticalScrollPosition)
    void CalculateHSBRange(int);                                              // 0x00586a20 (MMOBUGS CalculateHSBRange(int); was ours, UpdateHorizontalScrollPosition)
    CXStr GetSTMLText() const;                                                // 0x00414cad (MMOBUGS GetSTMLText() const: Text, +0x0FC, by value)
    int* GetSTMLText(int**);                                                  // 0x00586bc0 (MMOBUGS CStmlReport::GetReport() const) -- left on purpose here: the pending report object's method, not a window's (its only caller, OnProcessFrame 0x00586a80, calls it on PendingPage; it hands out the report's text, the CXStr at +0x8); no header declares the report class, so it keeps the link name it has (?GetSTMLText@CStmlWnd@@QAEPAHPAPAH@Z)
    void CompleteParse();                                                     // 0x00586c00
    void ForceParseNow();                                                     // 0x005869b0 (Mac, MMOBUGS ForceParseNow(); was the free function CStmlWnd_ForceParseNow)
    void StripFirstSTMLLines(int);                                            // 0x00586d70 (Mac CStmlWnd::StripFirstSTMLLines(int); its definer keeps its local class, line 8)
    void ActivateLink(ActionArgs_588410 args);                              // 0x00588410 (by type: 0 ActivateLinkFile, 3 ActivateLinkMessageId, 5 ActivateLinkReport, 6 ActivateLinkWndNotify)
    void AddLinkToHistory(HistLink_8be0 entry, CXStr link);                // 0x00588be0 (the 4 leading values are one by-value struct)
    void UpdateHistoryString(int, CXStr);                                     // 0x00588d10
    void SetSTMLText(CXStr, bool, SLinkInfo*);                                // 0x00588e50 (Mac, MMOBUGS SetSTMLText(CXStr, bool, SLinkInfo*))
    void SetSTMLTextWithoutHistory(CXStr);                                    // 0x00589010
    void GoToBackHistoryLink();                                      // 0x00589080
    bool CanGoBackward();                                          // 0x00589100
    void freeLinkedList();                                                    // 0x00589370 (really StackClass<SFontTag>::~StackClass)
    virtual int Draw();                                                       // 0x00586950 (override of CXWnd::Draw)
    virtual int OnProcessFrame();                                             // 0x00586a80 (override of CXWnd::OnProcessFrame)
    virtual int OnMove(CXRect);                                               // 0x005873c0 (override of CXWnd::OnMove)
    virtual void SetWindowTextA(CXStr);                                       // 0x00588dd0 (override of CXWnd::SetWindowTextA)
    virtual CTextureAnimation* GetCursorToDisplay() const;                    // 0x00588390 (override of CXWnd::GetCursorToDisplay 0x00573e80; vtable +0x30)
    virtual int HandleLButtonDown(int, int, unsigned int);                    // 0x005874b0 (vtable +0x34)
    virtual int HandleLButtonUp(int, int, unsigned int);                      // 0x005879d0 (vtable +0x38)
    virtual int HandleMouseMove(int, int, unsigned int);                      // 0x00587f20 (vtable +0x5c)
    virtual int HandleKeyboardMsg(unsigned int, unsigned int, bool);          // 0x00588370 (vtable +0x68)
    virtual int OnResize(int, int);                                           // 0x00589110 (vtable +0x94)
    virtual int OnVScroll(unsigned long, int);                                // 0x00587470 (vtable +0xb0)
    virtual int OnHScroll(unsigned long, int);                                // 0x00587490 (vtable +0xb4)
    virtual bool IsPointTransparent(int, int);                                // 0x00589120 (vtable +0xe4)

    // the members the ctor 0x00580dd0 / dtor 0x00580f90 use, names from their former stand-in CStmlWnd_st

    CXStr                                            Text;              // +0x0FC  AppendSTML adds to it
    ArrayClass2<stub_destroyStyledTextElementsArray> StyledElements;    // +0x100  a paged array like CXWnd::RuntimeTypes; AppendSTML, StripFirstSTMLLines
    int                                              TotalHeight;       // +0x11C  CompleteParse 0x00586c00 from the text extent, then CalculateVSBRange 0x005869c0; StripFirstSTMLLines 0x00586d70 takes off the lines it removes
    int                                              TotalWidth;        // +0x120  CompleteParse 0x00586c00 from the text extent, then CalculateHSBRange 0x00586a20
    ArrayClass2<SLinkInfo>                           LinkElements;      // +0x124  a paged array; ParseSTML 0x005826a0, DrawInRect 0x005862d0
    SmallList_st                                     Tables;            // +0x140  ParseSTMLTable
    unsigned char                                    NeedsParse;        // +0x150  InitializeWindowVariables 1; CompleteParse clears it; OnProcessFrame sets it; Draw tests it
    unsigned char                                    ParseWhenIdle;     // +0x151  OnMove 0x005873c0 sets it; OnProcessFrame 0x00586a80 turns it into NeedsParse once the window is not moving or sizing (IsWindowMovingOrSizing 0x005a0dc0)
    char                                             Unknown152[0x2];   // +0x152  no access found
    int                                              BaseOffset;        // +0x154  our local baseOffset; ctor 2; ResetTempVariablesForNewLine reads it
    int                                              PressedElementId;  // +0x158  -1 none; HandleLButtonUpLinesInRect compares elementId with it
    int                                              HoverElementId;    // +0x15C  -1 none; HandleMouseMoveLinesInRect
    unsigned long                                    BGColor;           // +0x160  ParseSTML attribute "BGCOLOR"
    unsigned long                                    TextColor;         // +0x164  ParseSTML BODY attribute "TEXT"
    unsigned long                                    LinkColor;         // +0x168  BODY attribute "LINK"
    unsigned long                                    VLinkColor;        // +0x16C  BODY attribute "VLINK"
    unsigned long                                    ALinkColor;        // +0x170  BODY attribute "ALINK"
    unsigned long                                    MLinkColor;        // +0x174  BODY attribute "MLINK"
    int                                              Unknown178;        // +0x178  0 reads, 1 writes: CStmlWnd
    ArrayClass2<stub_0x0058a1c0>                     History;           // +0x17C  a paged array; AddLinkToHistory 0x00588be0, UpdateHistoryString 0x00588d10
    int                                              HistoryIndex;      // +0x198  -1 none; SetSTMLText 0x00588e50 advances it, AddLinkToHistory 0x00588be0 writes there, GoToBackHistoryLink 0x00589080 steps back
    void*                                            PendingPage;       // +0x19C  the pending report: ActivateLinkReport 0x00588640 stores it; OnProcessFrame 0x00586a80 waits for it, then UpdateHistoryString 0x00588d10
    int                                              MaxLines;          // +0x1A0  ctor 0; CBazaarWnd::Init stores 0x64 on its text; AppendSTML trims above this many line heights while > 0
};                                                                  // 0x1A4 bytes
typedef char CStmlWnd_size_check[sizeof(CStmlWnd) == 0x1A4 ? 1 : -1];   // the layout above ends at +0x1A4

#endif // CSTMLWND_H
