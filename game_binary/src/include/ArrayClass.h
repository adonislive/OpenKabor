// ArrayClass.h -- shared class template header (source; moved out of
// CListWnd.h, which used it first).
// The attested template ArrayClass<T> (EQMac: ArrayClass<SListWndLine>::Assure / AssureExact; PPC: Add, SetElementIdx,
// operator[] const, operator=, and the dtors of ArrayClass<CXStr>, <CUITextureInfo*>, <CButtonDrawTemplate*>,
// <CScrollbarTemplate*>, <CSliderDrawTemplate*>, <CXWndDrawTemplate*>, <CTextureAnimation*>, <CTAFrameDraw*>,
// <CScreenPieceTemplate*> -- CSidlManager's members -- and others). 16 bytes: the elements +0x00, the count +0x04, the
// allocated count +0x08, valid +0x0C (the ctor sets 1). The ctor and dtor are inline (their callers inline them).
// The field names are CListWnd.h's (placeholders; a rename waits until later).
#ifndef ARRAYCLASS_H
#define ARRAYCLASS_H

template <class T> class ArrayClass {
public:
    T* data;                                                    // +0x00 the elements
    int count;                                                  // +0x04
    int alloc;                                                  // +0x08
    char flag;                                                  // +0x0C valid
    ArrayClass() { data = 0; count = 0; alloc = 0; flag = 1; }
    ~ArrayClass() {
        if (data)
            delete[] data;
        data = 0;
        alloc = 0;
        count = 0;
    }
    T& operator[](int index) const                              // (PPC) inline: past the ends, the first element
    {
        if (index >= count || index < 0 || data == 0)
            return *data;
        return data[index];
    }
    int GetCount() { return count; }                            // the count as a call (the window-array users: its own load is the code they have)
    void Add(T value)                                           // (PPC) inline: grows to (count + 1) * 2 + 8 elements (the 4-byte pointer arrays)
    {
        int oldCount = count;
        if (oldCount >= 0) {
            int newSize = oldCount + 1;
            if (newSize != 0 && (newSize > alloc || data == 0)) {
                T* newBuffer = (T*)::operator new(newSize * 8 + 0x20);
                if (newBuffer != 0) {
                    if (data != 0) {
                        int copyIndex = 0;
                        if (count > 0) {
                            do {
                                copyIndex++;
                                newBuffer[copyIndex - 1] = data[copyIndex - 1];
                            } while (copyIndex < count);
                        }
                    }
                    ::operator delete(data);
                    data = newBuffer;
                    alloc = newSize * 2 + 8;
                } else {
                    ::operator delete(data);
                    data = 0;
                    alloc = 0;
                    flag = 0;
                }
            }
            if (data != 0)
                count = newSize;
            if (data != 0)
                data[oldCount] = value;
        }
    }
    void Assure(int count);                                     // (Mac / PPC) one specialization per element type
    void AssureExact(int count);                                // (Mac / PPC)
    ArrayClass& operator=(const ArrayClass& src);               // (PPC) out of line: ArrayClass<STextureAnimationFrame>'s is 0x00404100
    void Reset();                                               // the dtor's body as a member (frees, zeroes data / alloc / count), named as ArrayClass2's Reset (Mac) -- no source names it for ArrayClass; ArrayClass<STextureAnimationFrame>'s is 0x0040422e
};

#endif // ARRAYCLASS_H
