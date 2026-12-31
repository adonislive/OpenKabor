// 0x00556a8f jmp thunk -> the Collection dtor 0x0055646d (was the C name _g_0x00556a8f with a member-pointer union)
struct Collection {   // the collection class: ctor 0x0055696e, dtor 0x0055646d (??1Collection@@QAE@XZ)
    ~Collection();
    void cleanupRefCountedObject();   // 0x00556a8f; this thunk
};
void Collection::cleanupRefCountedObject() {   // 0x00556a8f
    this->~Collection();   // 0x0055646d: the tail call, ECX passed through
}
