// Share.h -- Share<T> and its reference-counted holder SharedT. The same code as eqgame's Share.h.
// Names: the DLL's own type records (0x100f9b50 for the map, 0x100f9bc0 for _PackFSData). One file per member body.
#ifndef SHARE_H
#define SHARE_H

#include "ShareBase.h"
#include "Verify.h"

// The original's path of this file and SharedArray.h, as the checks hand it on. It is another one in the pack files' own source file.
#ifndef SHARE_H_PATH
#define SHARE_H_PATH "..\\ffcreate2\\ff\\share.h"
#endif

namespace std {
template<class _Ty> struct less;
template<class _Ty> class allocator;
template<class _K, class _Ty, class _Pr, class _A> class map;
}
struct _PackFileKey;
struct _PackFSData;

// The map of the files in a pack, as the DLL's type record spells it. Its code is in the class _FileMap, FileMap.h.
typedef std::map<unsigned long, _PackFileKey, std::less<unsigned long>, std::allocator<_PackFileKey> > StdFileMap;

template<class T> class Share {
public:
    // vtable 0x100c780c (T = std::map<unsigned long, _PackFileKey, ...>), 0x100c7814 (T = _PackFSData), 0x100c740c (T = PackFile)
    struct SharedT : public ShareBase {
        SharedT(T* pNewT);                // 0x100852e0 (T = _PackFSData)
        virtual ~SharedT();               // 0x10084950 (T = std::map<...>), 0x10085320 (T = _PackFSData), 0x1002a670 (T = PackFile)
        T* object;                        // +0x08  the shared object
    };
    Share() : shared(0) {}
    Share(T* pNewT);                      // 0x100848a0 (T = std::map<...>)
    Share(const Share& other) : shared(other.shared) { if (shared) ++shared->refCount; }   // the same code as SharedArray's 0x1002a6f0
    ~Share() { if (shared) shared->decrementReferenceCount(); }   // 0x10085270 (T = _PackFSData)
    Share& operator=(Share other);        // 0x1002a7b0 (T = PackFile), 0x10085100 (T = std::map<...>), 0x100851b0 (T = _PackFSData)
    T* operator->() const { return shared->object; }   // 0x100851a0 (T = _PackFSData)
    SharedT* shared;                      // +0x00
};

// Makes the holder that counts the users, with one user; NULL stays NULL. The body stands outside the class, so that a file can keep the
// compiler from writing out a copy of its own (PackFS::addFileSystem 0x100825d0).
template<class T>
Share<T>::Share(T* pNewT) : shared(0)
{
    if (pNewT) {
        SharedT* holder = new SharedT(pNewT);
        shared = validateNonNullPointer(holder, "new SharedT( pNewT )", pushVerifyStack(SHARE_H_PATH, 258));
        ++shared->refCount;
    }
}

#endif
