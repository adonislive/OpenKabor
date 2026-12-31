// _PackFSData.h -- an open pack file: its name, the map of the files in it, and its neighbors in the list of open packs.
// Names: the DLL's own type records (_PackFSData, _PackFileKey, Share<>, SharedArray<>); field names are ours.
#ifndef PACKFSDATA_H
#define PACKFSDATA_H

#include <map>             // takes src\include\xtree: VC6's with the DLL's lock changes
#include "Share.h"
#include "SharedString.h"
#include "FilePath.h"

struct _PackFileKey {          // 12 bytes: a file in the pack; field names as in eqgfx
    unsigned long tag;         // +0x00  the CRC-32 of its name with the end byte
    unsigned long offset;      // +0x04  its place in the pack
    unsigned long size;        // +0x08  its unpacked size
};
typedef std::map<unsigned long, _PackFileKey> StdFileMap;   // the files in a pack, by the CRC-32 of their names

// The path of the pack file (name ours). Its default constructor calls SharedString's, 0x100120b0; its operator= is expanded and calls 0x1000a0a0.
// With SharedString itself as the type of name 0x10011a90 differs
struct PackName : public SharedString {
    PackName& operator=(const SharedString& src) { SharedString::operator=(src); return *this; }
};

struct _PackFSData {              // one open pack file, 0x14 bytes; field names as in eqgfx
    PackName name;                // +0x00
    Share<StdFileMap> files;      // +0x08
    Share<_PackFSData> next;      // +0x0c  the next pack in the list of open packs
    Share<_PackFSData> previous;  // +0x10
    _PackFSData() { files = Share<StdFileMap>(new StdFileMap); }   // expanded in 0x10011a90, which differs with files(new StdFileMap)
};

template<>
inline Share<StdFileMap>::SharedT::~SharedT()   // 0x10013620
{
    delete object;
}

template<>
inline Share<_PackFSData>::SharedT::~SharedT()   // 0x10013e80
{
    delete object;
}

template<class T>
inline Share<T>& Share<T>::operator=(Share<T> other)
{
    if (&other == this)
        return *this;
    if (shared)
        shared->decrementReferenceCount();
    shared = other.shared;
    if (other.shared)
        ++other.shared->refCount;
    return *this;
}

template<>
inline SharedArray<_PackFileKey>::SharedT::SharedT(_PackFileKey* aT, int len)   // 0x10013f70
    : array(aT), arrayLength(len)
{
}

template<>
inline SharedArray<_PackFileKey>::SharedT::~SharedT()   // 0x10013fb0
{
    delete[] array;
}

// The struct is the CRITICAL_SECTION of <windows.h>, which this header needs for nothing else
struct _RTL_CRITICAL_SECTION;
extern struct _RTL_CRITICAL_SECTION _packfsCS;   // 0x1005e210  the critical section of the pack files (PackFS_vars.cpp)
extern char _initCS;                             // 0x10057af4  1 until PackFS::PackFS has run (PackFS_data2.cpp)

#endif
