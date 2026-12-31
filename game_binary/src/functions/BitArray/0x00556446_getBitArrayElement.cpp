
// 0x00556446 getBitArrayElement
struct BitArray_get_t {
    int* data;
    int pad;
    int maxIndex;
    int getBitArrayElement(unsigned int);
};

int BitArray_get_t::getBitArrayElement(unsigned int idx) {
    if (idx >= (unsigned int)maxIndex)
        return 0;
    return data[idx];
}
