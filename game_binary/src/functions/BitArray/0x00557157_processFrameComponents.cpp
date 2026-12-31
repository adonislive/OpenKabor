// 0x00557157 processFrameComponents
// Class inherits Creator + 5 Creator members + field30
// Body: assign obj10 = *p1, base = Creator(1, 0), loop merge, two NRVO chains

struct Creator {   // the ref-counted value class (BitArray family)
    int field_0;
    int field_4;
    Creator(int initFlag, int initParam);    // 0x00556b47
    Creator(const Creator& src);             // 0x00556b7c
    ~Creator();                              // 0x00556bf1
    Creator& operator=(Creator src);         // 0x00556b92
    Creator* mergeCollections(Creator* other);   // 0x00556c15 mergeCollections
};

Creator operator|(const Creator& src, const Creator& merge);       // 0x00556d46
Creator modInverse(const Creator& a, const Creator& b);         // 0x00556f16 processFrameOperations

struct SomeObj;
int __cdecl hasMoreObjects(SomeObj* objectType, int* objectIterator);   // definer's C++ declaration; 0x004b4c10

struct Container_CORR : Creator {   // the class whose ctor this is and whose dtor is 0x0055747e (??1Container_CORR)
    Creator obj8;
    Creator obj10;
    Creator obj18;
    Creator obj20;
    Creator obj28;
    int field30;

    Container_CORR(Creator* p1);
};

// 0x00557157 processFrameComponents (Thing constructor)
// 0x00557157
Container_CORR::Container_CORR(Creator* p1)
    : Creator(0, 0), obj8(0, 0), obj10(0, 0), obj18(0, 0), obj20(0, 0), obj28(0, 0)
{
    obj10 = *p1;
    field30 = 0;
    *(Creator*)this = Creator(1, 0);

    while (hasMoreObjects((SomeObj*)(this), (int*)(p1))) {   // 0x004b4c10
        this->mergeCollections(this);   // 0x00556c15
        field30++;
    }

    obj8 = modInverse(*this | obj10, obj10);   // 0x00556d46, 0x00556f16
    obj18 = *this | modInverse(obj10, *this);   // 0x00556f16, 0x00556d46
}
