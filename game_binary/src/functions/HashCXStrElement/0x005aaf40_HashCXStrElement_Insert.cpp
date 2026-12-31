// HashCXStrElement<CXMLDataPtr, 16384>::Insert (0x005aaf40) -- hashes the key's characters (GetStringCharacterAtIndex 0x005ab0e0;
// h = h * 16 + c, the top four bits folded back in), keeps 14 bits (& 0x3FFF) and appends (key, value) to that bin (Assure 0x005ab710,
// CKeyCXStrElementType::operator= 0x005ab6b0); returns true
// (Mac, PPC HashCXStrElement<CXMLDataPtr, 16384>::Insert(const CXStr&, CXMLDataPtr))
// Left on purpose (a local class, measured): this file declares its own CXMLDataPtr and
// HashCXStrElement, with the headers' names and field names, so the symbols agree: the original releases the entry's
// value through Free out of line and the parameter with Free inline, which the one shared inline CXMLDataPtr does not
// reproduce. RawSub is the entry's value on its raw view for the same reason (its dtor stores the vtable, then CALLS
// Free 0x005a9d90). The value's object is the real CXMLData.
#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLData.h"
class CXMLDataPtr {                         // local: the parameter's form (vtable 0x005eb244; the release inline)
public:
    virtual ~CXMLDataPtr() {
        if (Data) {
            int rc = Data->RefCount;
            rc--;
            Data->RefCount = rc;
            if (rc == 0) {
                if (Data) delete Data;
            }
        }
    }
    void Free();                            // 0x005a9d90
    char IsLeaf;                             // +0x04
    char pad[3];
    union { CXMLData* Data; CXMLData* DataAlias; };   // +0x08
};
#pragma optimize("t", on)
inline void CXMLDataPtr::Free()             // 0x005a9d90 when declined -- the producer 0x005a9e60's body and its 4-read budget knob
{                                           // (Insert declines it; the entry's out-of-line dtor copy, binary 0x0059d9c0, expands it)
    int d1 = (int)Data;
    int d2 = (int)Data;
    int d3 = (int)Data;
    int d4 = (int)Data;
    int d5 = (int)Data;
    int d6 = (int)Data;
    int d7 = (int)Data;
    int d8 = (int)Data;
    int d9 = (int)Data;
    int d10 = (int)Data;
    int d11 = (int)Data;
    int d12 = (int)Data;
    int d13 = (int)Data;
    int d14 = (int)Data;
    int d15 = (int)Data;
    int d16 = (int)Data;
    if (Data) {
        Data->RefCount--;
        if (Data->RefCount == 0) {
            if (Data) delete Data;
            Data = 0;
        }
    }
}
#pragma optimize("", on)
// the entry's value: its dtor emits the vtable store inline, then CALLS Free 0x005a9d90
// Left on purpose (measured): RawSub is CXMLDataPtr (an XML data pointer) in this file's own form; as CXMLDataPtr (its header's fields at
// the same offsets) the file does not compile (C2084: function 'class CXMLDataPtr &__thiscall CXMLDataPtr::operator =(const class CXMLDataPtr &)' a).
// It also carries inline member bodies that this function's code expands.
struct RawSub {
    void* vtable;
    char IsLeaf;
    char pad[3];
    CXMLData* Data;
    RawSub& operator=(const CXMLDataPtr& s);
    ~RawSub() {
        vtable = (void*)0x5eb244;   // ??_7CXMLDataPtr@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable
        ((CXMLDataPtr*)this)->Free();       // 0x005a9d90
    }
};
inline RawSub& RawSub::operator=(const CXMLDataPtr& s)
{
    IsLeaf = s.IsLeaf;
    Data = s.Data;
    if (Data) Data->RefCount++;
    return *this;
}
template <class T, int N> class HashCXStrElement {
public:
    class CKeyCXStrElementType {            // the entry (the real name, so its
    public:                                 // out-of-line dtor 0x0059d9c0 is one copy with 0x005a9630's)
        CXStr Key;
        RawSub Value;                     // the value, on its raw view: the dtor stores the vtable, then CALLS Free 0x005a9d90
        CKeyCXStrElementType() {            // 0x005ab8a0
            Key.rep = 0;
            Value.vtable = (void*)0x5eb244;   // ??_7CXMLDataPtr@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable
            Value.IsLeaf = 0;
            Value.Data = 0;
        }
        CKeyCXStrElementType& operator=(const CKeyCXStrElementType& other);   // 0x005ab6b0
    };
    bool Insert(const CXStr& key, T value);
    ArrayClass2<ArrayClass2<CKeyCXStrElementType> > Bins;
};
#pragma optimize("tw", on)

template<> bool HashCXStrElement<CXMLDataPtr, 16384>::Insert(const CXStr& key, CXMLDataPtr sub)   // 0x005aaf40
{
    CXStr* keyString = (CXStr*)&key;
    {
        int hashValue = 0;
        int charIndex = 0;
        while (true) {
            if (charIndex >= (keyString->rep ? *(int*)((char*)keyString->rep + 8) : 0)) break;
            char c = keyString->GetStringCharacterAtIndex(charIndex);   // 0x005ab0e0
            hashValue = hashValue * 16 + (int)c;
            unsigned int highBits = (unsigned int)hashValue & 0xf0000000;
            if (highBits != 0) {
                hashValue ^= highBits >> 24;
            }
            hashValue &= ~highBits;
            charIndex++;
        }
        int idx14 = hashValue & 0x3fff;
        ArrayClass2<CKeyCXStrElementType>* bucket = &Bins.Pages[idx14 >> Bins.PageShift][Bins.PageMask & idx14];
        CKeyCXStrElementType entry;
        entry.Key = *keyString;   // CXStr::operator=(const CXStr&) 0x00576140
        if (entry.Value.Data) {
            entry.Value.Data->RefCount--;
            if (entry.Value.Data->RefCount == 0) {
                if (entry.Value.Data) delete entry.Value.Data;
            }
        }
        entry.Value = sub;          // RawSub::operator=(const CXMLDataPtr&) -- binds a REFERENCE to the by-value param
        int cnt = bucket->Count;
        if (cnt >= 0) {
            bucket->Assure(cnt + 1);   // 0x005ab710
            if (bucket->Valid) {
                bucket->Count = cnt + 1;
            }
            if (bucket->Valid) {
                bucket->Pages[cnt >> bucket->PageShift][bucket->PageMask & cnt].operator=(entry);   // 0x005ab6b0
            }
        }
    }
    return true;
}
