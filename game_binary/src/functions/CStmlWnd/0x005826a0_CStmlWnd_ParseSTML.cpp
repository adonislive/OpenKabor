#include <string.h>  // _strnicmp (the real C runtime header)
#include "CStmlWnd.h"
// 0x005826a0 CStmlWnd::ParseSTML (Mac ParseSTML(CXStr, ArrayClass2<STextLine>*, CXRect, unsigned int)), 6796 bytes
// member function, with an SEH frame
// returns the 8-byte RetStr {layout.f58, layout.f4c} through the hidden result pointer
// KEY: callees MUST be C++ member fns (throwable under /GX synchronous EH) to emit the SEH frame.
// every Parse* callee takes its by-value CXStr first.
#include "Interlocked.h"
#pragma optimize("t", on)
#pragma optimize("y", off)

struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ), constructor 0x0058a450
extern "C" int __cdecl iswspace(unsigned short);   // 0x005ca2d1 _iswspace (the library_names.h prototype, wint_t = unsigned short)
typedef int (__cdecl* iswspace_char_t)(char);   // the stand-in's char parameter, for the real iswspace
int __cdecl GetLocaleIndex(void);   // definer's C++ declaration; 0x00435f22

#include "CXStr.h"

#include "CSidlManager.h"
#include "CXWndDrawTemplate.h"

// (local struct CXRect: now CXRect.h)
struct RetStr {
    int field0; int field4;
    RetStr() {}
    RetStr(int a, int b) : field0(a), field4(b) {}   // the two members set in one initializer list
};

struct StmlEl_v1 {   // definer's declaration (SLinkInfo/0x00588ce0_SLinkInfo_operator=.cpp)
    void* CopyStyledTextElement(StmlEl_v1* s);   // 0x00588ce0
};
struct AE1_t {   // definer's declaration (0x00589440_STextLine_STextLine.cpp)
    AE1_t* InitTextLine();   // 0x00589440
};
struct StyledElem {                    // 16 bytes: a local here, and the element of the this+0x124 array
    int    type;                       // 0x00
    int    val;                        // 0x04
    CXStr str;                        // 0x08
    int    targ;                       // 0x0c
    static void zeroThrow();           // C++ linkage: /EHsc assumes it MAY throw (extern "C" is nothrow)
    static void zeroCheck(int z) { if (z) zeroThrow(); }   // c1xx: may throw -> str member state 0xb; c2 folds it
    StyledElem() : str() { zeroCheck(0); type = 7; val = -1; str.rep = 0; targ = 0; }
};


#include "CTextureFont.h"
// GetWidth 0x005a4870 is called below through a member pointer typed (char) on purpose: the plain call is longer (measured with an int parameter, 16 bytes; again with GetWidth's unsigned short, everything after ParseSTML moves 0x20)

struct ArrElem {                       // the text line's elements, ArrayClass<StyledTextElement_2d0> (ArrayClass.h's fields), at Layout+0x3c
    StyledTextElement_2d0* data;       // +0x00
    int  count;                        // +0x04
    int  alloc;                        // +0x08
    char flag;                         // +0x0c
    ArrElem() { ((AE1_t*)this)->InitTextLine(); }   // 0x00589440
    ~ArrElem() {
        delete[] data;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
        data = 0; alloc = 0; count = 0;
    }
};

struct STextLine_l {                   // Layout +0x14, 0x28 bytes; its unwind calls 0x00584200, which destroys the CXStr at +0x14
    CTextureFont* font;                // 0x14
    int          pad18[4];             // 0x18..0x24
    CXStr       line;                 // 0x28
    int          pad2c[4];             // 0x2c..0x38
};

