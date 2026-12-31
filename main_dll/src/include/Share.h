// Share.h -- Share<T> and its reference-counted holder SharedT. The same code as eqgfx's and eqgame's Share.h. Theirs also check
// what new returns; nothing of that is in this DLL.
// Names: the DLL's own type records. One file per member body.
#ifndef SHARE_H
#define SHARE_H

#include "ShareBase.h"

namespace std {
template<class _Ty> struct less;
template<class _Ty> class allocator;
template<class _K, class _Ty, class _Pr, class _A> class map;
}
struct _PackFileKey;
struct _PackFSData;

template<class T> class Share {
public:
    struct SharedT : public ShareBase {   // vtable 0x100514c8 (T = std::map<unsigned long, _PackFileKey, ...>), 0x100514d0 (T = _PackFSData)
        SharedT(T* pNewT) : object(pNewT) {}   // 0x10013e40 (T = _PackFSData)
        virtual ~SharedT();               // 0x10013620 (T = std::map<...>), 0x10013e80 (T = _PackFSData)
        T* object;                        // +0x08  the shared object
    };
    Share() : shared(0) {}
    Share(T* pNewT) : shared(0)           // 0x100135b0 (T = std::map<...>)
    {
        if (pNewT) {
            shared = new SharedT(pNewT);
            ++shared->refCount;
        }
    }
    Share(const Share& other) : shared(other.shared) { if (shared) ++shared->refCount; }
    ~Share() { if (shared) shared->decrementReferenceCount(); }   // 0x1000aa60 (T = _PackFSData)
    Share& operator=(Share other);        // 0x10013c80 (T = std::map<...>), 0x10013d30 (T = _PackFSData)
    T* operator->() const { return shared->object; }   // 0x10013d20 (T = _PackFSData)
    SharedT* shared;                      // +0x00
};

#endif
