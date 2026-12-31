// CHashCXStrInt32.h -- shared class header.
// A hash of CXStr -> int: 4096 bins (the ctor 0x005adac0), each an ArrayClass2<CKeyCXStrValueInt32>; KeyToBin 0x005adcf0
// returns the bin (hash & 0xFFF). Members, types and access from MMOBUGS (EQClasses.h) and the Mac; layout from the definers.
#ifndef CHASHCXSTRINT32_H
#define CHASHCXSTRINT32_H

#include "CXStr.h"
#include "ArrayClass2.h"

class CKeyCXStrValueInt32 {                                     // one entry: 8 bytes (the ArrayClass2 element size)
public:
    // implicit default ctor (Insert 0x005adde0 inlines it); its out-of-line copy is 0x005922c0, made /Ot where first needed
                                                                // (same code as the CXMLSOMNodePtr ctor; folded)
    ~CKeyCXStrValueInt32() {}                                   // inline (Insert inlines it); its out-of-line copy is 0x00402247 (same
                                                                // code as CXStr's dtor; folded)

    CXStr Key;                                                  // +0x00 the key (CHashCXStrInt32::LookUp compares it)
    int   Value;                                                // +0x04 the value (LookUp returns it)
};

// ArrayClass2<ArrayClass2<CKeyCXStrValueInt32> >::Reset, inline (CHashCXStrInt32's dtor 0x005adc80 and the bin array's
// dtor 0x005adf60 inline it; no out-of-line copy is known)
template<> inline void ArrayClass2<ArrayClass2<CKeyCXStrValueInt32> >::Reset()
{
    for (int i = 0; i < PageCount; i++) {
        ArrayClass2<CKeyCXStrValueInt32>* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

class CHashCXStrInt32 {
public:
    CHashCXStrInt32();                                          // 0x005adac0
    ~CHashCXStrInt32();                                         // 0x005adc80
    bool Insert(const CXStr& key, int value);                   // 0x005adde0
    bool LookUp(const CXStr& key, int& value) const;            // 0x005add60
    void Reset();                                               // 0x005adec0
private:
    int  KeyToBin(const CXStr& key) const;                      // 0x005adcf0
public:
    ArrayClass2<ArrayClass2<CKeyCXStrValueInt32> > Bins;        // +0x00 the bins (the ctor sizes it to 4096; KeyToBin returns hash & 0xFFF)
};                                                              // 0x1C bytes

#endif // CHASHCXSTRINT32_H
