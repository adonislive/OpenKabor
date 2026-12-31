#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <ctype.h>  // isspace (the real C runtime header)
// Left on purpose (measured): a local declaration of ArrayClass2.h's template, with the header's fields; on ArrayClass2.h
// itself IsLinkActive compiles to 640 bytes instead of 560 (the header's inline dtor / Reset, not 0x0058a260).
#define ARRAYCLASS2_H   // this file's own declaration of ArrayClass2 stands in for ArrayClass2.h (CStmlWnd.h includes it): the out-of-line ctor init 0x00592840 / dtor 0x0058a260 calls are this function's bytes (as 0x00578a60 does for CUITextureInfo.h)
template <class T> class ArrayClass2 {   // definer's declaration (ArrayClass2.h; ?GetElementRefIdx@?$ArrayClass2@VCXStr@@@@QBEAAVCXStr@@H@Z, defined in the 0x00591cd0 file for CXStr elements)
public:
    T& GetElementRefIdx(int index) const;   // <CXStr>: 0x00591cd0
    void Assure(int count);   // <CXStr>: 0x00578880 (ArrayClass2.h's member)
    void Init(int pageSize);   // <CXStr>: the compiler-generated copy 0x00592840 (compiler_generated.txt; defined by 0x005ad890's object)
    ArrayClass2(int pageSize) { Init(pageSize); }   // 0x00592840: ArrayClass2.h's inline (int) ctor
    ~ArrayClass2();   // <CXStr>: 0x0058a260 (compiler_generated.txt; the Reset fold) -- declared only
    int PageSize; int PageMask; int PageShift; T** Pages; int Count; int PageCount; bool Valid;   // ArrayClass2.h's fields (0x1c bytes), so a local of this type is the real object
};
// 0x00589130 CStmlWnd::IsLinkActive (Mac, MMOBUGS IsLinkActive(SLinkInfo) const; was ours, parseStmlCommand): splits the link's text at
// commas into parameters (spaces skipped); with exactly two, sends the parent their numbers (WndNotification, slot 33, CXWnd's 0x00575470:
// message 0x12); returns the reply's flag, 1 by default
// Left on purpose (measured): Mac / MMOBUGS return bool; so declared, this function's code changes at the same size (0x230),
// so it returns the char.
#pragma optimize("t", on)
#include "Interlocked.h"
#include "CStmlWnd.h"


struct StrRep_589130 {
    int  refcount;   // +0
    int  f4;         // +4
    int  length;     // +8
    int  encoding;   // +0xC
    int  f10;        // +0x10
    char data[1];    // +0x14
};

struct StmlCmd_589130 {
    int f0;
    int f4;
    CXStr text;
    int fC;
};



struct Msg_589130 {
    int  param1;
    int  param2;
    char result;
};

char CStmlWnd::IsLinkActive(StmlCmd_589130 cmd) const {   // 0x00589130
    Msg_589130 msg;
    msg.param1 = 0;
    msg.param2 = 0;
    msg.result = 1;
    CXStr workingString = cmd.text;
    ArrayClass2<CXStr> parameterTable(0x20);   // the real class, so the unwind calls ~ArrayClass2<CXStr> 0x0058a260 as the original's does
    int parameterIndex = 0;
    parameterTable.Assure(1); // 0x00578880
    if (parameterTable.Pages != 0) parameterTable.Count = 1;

    int charIndex = 0;
    for (;;) {
        StrRep_589130* r = (StrRep_589130*)workingString.rep;
        int len = r ? r->length : 0;
        if (charIndex >= len) break;
        char currentChar;
        char c;
        StrRep_589130* r2;
        if (r == 0) goto null_zero;
        if (charIndex >= r->length) goto recheck;
        if (r->encoding == 0) c = r->data[charIndex];
        else c = ((CXStr*)(&workingString))->GetChar(charIndex); // 0x00576210
        if (c == ',') {
            parameterIndex++;
            int newCount = parameterTable.Count + 1;
            parameterTable.Assure(newCount); // 0x00578880
            if (parameterTable.Pages != 0) {
                parameterTable.Count = newCount;
                charIndex++;
                continue;
            }
            goto next;
        }
    recheck:
        r2 = (StrRep_589130*)workingString.rep;
        if (r2 == 0) { null_zero: currentChar = 0; goto ws_check; }
        if (charIndex >= r2->length) { currentChar = 0; goto ws_check; }
        if (r2->encoding == 0) currentChar = r2->data[charIndex];
        else currentChar = ((CXStr*)(&workingString))->GetChar(charIndex); // 0x00576210
    ws_check:
        if (isspace((signed char)currentChar) != 0) goto next;  // 0x005c85cc
        {
            char theChar;
            StrRep_589130* r3 = (StrRep_589130*)workingString.rep;
            if (r3 == 0) theChar = 0;
            else if (charIndex >= ((CXStr*)(&workingString))->GetLength()) theChar = 0;
            else {
                StrRep_589130* r4 = (StrRep_589130*)workingString.rep;
                if (r4->encoding == 0) theChar = r4->data[charIndex];
                else theChar = ((CXStr*)(&workingString))->GetChar(charIndex); // 0x00576210
            }
            parameterTable.GetElementRefIdx(parameterIndex).operator+=(theChar); // 0x00591cd0, 0x00577430
        }
    next:
        charIndex++;
    }

    if (parameterTable.Count == 2) {
        msg.param1 = atoi(  // 0x005c67f6
            parameterTable.Pages[0 >> parameterTable.PageShift][0 & parameterTable.PageMask].operator char*()); // 0x00577e80
        msg.param2 = atoi(  // 0x005c67f6
            parameterTable.Pages[1 >> parameterTable.PageShift][1 & parameterTable.PageMask].operator char*()); // 0x00577e80
    }

    CXWnd* owner = ParentWnd;
    if (owner) {
        owner->WndNotification(0, 0x12, &msg.param1);   // slot 33 (CXWnd's 0x00575470)
    }

    return msg.result;
}
#pragma optimize("", on)