#pragma optimize("y", on)              // ~Layout's out-of-line copy (the EH unwind's, binary 0x00584160) is made here: "t" with frame-pointer omission, as 0x00584160
// 0x00584200's body inline here, its out-of-line copy made where written ("t" with
// frame-pointer omission, as the definer); the ordinary definer CStmlWnd/0x00584200 retired
inline StyledTextElement_2d0::~StyledTextElement_2d0()   // 0x00584200
{
    int* rep = (int*)((char*)this + 0x14);   // the CXStr at +0x14
    if (*rep) {
        ((CXStr*)rep)->FreeRep(*rep);   // 0x00575dc0
    }
    *rep = 0;
}
struct Layout {
    ~Layout() {}                       // explicit: made where written (implicit = at first use, under "y" off: an EBP frame, 127 B)
    int          lineHeight;           // 0x00
    unsigned int curWidth;             // 0x04
    int          f08;                  // 0x08
    int          f0c;                  // 0x0c
    unsigned int maxWidth;             // 0x10
    STextLine_l  tl;                   // 0x14..0x3c (font, line)
    ArrElem      arr;                  // 0x3c
    int          f4c;                  // 0x4c -> RetStr.field4
    int          f50;                  // 0x50
    int          f54;                  // 0x54
    int          f58;                  // 0x58 -> RetStr.field0
};
#pragma optimize("y", off)

struct Deep {                          // ONE aggregate, member 0 = deepest slot
    int  textLen;                      // +0x00
    int  underlineDepth;                     // +0x04
    char cc;                           // +0x08 (byte)
    int  boldDepth;                     // +0x0c
};


struct Node { Node* next; int fontValue; int colorValue; };

struct NodeList {                      // RAII: dtor IS the free loop (EH states 3 and 2)
    Node* head;
    NodeList() : head(0) {}
    ~NodeList() { while (head) { Node* p = head; head = p->next; ::operator delete(p); } }  // 0x005c63b3; tests head, no carried local
};

struct BlkF { NodeList fontList; };    // aggregate -> escapes the scalar/temp ranking

struct Blk2 {                          // lastBreak is a standalone scalar local (below)
                                       // (member removed; line kept so labels hold)
    NodeList colorList;
};

#include "CXWndManager.h"


// the pad's counter: a COMDAT (selectany) so /OPT:REF drops it with the pad (eqgame has neither)
__declspec(selectany) int g_ctx_pad_v_005826a0 = 0;
extern "C" void g_ctx_pad_CStmlWnd_ParseSTML(void) { g_ctx_pad_v_005826a0++; }   // 0x005826a0; a non-empty pad (an empty one is dropped under /Gy)

