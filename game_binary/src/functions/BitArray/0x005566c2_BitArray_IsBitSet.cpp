
struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
// 0x005566c2 BitArray_IsBitSet
// member function, 1 stack param (RET 4)
// Gets element at bitIndex >> 5, then checks bit (bitIndex & 0x1f)
// Returns (element & (1 << (bitIndex & 0x1f))) != 0
// NEG/SBB/NEG pattern for bool-to-int
// =====================================================

struct BitArr_ibs {
    int IsBitSet(unsigned int bitIndex);   // 0x005566c2
};

int BitArr_ibs::IsBitSet(unsigned int bitIndex)   // 0x005566c2
{
    int element = ((BitArray_get_t*)this)->getBitArrayElement(bitIndex >> 5); // 0x00556446
    return (element & (1 << (bitIndex & 0x1f))) != 0;
}
