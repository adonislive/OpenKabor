#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// Left on purpose: the definer's declaration -- 0x00589390, the line array's copy (ArrayClass<StyledTextElement>; ArrayClass.h
// declares no copy ctor), is defined on StyledTextArray under that link name (name_va.txt; STextLine/0x00589390), so the call goes through it.
struct StyledTextArray { void* CopyFrom(StyledTextArray* source); };   // 0x00589390; definer's declaration (?CopyFrom@StyledTextArray@@QAEPAXPAU1@@Z)
#include "CTextureFont.h"
// 0x00586090 CStmlWnd::GetVisiableText (Mac GetVisiableText(CXStr, CXRect) const, MMOBUGS (CXStr&, CXRect) const; was ours,
// ExtractTextFromStyledElements): appends to textBuffer the text of the lines' elements that fall inside rect (scrolled by VScrollPos),
// a newline after each line that added any, up to 20 lines, and returns it
// Source shape: each line is copied whole into a local (its elements by the copy 0x00589390, then top / middle / bottom), as eqgame does

#include "Interlocked.h"

#pragma optimize("t", on)


struct StyledTextItem_586 {
    /* +0x00 */ int font;     // CTextureFont*
    /* +0x04 */ int f04;
    /* +0x08 */ int f08;
    /* +0x0c */ int f0c;
    /* +0x10 */ int f10;
    /* +0x14 */ CXStr text;   // rep at +0x14
    /* +0x18 */ int f18;
    /* +0x1c */ int f1c;
    /* +0x20 */ int f20;
    /* +0x24 */ int f24;
};

struct StyledTextElement_2d0 {   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ), constructor 0x0058a450
    char pad[0x28];
    ~StyledTextElement_2d0();
};

// 0x1c bytes -- SAME layout as one page element (stride 0x1c)
// Left on purpose (measured): StmlLine_586 is a copied text line (and the page element it is copied from) whose ArrayClass of
// elements (+0x00..+0x0F) is written out as fields: the copy 0x00589390 builds it and the dtor below frees it. With an
// ArrayClass<StyledTextItem_586> member instead, ArrayClass's own ctor and dtor run around those: the function is 608 bytes, not 576.
struct StmlLine_586 {
    /* +0x00 */ StyledTextItem_586* data;
    /* +0x04 */ int count;
    /* +0x08 */ int alloc;
    /* +0x0c */ int flag;
    /* +0x10 */ int top;
    /* +0x14 */ int middle;
    /* +0x18 */ int bottom;

    StmlLine_586(StmlLine_586* slot) {
        ((StyledTextArray*)this)->CopyFrom((StyledTextArray*)((int*)slot));   // 0x00589390
        top = *(volatile int*)&slot->top;
        middle = *(volatile int*)&slot->middle;
        bottom = *(volatile int*)&slot->bottom;
    }
    ~StmlLine_586() {
        delete[] (StyledTextElement_2d0*)data;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
        data = 0;
        alloc = 0;
        count = 0;
    }
};






#include "CStmlWnd.h"
CXStr CStmlWnd::GetVisiableText(CXStr textBuffer, CXRect rect) const   // 0x00586090
{
    int lineCount = 0;
    CXRect clip = GetClientClipRect(); // 0x00574c10

    bool lineAdded = false;
    int total = StyledElements.Count;
    int elementCount;
    unsigned int idx = 0;
    // Left on purpose (measured): the line's elements are reached through a byte offset stepped by 0x28 (one StyledTextItem_586).
    // Indexed instead (&line.elements[i], line.elements + i, or offset counting elements) the y sum in the loop subtracts the font height
    // before VScrollPos: two instructions in the other order, same size.
    int offset;

    while ((int)idx < total && lineCount < 0x14) {
        {
            StmlLine_586* slot = (StmlLine_586*)StyledElements.Pages[(int)idx >> StyledElements.PageShift]
                + (StyledElements.PageMask & idx);   // the line's page, then its 0x1C-byte slot

            {
            StmlLine_586 line(slot);

            elementCount = line.count;

            int i = 0;
            if (elementCount > 0) {
                offset = 0;
                do {
                    {
                    StyledTextItem_586* e = line.data;
                    if (i < line.count && offset >= 0 && line.data != 0) {
                        e = (StyledTextItem_586*)((char*)line.data + offset);
                    }
                    StyledTextItem_586 ec = *e;   // full 0x28-byte element copy (CXStr copy-ctor at +0x14)
                    CTextureFont* font = (CTextureFont*)ec.font;

                    int h = font->GetHeight();
                    int* ptop = &line.top;
                    int y = (*ptop - this->VScrollPos - h) + rect.top;
                    if (y > rect.top - h && y < rect.bottom) {
                        ((CXStr*)(&textBuffer))->operator+=(*(CXStr*)(&ec.text)); // 0x005770d0
                        lineAdded = true;
                    }
                    } // close scope -> ec dtor runs
                    i++;
                    offset += 0x28;
                } while (i < elementCount);
            }

            if (lineAdded) {
                lineAdded = false;
                ((CXStr*)(&textBuffer))->operator+=((char)0x0a); // 0x00577430
                lineCount++;
            }
            }  // the line's destructor runs here, before idx++, as eqgame orders them

            idx++;
        }
    }

    // the parameter itself is returned
    return textBuffer;
}
#pragma optimize("", on)
