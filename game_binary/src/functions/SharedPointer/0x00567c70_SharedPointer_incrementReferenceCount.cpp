#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00567c70 SharedPointer_incrementReferenceCount
struct SharedPtr_inc_t {
    int ptr;
    SharedPtr_inc_t(int* src);
};
SharedPtr_inc_t::SharedPtr_inc_t(int* src) {
    int p = *src;
    ptr = p;
    if (p) {
        ((int*)p)[1]++;
    }
}
