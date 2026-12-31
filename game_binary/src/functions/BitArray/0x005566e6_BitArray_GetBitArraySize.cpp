struct BitArr_ibs { int IsBitSet(unsigned int bitIndex); };   // 0x005566c2; definer's declaration (?IsBitSet@BitArr_ibs@@QAEHI@Z)
// 0x005566e6 BitArray_GetBitArraySize
// `int dummy = 1; currentBitIndex = testBitIndex + (dummy - 1)` breaks
// the compiler's `a=b; if(a==0)` -> `if(b==0); a=b` CSE reordering. The ADD-with-computed-zero
// forces the MOV to appear before the TEST in emission order.

struct stub_005566e6 {
    char pad_000[0x8];
    int field_008;
    int IsBitSet(int bitIndex);   // 0x005566c2
    int GetBitArraySize();   // 0x005566e6
};

int stub_005566e6::GetBitArraySize()   // 0x005566e6
{
    int currentBitIndex;
    int testBitIndex = this->field_008 << 5;
    int dummy = 1;
    do {
        currentBitIndex = testBitIndex + (dummy - 1);
        if (currentBitIndex == 0) goto done;
        testBitIndex = currentBitIndex - 1;
    } while (((BitArr_ibs*)(this))->IsBitSet(testBitIndex) == 0);   // 0x005566c2
done:
    return currentBitIndex;
}
