// SharedArray.h -- SharedArray<T>, the reference-counted array, and its holder SharedT.
// Names: the DLL's own type records (0x100f9bf0 for _PackFileKey, 0x100f9ac8 for char). SharedT is the same code as
// eqgame's SharedArray.h. The original is ..\ffcreate2\ff\share.h (the DLL's string 0x100db408), and the line numbers
// 432 and 434 below are that file's. How the members are written decides which of them the compiler expands in FilePath::FilePath
// 0x1002a8a0.
#ifndef SHAREDARRAY_H
#define SHAREDARRAY_H

#include "ShareBase.h"
#include "Verify.h"

// As in Share.h: the original's path of this file, as the checks hand it on.
#ifndef SHARE_H_PATH
#define SHARE_H_PATH "..\\ffcreate2\\ff\\share.h"
#endif

struct _PackFileKey;

template<class T> class SharedArray {
public:
    struct SharedT : public ShareBase {   // vtable 0x100c781c (T = _PackFileKey), 0x100c77f4 (T = char)
        SharedT(T* aT, int len);          // 0x10085410 (T = _PackFileKey), 0x1002abe0 (T = char)
        virtual ~SharedT();               // 0x10085450 (T = _PackFileKey), 0x1002a5c0 (T = char)
        unsigned int length() const { return arrayLength; }
        T*  array;                        // +0x08  the array
        int arrayLength;                  // +0x0c  its length
    };
    SharedArray(unsigned int len) : shared(0)   // 0x1002aaf0 (T = char)
    {
        if (len) {
            T* aT = new T[len];
            aT = validateNonNullPointer(aT, "new T[ len ]", pushVerifyStack(SHARE_H_PATH, 432));
            SharedT* holder = new SharedT(aT, len);
            shared = validateNonNullPointer(holder, "new SharedT( aT, len )", pushVerifyStack(SHARE_H_PATH, 434));
            ++shared->refCount;
        }
    }
    SharedArray(const SharedArray& other) : shared(other.shared) { if (shared) ++shared->refCount; }   // 0x1002a6f0 (T = char)
    ~SharedArray() { if (shared) shared->decrementReferenceCount(); }   // the same code as ~Share 0x10085270
    SharedArray& operator=(SharedArray other);   // 0x1002a710 (T = char)
    T& operator[](int i) const { return shared->array[i]; }
    unsigned int getStringLength() const  // 0x1002abd0 (T = char)  the array's length
    {
        SharedT* holder = shared;
        unsigned int length;
        if (holder != 0) {
            length = holder->length();
        } else {
            length = 0;
        }
        return length;
    }
    SharedT* shared;                      // +0x00
};

#endif
