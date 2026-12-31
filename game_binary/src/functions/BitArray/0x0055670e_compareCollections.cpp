
// 0x0055670e compareCollections
// member function, 1 stack param, unsigned compare throughout


struct BitArr {
    char pad[0x8];
    unsigned int count;

    int compareCollections(BitArr* other);   // 0x0055670e
};

struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
int BitArr::compareCollections(BitArr* other)   // 0x0055670e
{
    if (this->count > other->count) return 1;
    if (this->count < other->count) return -1;
    unsigned int n = this->count;
    while (n != 0) {
        --n;
        if ((unsigned)((BitArray_get_t*)this)->getBitArrayElement(n) > (unsigned)((BitArray_get_t*)(other))->getBitArrayElement(n)) return 1; // 0x00556446
        if ((unsigned)((BitArray_get_t*)this)->getBitArrayElement(n) < (unsigned)((BitArray_get_t*)(other))->getBitArrayElement(n)) return -1; // 0x00556446
    }
    return 0;
}
