
// 0x0059d070 ArrayClass2<CXMLDataClass>::Reset, on the stand-in ArrayClass2_CXMLDataClass, the instance's layout written out as CXWnd.h's ArrayClass2_int (the notes below; our earlier name: clearElementArray)

#pragma optimize("t", on)

// Left on purpose (measured): this file's own CXMLDataClass, with the members it uses named as CXMLDataClass.h; with CXMLDataClass.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLDataClass { public:   // class: the key ArrayClass2<CXMLDataClass>'s name carries --   // the element class (0x2c bytes): its destructor is the definer at 0x0059d280 (??1CXMLDataClass@@QAE@XZ)
    char pad[0x2c];
    ~CXMLDataClass();
};

// Left on purpose: 0x0059d070 is ArrayClass2<CXMLDataClass>::Reset (the file's name), defined on the stand-in under
// the link name name_va.txt gives it; it folds with the compiler-made ~ArrayClass2<CXMLDataClass> (compiler_generated.txt), and
// CXMLDataClass.h defines that Reset specialization inline, so this out-of-line copy cannot also be the specialization.
struct ArrayClass2_CXMLDataClass {
    int PageSize;               // +0x00 (ArrayClass2.h's field names)
    int PageMask;               // +0x04
    int PageShift;              // +0x08
    CXMLDataClass** Pages;      // +0x0c
    int Count;                  // +0x10
    int PageCount;              // +0x14
    bool Valid;                 // +0x18
    void Reset();   // 0x0059d070
};

void ArrayClass2_CXMLDataClass::Reset()   // 0x0059d070
{
    int i = 0;
    if (PageCount > 0) {
        do {
            CXMLDataClass* elem = Pages[i];
            delete[] elem;   // ??_M 0x005c64b0 + ~CXMLDataClass 0x0059d280 + operator delete 0x005c63b3
        } while (++i < PageCount);
    }
    ::operator delete((void*)Pages);  // 0x005c63b3
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

// the same code as the destructor ~CSidlManager 0x00596f60 calls for its ArrayClass2<CXMLDataClass> member
// (??1?$ArrayClass2@VCXMLDataClass@@@@QAE@XZ: ArrayClass2's dtor is its Reset, inline) -- fold line
// Left on purpose (measured): a local copy of ArrayClass2.h's template (its field names) with the dtor only declared;
// on ArrayClass2.h (dtor inline) this object no longer defines ??1?$ArrayClass2@VCXMLDataClass@@@@QAE@XZ, the copy it supplies.
template <class T> class ArrayClass2 {   // this file's view of the template's fields
public:
    ~ArrayClass2();
    int PageSize, PageMask, PageShift;   // +0x00..+0x08
    T** Pages;
    int Count;
    int PageCount;
    bool Valid;
};
template<> ArrayClass2<CXMLDataClass>::~ArrayClass2()
{
    int i = 0;
    if (PageCount > 0) {
        do {
            CXMLDataClass* elem = Pages[i];
            delete[] elem;
        } while (++i < PageCount);
    }
    ::operator delete((void*)Pages);
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
