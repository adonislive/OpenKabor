#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00565790 decrementReferenceCount
struct RefObj_565790 {
    virtual void destroy(int) = 0;
    int refCount;
    __forceinline void Release() {
        int rc = refCount;
        rc--;
        refCount = rc;
        if (rc == 0) {
            if (this) destroy(1);
        }
    }
};
struct Holder_565790 {
    char pad[0x2018];
    RefObj_565790* ptr;
    void decrementReferenceCount();   // 0x00565790
};
void Holder_565790::decrementReferenceCount() {   // 0x00565790
    if (ptr) ptr->Release();
}