#pragma inline_depth(0)
void tu_context_005826a0(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file: compiles CXStr's copy ctor out of line first (as 0x0058d2b0)
#pragma inline_depth()

RetStr CStmlWnd::ParseSTML(CXStr text, ArrayClass2<STextLine>* lines, CXRect rect, unsigned int flags)   // 0x005826a0
{

    if (rect.right - rect.left < 4 && !(flags & 0x10000)) {
        return RetStr(0, 0);
    }

    Layout layout;                                   // EH state 1
    this->InitializeTempVariables((SParseVariables*)&layout, rect);   // 0x00582420

    Deep dv;
    if (text.rep) { dv.textLen = ((int*)text.rep)[2]; dv.boldDepth = 0; dv.underlineDepth = 0; }
    else          { dv.textLen = 0;           dv.boldDepth = 0; dv.underlineDepth = 0; }

    BlkF bf;
    Blk2 b2;  int lastBreak;                     // lastBreak as a standalone scalar (Blk2 kept)
    Node*& fontStack = bf.fontList.head;
    Node*& colorStack = b2.colorList.head;
    this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
    (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, 0);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)

    lastBreak = -1;
    char pendingBreak = 0;
    char noWrap = (char)((flags >> 16) & 1);
    this->ResetLinesStructure(lines); // 0x00582360

    int curPos = 0;
    int curChar = (this->*(int (CStmlWnd::*)(int, CXStr))&CStmlWnd::GetThisChar)(curPos, text);   // 0x00582640; cast kept on purpose (measured): without it the code differs
    int startPos;                                    // function scope

    if (curPos < dv.textLen) {
        do {
            startPos = curPos;
            if (((iswspace_char_t)iswspace)((char)curChar) != 0) {  // 0x005ca2d1
                if ((lastBreak != curPos - 1 || pendingBreak == 0) &&
                    (layout.arr.count != 0 || (layout.tl.line.rep != 0 && ((int*)layout.tl.line.rep)[2] != 0))) {
                    CTextureFont* pf = layout.tl.font;
                    layout.curWidth += pf->GetWidth(' ');   // 0x005a4870
                    if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                        int h = pf->GetHeight();   // 0x005a4930
                        if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();   // 0x005a4930
                        ((CXStr*)&layout.tl.line)->operator+=(" ");   // 0x00577310; 0x005fbefc
                    } else {
                        layout.curWidth -= pf->GetWidth(' ');   // 0x005a4870
                        this->AddTextPieceToLine((SParseVariables*)&layout); // 0x00581250
                        AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                        this->ResetTempVariablesForNewLine((SParseVariables*)(&layout)); // 0x00582580
                        this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
                        (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    }
                }
                lastBreak = curPos;                      // the guard-false fall-through
LAB_00583fd4:
                pendingBreak = 1;
            } else {
                short sc = (short)curChar;
                if (sc == 0x3c) {
                    if (layout.tl.line.rep != 0 && ((int*)layout.tl.line.rep)[2] != 0) (this)->AddTextPieceToLine((SParseVariables*)&layout); // 0x00581250
                    CXStr tagBody;                          // EH state 5
                    this->GetNextChar(&curPos, text);   // 0x005825b0
                    this->FastForwardToEndOfTag(text, (CXStr*)(&tagBody), &curPos, '>'); // 0x00582250
                    CXStr token;                            // EH state 6
                    int tagPos = 0;
                    (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, void*, int))&CStmlWnd::GetNextTagPiece)(tagBody, &token, &tagPos, (void*)CStmlWnd::IsCharacterNotASpaceAndNotNULL, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584130
                    char c0 = (char)curChar;
                    if (token.rep != 0 && 0 < ((int*)token.rep)[2]) {
                        if (((int*)token.rep)[3] == 0) c0 = *(char*)((int*)token.rep + 5);
                        else c0 = (char)((CXStr*)&token)->GetChar(0);   // 0x00576210
                    }
                    if (c0 == '/') {
                        Node* p;
                        if (((CXStr*)(&token))->operator==((unsigned char*)("/C")) != 0) {   // 0x0062abc8
                            if (fontStack != 0) {
                                p = fontStack; fontStack = p->next;
                                ::operator delete(p);  // 0x005c63b3
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("/FONT")) != 0 && fontStack != 0) {   // 0x0062abc0
                            p = fontStack; fontStack = p->next;
                            ::operator delete(p);  // 0x005c63b3
                        }
                        if (((CXStr*)(&token))->operator==((unsigned char*)("/F")) != 0) {   // 0x0062abbc
                            if (fontStack != 0) {
                                p = fontStack; fontStack = p->next;
                                ::operator delete(p);  // 0x005c63b3
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("/B")) != 0) {   // 0x0062abb8
                            dv.boldDepth = dv.boldDepth - 1;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("/U")) != 0) {   // 0x0062abb4
                            dv.underlineDepth = dv.underlineDepth - 1;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("/A")) != 0) {   // 0x0062abb0
                            if (colorStack != 0) {
                                p = colorStack; colorStack = p->next;
                                ::operator delete(p);  // 0x005c63b3
                            }
                        } else {
                            ((CXStr*)(&token))->operator==((unsigned char*)("/BODY"));   // 0x0062aba8
                        }
                        if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                        else pendingBreak = 0;
                        lastBreak = curPos;
                    } else if (((CXStr*)(&token))->operator==((unsigned char*)("C")) != 0) {   // 0x005fe834
                        unsigned long cCol = 0xff000000;
                        int cFont = (int)FontPointer;
                        if (fontStack != 0) { cCol = (unsigned long)fontStack->colorValue; cFont = fontStack->fontValue; }
                        CXStr cArg;                             // EH state 7
                        (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &cArg, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                        this->ParseTagColor(*(CXStr*)&(cArg), &cCol); // 0x00581650
                        int cVal = (int)cCol;                    // the colour, live across the new
                        int cF   = cFont;                        // the font, live across the new
                        Node* n = (Node*)::operator new(0xc);  // 0x005c675d
                        if (n != 0) { n->next = fontStack; n->fontValue = cF; n->colorValue = cVal; }
                        else n = 0;
                        fontStack = n;
                        if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                        else pendingBreak = 0;
                        lastBreak = curPos;
                    } else {
                        if (((CXStr*)(&token))->operator==((unsigned char*)("F")) != 0) {   // 0x0060cc20
                            int fColor2 = (int)TextColor;
                            int fFont2 = (int)FontPointer;
                            if (fontStack != 0) { fColor2 = fontStack->colorValue; fFont2 = fontStack->fontValue; }
                            CXStr sizeArg;                             // EH state 8
                            (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &sizeArg, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            char cv;
                            if (sizeArg.rep == 0) cv = 0;
                            else if (0 >= ((int*)sizeArg.rep)[2]) cv = 0;
                            else if (((int*)sizeArg.rep)[3] == 0) cv = *(char*)((int*)sizeArg.rep + 5);
                            else cv = (char)((CXStr*)&sizeArg)->GetChar(0);   // 0x00576210
                            int idx = (int)cv - 0x31;
                            if (idx >= 0 && idx <= 6) {
                                CTextureFont** p;   // the manager's font idx (Fonts[idx], inlined: past the ends, the first)
                                if (idx >= g_pCXWndManager->Fonts.count || (p = &g_pCXWndManager->Fonts.data[idx],   // 0x00809db4
                                                                  g_pCXWndManager->Fonts.data == 0))   // 0x00809db4
                                    p = g_pCXWndManager->Fonts.data;   // 0x00809db4
                                if (*p != 0) fFont2 = (int)*p;
                                int f2c = fColor2;               // the colour, live across the new
                                int f2f = fFont2;                // the font, live across the new
                                Node* n = (Node*)::operator new(0xc);  // 0x005c675d
                                if (n != 0) { n->next = fontStack; n->fontValue = f2f; n->colorValue = f2c; }
                                else n = 0;
                                fontStack = n;
                            }
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("BR")) != 0 ||   // 0x00609198
                                   ((CXStr*)(&token))->operator==((unsigned char*)("P")) != 0) {   // 0x0060f998
                            pendingBreak = 1;
                            lastBreak = curPos;
                            CTextureFont* pf = FontPointer;
                            int h = pf->GetHeight();   // 0x005a4930
                            if (layout.lineHeight <= h) {
                                CTextureFont* pf2 = FontPointer;
                                layout.lineHeight = pf2->GetHeight();   // 0x005a4930
                            }
                            AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                            this->ResetTempVariablesForNewLine((SParseVariables*)(&layout)); // 0x00582580
                            (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("FONT")) != 0) {   // 0x0062aba0
                            int fd = (int)FontPointer;         // LOAD as its own named local, FIRST
                            unsigned long fColor = 0xff000000;
                            int fFont = fd;
                            char fSet = 0;
                            if (fontStack != 0) {
                                fColor = (unsigned long)fontStack->colorValue;
                                fFont = fontStack->fontValue;
                            }
                            int attrChar = (this->*(int (CStmlWnd::*)(CXStr, int*))&CStmlWnd::FastForwardPastSpaces)(tagBody, &tagPos);   // 0x00581f30; cast kept on purpose (measured): without it the code differs
                            for (;;) {
                                int tlen;
                                if (tagBody.rep) tlen = ((int*)tagBody.rep)[2]; else tlen = 0;
                                if (tagPos >= tlen) break;
                                while (((iswspace_char_t)iswspace)((char)attrChar) == 0 && (short)attrChar != 0) {  // 0x005ca2d1
                                    CXStr attrVal;                       // GetNextTagPiece 0x00582090's out parameter
                                    CXStr attrArg;                       // FastForwardPastQuotesAndGetNextTagPiece 0x005821b0's out parameter
                                    attrChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, void*, int))&CStmlWnd::GetNextTagPiece)(tagBody, &attrVal, &tagPos, (void*)CStmlWnd::IsCharacterNotEquals, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584120
                                    if (((CXStr*)(&attrVal))->operator==((unsigned char*)("COLOR")) != 0) {   // 0x0062ab98
                                        fSet = 1;
                                        attrChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &attrArg, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(attrArg), &fColor); // 0x00581650
                                    } else if (((CXStr*)(&attrVal))->operator==((unsigned char*)("FACE")) != 0) {   // 0x00600c9c
                                        fSet = 1;
                                        attrChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &attrArg, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagFace(*(CXStr*)&(attrArg), (const CTextureFont**)&fFont); // 0x005819e0
                                    }
                                }
                                attrChar = (this->*(int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(&tagPos, tagBody);   // 0x005825b0; cast kept on purpose (measured): without it the code differs
                            }
                            if (fSet != 0) {
                                int nv2 = (int)fColor;                  // live across the new
                                int nv1 = fFont;                        // live across the new
                                Node* n = (Node*)::operator new(0xc);  // 0x005c675d
                                if (n != 0) { n->next = fontStack; n->fontValue = nv1; n->colorValue = nv2; }
                                else n = 0;
                                fontStack = n;
                            }
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("B")) != 0) {   // 0x005fe848
                            dv.boldDepth = dv.boldDepth + 1;
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("U")) != 0) {   // 0x0060fa58
                            dv.underlineDepth = dv.underlineDepth + 1;
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("A")) != 0) {   // 0x00600cb0
                            int savedIdx = LinkElements.Count;
                            StyledElem elem;                               // EH state 0xb
                            int aNameChar = (this->*(int (CStmlWnd::*)(CXStr, int*))&CStmlWnd::FastForwardPastSpaces)(tagBody, &tagPos);   // 0x00581f30; cast kept on purpose (measured): without it the code differs
                            for (;;) {
                                int tlen;
                                if (tagBody.rep) tlen = ((int*)tagBody.rep)[2]; else tlen = 0;
                                if (tagPos >= tlen) break;
                                while (((iswspace_char_t)iswspace)((char)aNameChar) == 0 && (short)aNameChar != 0) {  // 0x005ca2d1
                                    CXStr aName;
                                    CXStr aVal;
                                    aNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, void*, int))&CStmlWnd::GetNextTagPiece)(tagBody, &aName, &tagPos, (void*)CStmlWnd::IsCharacterNotEquals, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584120
                                    if (((CXStr*)(&aName))->operator==((unsigned char*)("HREF")) != 0) {   // 0x0062ab90
                                        aNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        if (_strnicmp(((CXStr*)&aVal)->operator char*(), "FILE:///", 8) == 0) {  // 0x005d6660; 0x0062ab84
                                            elem.type = 0;
                                            int j = 8;
                                            for (;;) {
                                                int vlen;
                                                if (aVal.rep) vlen = ((int*)aVal.rep)[2]; else vlen = 0;
                                                int j8 = j - 8;
                                                if (j8 >= vlen - 8) break;
                                                if (aVal.rep == 0) dv.cc = 0;
                                                else if (j >= ((int*)aVal.rep)[2]) dv.cc = 0;
                                                else if (((int*)aVal.rep)[3] == 0) dv.cc = *((char*)aVal.rep + j + 0x14);
                                                else dv.cc = (char)(aVal.*(int (__fastcall CXStr::*)(int, int))&CXStr::GetChar)(j8, j);   // 0x00576210 through a fastcall-typed member pointer: j8 passed in a register, as the original passes it; the reference is the real ?GetChar@CXStr@@QAEDH@Z; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                                                ((CXStr*)&elem.str)->operator+=(dv.cc);   // 0x00577430
                                                j = j + 1;
                                            }
                                        }
                                    } else if (((CXStr*)(&aName))->operator==((unsigned char*)("SOVREPORT")) != 0) {   // 0x0062ab78
                                        aNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        elem.type = 5;
                                        ((CXStr*)&elem.str)->operator=(*(CXStr*)&aVal);   // 0x00576140
                                    } else if (((CXStr*)(&aName))->operator==((unsigned char*)("WNDNOTIFY")) != 0) {   // 0x0062ab6c
                                        aNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 0);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        elem.type = 6;
                                        ((CXStr*)&elem.str)->operator=(*(CXStr*)&aVal);   // 0x00576140
                                    } else if (((CXStr*)(&aName))->operator==((unsigned char*)("TARGET")) != 0) {   // 0x00600cb4
                                        aNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseLinkTarget(*(CXStr*)&(aVal), (ESTMLTargetValue*)&elem.targ); // 0x00581ea0
                                    }
                                }
                                aNameChar = (this->*(int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(&tagPos, tagBody);   // 0x005825b0; cast kept on purpose (measured): without it the code differs
                            }
                            int n = LinkElements.Count;
                            ArrayClass2<SLinkInfo>* ea = &LinkElements;
                            if (n >= 0) {
                                ea->Assure(n + 1);   // 0x0058aee0
                                if (ea->Valid != 0) ea->Count = n + 1;
                                {
                                    if (ea->Valid != 0) {
                                        (((StmlEl_v1*)((StyledElem*)ea->Pages[n >> ea->PageShift]
                                            + (ea->PageMask & n)))->*(void (StmlEl_v1::*)(StyledElem*))&StmlEl_v1::CopyStyledTextElement)(&elem);   // 0x00588ce0 (re-typed)
                                    }
                                }
                            }
                            Node* cn = (Node*)::operator new(8);  // 0x005c675d
                            if (cn != 0) { cn->next = colorStack; cn->fontValue = savedIdx; }
                            else cn = 0;
                            colorStack = cn;
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("HEAD")) != 0) {   // 0x00600be4
                            CXStr headText;                     // constructed first
                            CXStr tagBody2;                     // constructed second
                            {                                    // depth+1 -> group B one slot deeper
                            int p2 = curPos;
                            curChar = (this->*(int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(&curPos, text);       // the loop's peel: ends in a jump; 0x005825b0; cast kept on purpose (measured): without it the code differs
                            goto HEAD_ENTER;
HEAD_TITLE:                                                              // interposed: makes the peel end in a jump
                            curPos = p2;
                            ParseSTMLHead(headText);   // 0x00584220
                            goto HEAD_DONE;
HEAD_ENTER:
                            while (1) {                                  // L6c: while(1)+break is NOT rotated
                                if (curPos >= dv.textLen) break;
                                if ((short)curChar == 0x3c) {
                                    p2 = curPos;
                                    this->GetNextChar(&p2, text);   // 0x005825b0
                                    this->FastForwardToEndOfTag(text, (CXStr*)(&tagBody2), &p2, '>'); // 0x00582250
                                    int tp2 = 0;
                                    this->GetThisChar(tp2, tagBody2);   // 0x00582640
                                    (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, void*, int))&CStmlWnd::GetNextTagPiece)(tagBody2, &token, &tp2, (void*)CStmlWnd::IsCharacterNotASpaceAndNotNULL, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584130
                                    if (((CXStr*)(&token))->operator==((unsigned char*)("/HEAD")) != 0) {   // 0x0062ab64
                                        goto HEAD_TITLE;             // the title block hoisted
                                    }
                                    if (tagBody2.rep) ((CXStr*)(&tagBody2))->FreeRep((int)(tagBody2.rep)); // 0x00575dc0
                                    tagBody2.rep = 0;
                                    if (token.rep) ((CXStr*)(&token))->FreeRep((int)(token.rep)); // 0x00575dc0
                                    token.rep = 0;
                                    curChar = (this->*(int (CStmlWnd::*)(int, CXStr))&CStmlWnd::GetThisChar)(curPos, text);   // 0x00582640; cast kept on purpose (measured): without it the code differs
                                }
                                ((CXStr*)&headText)->operator+=((unsigned short)(short)curChar);   // 0x005774c0
                                curChar = (this->*(int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(&curPos, text);   // the loop's latch: ends in a jump; 0x005825b0; cast kept on purpose (measured): without it the code differs
                            }
HEAD_DONE: ;
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("BODY")) != 0) {   // 0x0062ab5c
                            this->ResetLinesStructure(lines); // 0x00582360
                            this->InitializeTempVariables((SParseVariables*)&layout, rect);   // 0x00582420
                            this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
                            (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            int bNameChar = (this->*(int (CStmlWnd::*)(CXStr, int*))&CStmlWnd::FastForwardPastSpaces)(tagBody, &tagPos);   // 0x00581f30; cast kept on purpose (measured): without it the code differs
                            for (;;) {
                                int tlen;
                                if (tagBody.rep) tlen = ((int*)tagBody.rep)[2]; else tlen = 0;
                                if (tagPos >= tlen) break;
                                while (((iswspace_char_t)iswspace)((char)bNameChar) == 0 && (short)bNameChar != 0) {  // 0x005ca2d1
                                    CXStr bName;
                                    CXStr bVal;
                                    bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, void*, int))&CStmlWnd::GetNextTagPiece)(tagBody, &bName, &tagPos, (void*)CStmlWnd::IsCharacterNotEquals, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584120
                                    if (((CXStr*)(&bName))->operator==((unsigned char*)("TEXT")) != 0) {   // 0x0062ab54
                                        unsigned long col = TextColor;
                                        bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(bVal), &col); // 0x00581650
                                        TextColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)("LINK")) != 0) {   // 0x0062ab4c
                                        unsigned long col = LinkColor;
                                        bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(bVal), &col); // 0x00581650
                                        LinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)("VLINK")) != 0) {   // 0x0062ab44
                                        unsigned long col = VLinkColor;
                                        bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(bVal), &col); // 0x00581650
                                        VLinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)("ALINK")) != 0) {   // 0x0062ab3c
                                        unsigned long col = ALinkColor;
                                        bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(bVal), &col); // 0x00581650
                                        ALinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)("MLINK")) != 0) {   // 0x0062ab34
                                        unsigned long col = MLinkColor;
                                        bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(bVal), &col); // 0x00581650
                                        MLinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)("BGCOLOR")) != 0) {  // 0x0062ab2c
                                        unsigned long col = BGColor;
                                        bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(bVal), &col); // 0x00581650
                                        BGColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)("BACKGROUND")) != 0) {   // 0x0062ab20
                                        bNameChar = (this->*(int (CStmlWnd::*)(CXStr, CXStr*, int*, int))&CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        CUITextureInfo* res = g_pSidlManager->FindTexture(*(CXStr*)&(bVal)); // 0x00809dbc; 0x0059b8e0
                                        if (res != 0) {
                                            DrawTemplate->Background = *res;   // the name's copy: CXStr::operator= 0x00576140
                                        }
                                    }
                                }
                                bNameChar = (this->*(int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(&tagPos, tagBody);   // 0x005825b0; cast kept on purpose (measured): without it the code differs
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)("TABLE")) != 0) {   // 0x0062ab18
                            AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                            this->ResetTempVariablesForNewLine((SParseVariables*)(&layout)); // 0x00582580
                            (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
                            ParseSTMLTable(text, &curPos, tagBody, (SParseVariables*)&layout);   // 0x00584540
                        } else {
                            curPos = startPos;
                            CTextureFont* pf = layout.tl.font;
                            layout.curWidth += pf->GetWidth('<');   // 0x005a4870
                            if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                                int h = pf->GetHeight();   // 0x005a4930
                                if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();   // 0x005a4930
                                ((CXStr*)&layout.tl.line)->operator+=((unsigned short)0x3c);   // 0x005774c0
                            } else {
                                int w = pf->GetWidth('<');   // 0x005a4870
                                int* plb = &lastBreak;
                                int prev = *plb;
                                layout.curWidth -= w;
                                if (layout.f54 < prev) {
                                    int t2 = curPos - prev;           // t2 before n2
                                    int n2;
                                    if (layout.tl.line.rep) n2 = ((int*)layout.tl.line.rep)[2]; else n2 = 0;
                                    ((CXStr*)&layout.tl.line)->operator=(((CXStr*)&layout.tl.line)->Left(n2 - t2));   // 0x00576140, Left 0x0041c1e3
                                    curPos = prev;
                                } else {
                                    curPos = startPos - 1;
                                }
                                this->AddTextPieceToLine((SParseVariables*)&layout); // 0x00581250
                                AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                                this->ResetTempVariablesForNewLine((SParseVariables*)(&layout)); // 0x00582580
                                this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
                                (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            }
                            goto LAB_skip1160;
                        }
                    }
                    this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
