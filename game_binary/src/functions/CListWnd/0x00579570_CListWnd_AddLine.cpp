#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)
// 0x00579570 CListWnd::AddLine (Mac AddLine(SListWndLine), by value; MMOBUGS's const pointer form, probed, makes AddString
// 0x005797a0 0x150 bytes, not 0x1b0): inserts the line in sort order (style
// 0x40000, Compare, slot 70, 0x0057cd10) or appends it, and returns its row
// Source shape: the by-value line's cell-array destructor branches on a flag set just before each return, so the append path deletes the
// cells inline and the insert path calls the compiler-generated deleting destructor 0x0057d4b0, as eqgame has them

#include "CListWnd.h"
extern "C" {
    void CopyFrom();   // 0x0057d540
}


#pragma optimize("t", on)


//   ~ArrayClass_AL's real delete[] now lets VC6 choose per site (append: inline, insert: a CALL of the compiler-generated ??_ESListWndCell 0x0057d4b0, emitted here)

struct SListWndCell_AL {
    int TextureAnimation;       // +0x00
    CXStr Text;                 // +0x04
    int Color;                  // +0x08
    SListWndCell_AL() : Color(-1) { TextureAnimation = 0; }
};

struct SListWndCell {   // the 0xc-byte cell, destructor 0x00579950 (??1SListWndCell@@QAE@XZ)
    char pad[0xc];
    ~SListWndCell();
};

struct ArrayClass_AL {
    SListWndCell_AL* data;      // +0
    int count;                  // +4
    int alloc;                  // +8
    char flag;                  // +0xc
    ArrayClass_AL() { flag = 1; data = 0; count = 0; alloc = 0; }
    ~ArrayClass_AL();   // defined inline after SListWndLine (below)
};

// Left on purpose: a local SListWndLine (SListWndLine.h's 0x1C-byte layout): this copy carries its own Cells array type (ArrayClass_AL, inline dtor) and makes the implicit dtor 0x00579760 this object's (the keeper);
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
struct SListWndLine {
    ArrayClass_AL Cells;        // +0 (16B)
    unsigned int  Data;         // +0x10 (SListWndLine.h's names)
    int           Height;       // +0x14
    unsigned char Selected;     // +0x18
    unsigned char Enabled;      // +0x19
};

// Link-steering item, NOT recovered source: never called, never emitted. It makes VC6
// define SListWndLine's implicit dtor (0x00579760) before ~ArrayClass_AL's delete[] defines ??_ESListWndCell (0x0057d4b0),
// so the dtor's out-of-line copy comes right after the main, as eqgame.
inline void tu_context_00579570_1(SListWndLine* p) { p->SListWndLine::~SListWndLine(); }

inline ArrayClass_AL::~ArrayClass_AL()
    {
        // inline-budget weight (measured): 48 self-stores make the insert path's delete[] a CALL of the compiler-generated ??_ESListWndCell (0x0057d4b0) and keep the append path inline, as the original (47: both inline; 48-51: identical; 52: no)
        count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count;
        if (data != 0)
            delete[] (SListWndCell*)data;
        data = 0;
        alloc = 0;
        count = 0;
    }




extern "C" void g_ctx_pad_CListWnd_AddLine(void) { }   // 0x00579570; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

class ArrayClass_SListWndLine { public:
 void Assure(int newSize); };   // definer's declaration (?Assure@ArrayClass_SListWndLine@@QAEXH@Z)
