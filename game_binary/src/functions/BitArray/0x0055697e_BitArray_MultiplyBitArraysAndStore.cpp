struct stub_005566e6 { int GetBitArraySize(); };   // 0x005566e6; definer's declaration (?GetBitArraySize@stub_005566e6@@QAEHXZ)
// 0x0055697e BitArray_MultiplyBitArraysAndStore

struct BitArr_m {
    int GetBitArraySize();   // 0x005566e6
    void multiplyBitArrays(BitArr_m* first, BitArr_m* second, unsigned totalSize);   // 0x00556529 (definer's signature)
    void MultiplyBitArraysAndStore(BitArr_m* first, BitArr_m* second);   // 0x0055697e
};

void BitArr_m::MultiplyBitArraysAndStore(BitArr_m* first, BitArr_m* second)   // 0x0055697e
{
    this->multiplyBitArrays(first, second, ((stub_005566e6*)(first))->GetBitArraySize() + ((stub_005566e6*)(second))->GetBitArraySize());   // 0x00556529; 0x005566e6
}
