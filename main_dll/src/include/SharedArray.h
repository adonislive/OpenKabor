// SharedArray.h -- SharedArray<T>, the reference-counted array, and its holder SharedT.
// Names: the DLL's own type records. The same class as eqgfx's and eqgame's, without their checks. The original is
// ..\ffcreate2\ff\share.h: eqgame and eqgfx have that text, this DLL does not.
#ifndef SHAREDARRAY_H
#define SHAREDARRAY_H

#include "ShareBase.h"

struct _PackFileKey;

template<class T> class SharedArray {
public:
    struct SharedT : public ShareBase {   // vtable 0x100514d8 (T = _PackFileKey), 0x10050364 (T = char)
        SharedT(T* aT, int len);          // 0x10013f70 (T = _PackFileKey), 0x1000ab30 (T = char)
        virtual ~SharedT();               // 0x10013fb0 (T = _PackFileKey), 0x1000a960 (T = char)
        unsigned int length() const { return arrayLength; }
        T* array;                         // +0x08  the array
        int arrayLength;                  // +0x0c  its length
    };
    SharedArray(unsigned int len) : shared(0)   // 0x1000a9f0 (T = char)
    {
        if (len) {
            T* aT = new T[len];
            SharedT* holder = new SharedT(aT, len);   // without this variable the clean-up code of 0x100120b0 differs
            shared = holder;
            ++shared->refCount;
        }
    }
    SharedArray(const SharedArray& other) : shared(other.shared) { if (shared) ++shared->refCount; }   // 0x10013590 (T = char)
    ~SharedArray() { if (shared != 0) shared->decrementReferenceCount(); }   // without "!= 0" 0x10009080, 0x1000a0d0 and 0x100235c0 differ
    SharedArray& operator=(SharedArray other);   // 0x1000aa80 (T = char)
    T& operator[](int i) const { return shared->array[i]; }
    unsigned int getStringLength() const;   // 0x1000ab20 (T = char)  the array's length; expanded only where a file defines it inline
    SharedT* shared;                      // +0x00
};

#endif