// Left on purpose: the definer's declaration -- 0x0057d540 (SListWndLine/0x0057d540_SListWndLine_operator=.cpp) is still defined on SListWndLine_CLD under that link name (name_va.txt), so the call goes through it.
struct SListWndLine_CLD {   // definer's declaration (?CopyFrom@SListWndLine_CLD@@QAEPAU1@PAH@Z)
    SListWndLine_CLD* CopyFrom(int* sourceItem);   // 0x0057d540
};
inline void __fastcall CopyListItemData(SListWndLine* dst, SListWndLine* sourceLine, int* src)   // 0x0057d540 (inline: the definer's member, called through this file's fastcall pointer with dst, sourceLine and src)
{
    union { SListWndLine_CLD* (SListWndLine_CLD::*m)(int*); void (__fastcall* f)(SListWndLine*, SListWndLine*, int*); } u;
    u.m = &SListWndLine_CLD::CopyFrom;   // 0x0057d540
    u.f(dst, sourceLine, src);
}
// 0x00579570
int CListWnd::AddLine(SListWndLine line)
{
    int i;
    int off;
    if (WindowStyleFlags & 0x40000) {
        i = 0;
        if (i < Lines.count) {
        ArrayClass<SListWndLine>* lines = &Lines;
        off = 0;
        i = 0;
        for (; i < Lines.count; ) {
            // left on purpose (measured): the line is reached by its byte offset (off, 0x1c a line; the move loop below shares it), as
            // eqgame's code steps it; as Compare(line, (*lines)[i]) through ArrayClass's operator[] the function is the same 0x1F0 bytes with
            // other code, and ~ArrayClass_AL is no longer made out of line here
            SListWndLine* cmp;
            if (i < lines->count && off >= 0 && lines->data != 0)
                cmp = (SListWndLine*)((char*)lines->data + off);
            else
                cmp = lines->data;
            int r = Compare(line, *cmp);
            if (r < 0 && SortAscending != 0)
                goto do_insert;
            if (r > 0) {
                if (SortAscending == 0)
                    goto do_insert;
                i++;
                off += 0x1c;
                continue;
            }
            i++;
            off += 0x1c;
        }
        }
    }
    goto do_append;
do_insert:
    {
        ArrayClass<SListWndLine>* lines = &Lines;
        if (i >= 0) {
            if (i >= lines->count) {
                int newCount = i + 1;
                ((ArrayClass_SListWndLine*)(lines))->Assure(newCount); // 0x0057d6c0
                if (lines->data) lines->count = newCount;
                if (lines->data) ((SListWndLine_CLD*)(&lines->data[i]))->CopyFrom((int*)&line);   // 0x0057d540
            } else {
                ((ArrayClass_SListWndLine*)(lines))->Assure(lines->count + 1); // 0x0057d6c0
                if (lines->data != 0) {
                    int n = lines->count;
                    if (n > i) {
                        // left on purpose (measured): the lines are moved up by their byte offset (off, 0x1c a line), as eqgame's
                        // code steps them; an index (&base[j]) or a stepped SListWndLine* changes the code
                        off = n * 0x1c;
                        int k;
                        k = (n - i) + (int)((char*)&k - (char*)&k);
                        do {
                            SListWndLine* base = lines->data;
                            SListWndLine* d = (SListWndLine*)((char*)base + off);
                            SListWndLine* s = (SListWndLine*)((char*)base + off - 0x1c);
                            CopyListItemData(d, s, (int*)s);
                            off -= 0x1c;
                            k--;
                        } while (k != 0);
                    }
                    ((SListWndLine_CLD*)(&lines->data[i]))->CopyFrom((int*)&line);   // 0x0057d540
                    lines->count = lines->count + 1;
                }
            }
        }
        CalculateVSBRange();
        return i;
    }
do_append:
    {
        ArrayClass<SListWndLine>* arr2 = &Lines;
        int ic = Lines.count;
        line.Height = -1;
        if (ic >= 0) {
            int newCount = ic + 1;
            ((ArrayClass_SListWndLine*)(arr2))->Assure(newCount); // 0x0057d6c0
            if (arr2->data) arr2->count = newCount;
            if (arr2->data) ((SListWndLine_CLD*)(&arr2->data[ic]))->CopyFrom((int*)&line);   // 0x0057d540
        }
        int c0 = Lines.count;
        int cnt = c0 - 1;
        CalculateVSBRange();
        return cnt;
    }

}
