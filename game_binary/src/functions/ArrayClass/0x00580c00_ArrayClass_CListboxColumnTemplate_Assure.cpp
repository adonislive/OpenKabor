#include "CXStr.h"   // the shared CXStr (CXStr checklist item 12), before any optimize pragma
#pragma inline_depth(0)
void tu_context_00580c00(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file: CXStr's copy ctor compiled out of line first (as 0x0058d2b0)
#pragma inline_depth()
// 0x00580c00 ArrayClass<CListboxColumnTemplate>::Assure: grows the flat array


#include "ArrayClass.h"
class CTAFrameDraw;
class CParamListboxColumn;   // the column ctor's parameter

#pragma optimize("t", on)

// Left on purpose: CListboxColumnTemplate is a local copy of CListboxTemplate.h's (same layout and names) because
// here its ctor's argument is defaulted, so new[] feeds the compiler's default-ctor closure (push 0; call 0x0057eb60; ret = the
// binary's 0x00580d70, ??_F), and its dtor is inline (each delete[] brings its 1 state); the header declares neither form.
class CListboxColumnTemplate {   // 0x14 bytes -- (placement): the element is the definer's class (0x0057eb60)
public:
    CTAFrameDraw* Header;     // +0x00
    CXStr         Heading;    // +0x04
    int           Width;      // +0x08
    unsigned char Sortable;   // +0x0C  (+3 pad)
    CXStr         DataType;   // +0x10
    CListboxColumnTemplate(CParamListboxColumn* tmpl = 0);   // 0x0057eb60
    ~CListboxColumnTemplate() {}   // inline: each delete[] brings its 1 state (the original's unwind entries 1 and 2 have no action)
};

template<> void ArrayClass<CListboxColumnTemplate>::Assure(int newCapacity)   // 0x00580c00
{
    if (newCapacity != 0 && (newCapacity > this->alloc || this->data == 0)) {
        int newElementCount = newCapacity * 2 + 8;
        CListboxColumnTemplate* newArr = new CListboxColumnTemplate[newElementCount];
        CListboxColumnTemplate* oldArray = this->data;
        if (newArr != 0) {
            int copiedElementCount = 0;
            if (this->data != 0 && this->count > 0) {
                do {
                    CListboxColumnTemplate* d = &newArr[copiedElementCount];
                    CListboxColumnTemplate* s = &this->data[copiedElementCount];
                    d->Header = s->Header;
                    d->Heading = s->Heading;   // CXStr::operator=(const CXStr&) 0x00576140
                    d->Width = s->Width;
                    d->Sortable = s->Sortable;
                    d->DataType = s->DataType;   // CXStr::operator=(const CXStr&) 0x00576140
                    copiedElementCount++;
                } while (copiedElementCount < this->count);
            }
            if (this->data != 0)
                delete[] this->data;
            this->data = newArr;
            this->alloc = newElementCount;
        } else {
            if (oldArray != 0)
                delete[] oldArray;
            this->data = 0;
            this->alloc = 0;
            this->flag = 0;
        }
    }
}

#pragma optimize("", on)
