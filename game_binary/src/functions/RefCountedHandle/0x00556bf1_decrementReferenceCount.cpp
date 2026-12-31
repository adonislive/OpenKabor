
// 0x00556bf1 decrementReferenceCount

struct Collection {   // definer's declaration (?cleanupRefCountedObject@Collection@@QAEXXZ, 0x00556a8f)
    void cleanupRefCountedObject();   // 0x00556a8f
};
struct RefCountedObj_556bf1 {
    int field_0;
    int field_4;
    int field_8;
    int refCount;
};

struct Creator {   // the ref-counted value class (BitArray family; its ctor 0x00556b47); 0x00556bf1
    RefCountedObj_556bf1* ptr;
    ~Creator();   // 0x00556bf1 decrementReferenceCount
};

// 0x00556bf1
Creator::~Creator() {   // the dtor (0x00556bf1)
    RefCountedObj_556bf1* p = ptr;
    if (p->refCount) {
        p->refCount--;
        return;
    }
    if (p) {
        ((Collection*)p)->cleanupRefCountedObject();   // 0x00556a8f (a member now)
        ::operator delete(p);  // 0x005c63b3
    }
}