LAB_skip1160:
                    ;
                } else if (sc == 0x26) {
                    CXStr ent;                              // EH state 0x14
                    int entPos = curPos;                     // kept apart from curPos, which is restored from it
                    int entChar = 0x20;
                    this->GetNextChar(&curPos, text);   // 0x005825b0
                    this->FastForwardToEndOfTag(text, (CXStr*)(&ent), &curPos, ';'); // 0x00582250
                    if (this->ParseAmpersand(*(CXStr*)&(ent), (char*)(&entChar)) == 0) { // 0x00581de0
                        entChar = 0x26;
                        curPos = entPos;
                    }
                    CTextureFont* pf = layout.tl.font;
                    layout.curWidth += (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)entChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                    if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                        int h = pf->GetHeight();   // 0x005a4930
                        if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();   // 0x005a4930
                        ((CXStr*)&layout.tl.line)->operator+=((unsigned short)(short)entChar);   // 0x005774c0
                    } else {
                        int w = (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)entChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                        int* plb = &lastBreak;
                        int prev = *plb;
                        layout.curWidth -= w;
                        if (layout.f54 < prev) {
                            entPos = prev;                 // entPos carries prev
                            int t2 = curPos - entPos;
                            int n;
                            if (layout.tl.line.rep) n = ((int*)layout.tl.line.rep)[2]; else n = 0;
                            ((CXStr*)&layout.tl.line)->operator=(((CXStr*)&layout.tl.line)->Left(n - t2));   // 0x00576140, Left 0x0041c1e3
                        } else {
                            entPos = entPos - 1;
                        }
                        curPos = entPos;
                        this->AddTextPieceToLine((SParseVariables*)&layout); // 0x00581250
                        AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                        this->ResetTempVariablesForNewLine((SParseVariables*)(&layout)); // 0x00582580
                        this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
                        (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    }
                } else {
                    CTextureFont* pf = layout.tl.font;
                    layout.curWidth += (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)curChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                    ((CXStr*)&layout.tl.line)->operator+=((unsigned short)sc);   // 0x005774c0
                    if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                        int h = pf->GetHeight();   // 0x005a4930
                        if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();   // 0x005a4930
                        if (GetLocaleIndex() == 6 && GetLocaleIndex() == 3) {   // 0x00435f22
                            lastBreak = curPos;
                            goto LAB_00583fd4;
                        }
                    } else {
                        int w = (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)curChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                        layout.curWidth -= w;                 // subtract first
                        int* plb = &lastBreak;
                        int prev;                             // prev is read inside the taken arm
                        if (layout.f54 < lastBreak) {
                            prev = *plb;
                            int t2 = curPos - prev;           // t2 before n
                            int n;
                            if (layout.tl.line.rep) n = ((int*)layout.tl.line.rep)[2]; else n = 0;
                            ((CXStr*)&layout.tl.line)->operator=(((CXStr*)&layout.tl.line)->Left(n - t2));   // 0x00576140, Left 0x0041c1e3
                            curPos = prev;
                        } else {
                            curPos = curPos - 1;
                        }
                        this->AddTextPieceToLine((SParseVariables*)&layout); // 0x00581250
                        AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                        this->ResetTempVariablesForNewLine((SParseVariables*)(&layout)); // 0x00582580
                        this->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack)); // 0x00581160
                        (this->*(void (CStmlWnd::*)(Layout*, char))&CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // 0x005811f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    }
                }
            }
            (void)startPos;
            curChar = (this->*(int (CStmlWnd::*)(int*, CXStr))&CStmlWnd::GetNextChar)(&curPos, text);   // 0x005825b0; cast kept on purpose (measured): without it the code differs
        } while (curPos < dv.textLen);
    }

    if (layout.tl.line.rep != 0 && ((int*)layout.tl.line.rep)[2] != 0) (this)->AddTextPieceToLine((SParseVariables*)&layout); // 0x00581250
    if (0 < layout.arr.count) AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0

    return RetStr(layout.f58, layout.f4c);
}
