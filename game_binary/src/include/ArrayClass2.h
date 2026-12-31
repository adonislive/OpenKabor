// ArrayClass2.h -- shared class template header.
// The attested template ArrayClass2<T> (EQMac symbols: ArrayClass2<CXStr>, <CXMLDataPtr>, <CXMLSOMCursor>, <CParamRGB>,
// <CParamListboxColumn>, <long>, ...; members Assure, Reset, GetElementRefIdx, SetElementIdx, operator=, ctor, dtor). A
// chunked array: page size +0x00, mask +0x04, shift +0x08, page pointers +0x0C, count +0x10, page count +0x14, valid +0x18.
// - The ctor and the dtor are inline because the original inlines them (the node / schema ctors inline the ctor; the CParam
//   dtors inline the dtor; user, a departure from #43's "member declarations only").
// - The dtor calls Reset (Mac-attested; 0x005922d0). Reset is a generic inline template
//   defined below the class (CXStr checklist item 9): ~CParamControl 0x00598ab0 inlines it for its
//   CXMLSOMCursor array where ~CParamCombobox calls the out-of-line copy 0x005922d0 -- VC6's inline budget decides, as in
//   the original; each out-of-line copy's form follows its producing file's optimize state (/Os: 0x00402193 jmp Reset).
//   Defined inside the class body instead, it makes VC6 emit nothing for the explicit specializations in the Reset files
//   (#43; measured). CXStr / int keep their inline specializations below.
// - The other members are declarations; each element type's copy is an explicit specialization in its own file.
#ifndef ARRAYCLASS2_H
#define ARRAYCLASS2_H

#include "CXStr.h"

template <class T> class ArrayClass2 {
public:
    ArrayClass2()                         // inline (PPC ArrayClass2(void)): the page-size init, inline
    {
        Init(0x20);   // 0x00592840
    }
    ArrayClass2(int pageSize)             // inline: a temporary with its own page size (CParamScreen's ctor 0x005c09c0 assigns one)
    {
        Init(pageSize);   // 0x00592840
    }
    void Init(int pageSize)               // inline: the ctor's init; its out-of-line copy 0x00592840, which a declined site calls
    {                                     // with 0x20. A descriptive name, not attested (0x00592840; Zeal, MMOBUGS, Mac: none)
        int zero = 0;
        PageSize = 1;
        PageShift = zero;
        if (pageSize > 1) {
            do {
                PageSize <<= 1;
                PageShift++;
            } while (PageSize < pageSize);
        }
        PageMask = PageSize - 1;
        Pages = (T**)zero;
        Count = zero;
        PageCount = zero;
        Valid = 1;
    }
    ~ArrayClass2() { Reset(); }
    void Reset();                         // frees the pages (generic inline below the class)
    void Assure(int count);               // grows the page table / pages to hold count elements
    void CXMLSOMNode_resizeHashTable(int n);   // 0x00591cb0: name chosen for this project (not attested)
    void SetElementIdx(int index, const T& element);
    T& GetElementRefIdx(int index) const;   // const as PPC's; <CXMLSOMNodePtr> / <CXStr> / <int>: 0x00591cd0, <CXMLSOMCursor>: 0x00592490, <CParamRGB>: 0x0059d320, <CXMLDataClass>: 0x005ab300
    ArrayClass2<T>& operator=(const ArrayClass2<T>& other);

    int   PageSize;                      // +0x00 (the ctor sets 1, doubles it up to 0x20)
    int   PageMask;                      // +0x04 (the ctor: that value - 1)
    int   PageShift;                      // +0x08 (the ctor: the doubling count)
    T**   Pages;                      // +0x0C pages
    int   Count;                      // +0x10
    int   PageCount;                      // +0x14 page count
    bool  Valid;                      // +0x18 (the ctor sets 1)
};                                        // 0x1C bytes

template <class T> inline void ArrayClass2<T>::Reset()
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

template<> inline ArrayClass2<int>& ArrayClass2<int>::operator=(const ArrayClass2<int>& other)   // inline for the int placeholder only (the Screen / TabBox / Page ctors inline it); the other element types' copies are their own files (#43)
{
    if (this != &other) {
        Assure(0);
        if (Pages)
            Count = 0;
        if (other.Count) {
            Assure(other.Count);
            if (Valid && other.Count > 0) {
                for (int i = 0; i < other.Count; i++)
                    Pages[i >> PageShift][i & PageMask] = other.Pages[i >> other.PageShift][i & other.PageMask];
            }
            Count = other.Count;
        }
    }
    return *this;
}

// Reset for the element types whose dtors the original inlines (CParamCombobox 0x005bf360's CXStr array, CParamTabBox
// 0x005c0560's +0xF0 array (int is a placeholder there)).
template<> inline void ArrayClass2<CXStr>::Reset()
{
    for (int i = 0; i < PageCount; i++) {
        CXStr* page = Pages[i];           // the page read into a local first: CParamCombobox's dtor 0x005bf360 needs it (measured)
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

template<> inline void ArrayClass2<int>::Reset()
{
    for (int i = 0; i < PageCount; i++) {
        int* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

#endif // ARRAYCLASS2_H
