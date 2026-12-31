// HashCXStrElement.h -- shared class template header.
// The attested template HashCXStrElement<T, N> (EQMac symbols: HashCXStrElement<CXMLDataPtr, 16384>::Insert(CXStr const&,
// CXMLDataPtr) and its nested CKeyCXStrElementType, ArrayClass2<ArrayClass2<...::CKeyCXStrElementType> >::Assure(int)):
// a hash of CXStr -> T in N bins. Layout from CXMLDataManager's ctor 0x005a9630 (its +0x3C member) and Insert 0x005aaf40.
#ifndef HASHCXSTRELEMENT_H
#define HASHCXSTRELEMENT_H

#include "CXStr.h"
#include "ArrayClass2.h"

template <class T, int N> class HashCXStrElement {
public:
    class CKeyCXStrElementType {                                // one entry (16 bytes for T = CXMLDataPtr); its ctor and dtor are
    public:                                                     // the implicit ones (out-of-line copies 0x005ab8a0, 0x0059d9c0)
        CXStr Key;                                              // +0x00 the key (Insert stores it)
        T     Value;                                            // +0x04 the value (Insert stores it; a CXMLDataPtr in the one instantiation)
        CKeyCXStrElementType& operator=(const CKeyCXStrElementType& other);   // <CXMLDataPtr, 16384>: 0x005ab6b0 (Insert calls it)
    };

    HashCXStrElement()                                          // inline (CXMLDataManager's ctor 0x005a9630 inlines it): N bins
    {
        Bins.Assure(N);
        if (Bins.Pages)
            Bins.Count = N;
    }
    bool Insert(const CXStr& key, T value);                     // <CXMLDataPtr, 16384>: 0x005aaf40

    ArrayClass2<ArrayClass2<CKeyCXStrElementType> > Bins;       // +0x00 the bins (CXMLDataManager's ctor sizes it to N)
};

#endif // HASHCXSTRELEMENT_H
