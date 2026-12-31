struct Ref_4d56cf { void decrementReferenceCount(); };   // 0x004d56cf; definer's declaration (?decrementReferenceCount@Ref_4d56cf@@QAEXXZ)

// 0x004d6ac6 incrementReferenceCount
// Not EqMobileEmitter's: the reference-counted holder's assignment (SharedString / FilePath / PackFS call it; 0x004d56cf
// releases the old object). The views below are that holder's, on purpose.

struct RefObj_4d6ac6 {
    int _vtable;   // offset 0
    int refCount;  // offset 4
    void decrementReferenceCount();  // 0x004d56cf; decrementReferenceCount
};

struct SmartPtrArg_4d6ac6 {
    RefObj_4d6ac6* ptr;
    ~SmartPtrArg_4d6ac6() {
        if (ptr) {
            ((Ref_4d56cf*)(ptr))->decrementReferenceCount();   // 0x004d56cf
        }
    }
};

struct Holder_4d6ac6 {
    RefObj_4d6ac6* ptr;
    Holder_4d6ac6* assignReference(SmartPtrArg_4d6ac6 source);   // 0x004d6ac6
};

Holder_4d6ac6* Holder_4d6ac6::assignReference(SmartPtrArg_4d6ac6 source)   // 0x004d6ac6
{
    if (&source == (SmartPtrArg_4d6ac6*)this) {
        return this;
    }
    if (ptr) {
        ((Ref_4d56cf*)(ptr))->decrementReferenceCount();   // 0x004d56cf
    }
    ptr = source.ptr;
    if (source.ptr) {
        source.ptr->refCount++;
    }
    return this;
}
