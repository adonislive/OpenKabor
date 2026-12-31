
// 0x00567bd0 SharedPointer_updateSharedPointer
// Force redundant null check via method call with `if (this)` inside

#pragma optimize("t", on)   // (placement): moved above SP_item / SP_t, so the parameter's dtor copy is made under "t" (Release expanded) as the binary's 0x00567c90, which the original's unwind calls
struct SP_item {
    virtual void destroy(int) = 0;
    int refCount;
    void Release() {
        if (--refCount == 0) {
            if (this) destroy(1);
        }
    }
};

struct SP_t {
    SP_item* ptr;
    ~SP_t() { if (ptr) ptr->Release(); }   // (placement): through Release (its "if (this)"), as the binary's 0x00567c90 and 0x00565510's SP
};

struct SP_upd_t {
    SP_item* ptr;
    SP_upd_t* updateSharedPointer(SP_t src);   // 0x00567bd0
};

SP_upd_t* SP_upd_t::updateSharedPointer(SP_t src) {   // 0x00567bd0
    if ((SP_upd_t*)&src == this) {
        return this;
    }
    if (ptr) ptr->Release();
    SP_item* p = src.ptr;
    ptr = p;
    if (p) ++p->refCount;
    return this;
}
#pragma optimize("", on)
