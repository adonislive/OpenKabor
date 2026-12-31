// 0x00556529 BitArray_multiplyBitArrays
// The shape: a block split after both `carry += th`, (rightWord >> 16) inline at p3 / p4, the shift pair written as
// `th = t; t <<= 16; th >>= 16;`, `data[j] = acc` after the final carry statement, and the inner loop's preheader as
// c2 makes it: `for (j = leftWordIndex; j < endWordIndex; j++)` with the ripple on j.

struct BitArr_m {
    int* data;        // +0
    int field_4;      // +4
    unsigned size;    // +8

    void resizeBitArray(unsigned newSize);   // 0x0055647b
    void multiplyBitArrays(BitArr_m* leftArray, BitArr_m* rightArray, unsigned resultBitLength);   // 0x00556529
};

struct BitArr_5564 { void resizeBitArray(unsigned int newCapacity); };   // 0x0055647b; definer's declaration (?resizeBitArray@BitArr_5564@@QAEXI@Z)
void BitArr_m::multiplyBitArrays(BitArr_m* leftArray, BitArr_m* rightArray, unsigned resultBitLength)   // 0x00556529
{
    unsigned resultWordCount = (resultBitLength + 0x1f) >> 5;
    ((BitArr_5564*)this)->resizeBitArray(resultWordCount);   // 0x0055647b

    unsigned leftWordIndex = 0;
    while (leftWordIndex < resultWordCount) {
        data[leftWordIndex] = 0;
        leftWordIndex++;
    }

    unsigned leftWordCount = leftArray->size;
    if (leftWordCount > resultWordCount) leftWordCount = resultWordCount;

    leftWordIndex = 0;
    if (leftWordCount > 0) {
        do {
            unsigned leftWord = (unsigned)leftArray->data[leftWordIndex];
            unsigned carry = 0;
            unsigned endWordIndex = leftWordIndex + rightArray->size;
            if (endWordIndex > resultWordCount) endWordIndex = resultWordCount;

            if (leftWordIndex < endWordIndex) {
                unsigned j;
                for (j = leftWordIndex; j < endWordIndex; j++) {
                    unsigned rightWord = (unsigned)rightArray->data[j - leftWordIndex];
                    unsigned acc = (unsigned)data[j] + carry;
                    carry = (acc < carry);

                    unsigned t = (leftWord & 0xffff) * (rightWord & 0xffff);
                    unsigned rightLo = rightWord & 0xffff;
                    acc += t;
                    carry += (acc < t);

                    t = (leftWord >> 16) * rightLo;
                    unsigned th = t;
                    t <<= 16;
                    th >>= 16;
                    acc += t;
                    carry += th; if (0) carry = 1; carry += (acc < t);

                    t = (rightWord >> 16) * (leftWord & 0xffff);
                    th = t;
                    t <<= 16;
                    th >>= 16;
                    acc += t;
                    carry += th; if (0) carry = 1;

                    carry = (rightWord >> 16) * (leftWord >> 16) + carry + (acc < t);
                    data[j] = (int)acc;
                }

                unsigned c = carry;
                while (c != 0 && j < resultWordCount) {
                    data[j] += c;
                    c = (unsigned)data[j] < c;
                    j++;
                }
            }
            leftWordIndex++;
        } while (leftWordIndex < leftWordCount);
    }

    if ((resultBitLength & 0x1f) != 0) {
        unsigned* lastWordPtr = (unsigned*)((char*)data - 4 + resultWordCount * 4);
        *lastWordPtr = *lastWordPtr & ((1U << (resultBitLength & 0x1f)) - 1);
    }

    if (resultWordCount != 0) {
        int* wordPtr = (int*)((char*)data - 4 + resultWordCount * 4);
        do {
            if (*wordPtr != 0) break;
            resultWordCount--;
            wordPtr--;
        } while (resultWordCount != 0);
    }

    size = resultWordCount;
}
