
// 0x0055647b resizeBitArray


struct BitArr_5564 {
    int* data;
    unsigned int capacity;
    unsigned int count;
    void resizeBitArray(unsigned int newCapacity);   // 0x0055647b
};

void BitArr_5564::resizeBitArray(unsigned int newCapacity)   // 0x0055647b
{
    if (newCapacity > capacity) {
        int* newBuf = (int*)::operator new(newCapacity * 4);  // 0x005c675d
        unsigned int i = 0;
        if (count > 0) {
            do {
                newBuf[i] = data[i];
                i++;
            } while (i < count);
        }
        ::operator delete((void*)data);  // 0x005c63b3
        data = newBuf;
        capacity = newCapacity;
    }
}
