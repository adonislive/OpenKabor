// The same code as eqgame 0x00564f60 (functions/PackFS/0x00564f60_PackFS_addFileSystem.cpp).
// 0x100825d0 PackFS::addFileSystem: reads the list of files of a pack into a map, and puts the pack into _pfsMap and in front of _pfsList; 1,
// or 0 when it is there already, cannot be opened or read, or has no files. A file without the mark "PFS ", or of another version than
// 0x20000, ends the program (__verify 0x10085580). The pack is closed again: each file opened in it gets a handle of its own.
// The DLL's own mistake: whether the first three numbers and the count could be read is not tested, so a pack that ends in front of one is
// judged by what stood on the stack.
#include <io.h>   // _close, _lseek, _open, _read (the real C runtime header)

// The original's paths of this source file and of share.h, as the checks hand them on.
#define PACKFS_CPP "C:\\eq\\FFCREATE2\\ff\\packfs.cpp"   // 0x100f9a8c
#define SHARE_H_PATH "C:\\eq\\FFCREATE2\\ff\\share.h"   // 0x100f9a50

// This file's view of ShareBase.h, the same layout and members. The 60 reads in decrementReferenceCount give no code: they only make it so
// large that the compiler calls it (0x1002a3d0) where the DLL calls it, and still expands it in the destructors 0x10085270 and 0x10082b30. With 34
// of them or fewer this function comes out otherwise, with 120 the two destructors.
#define SHAREBASE_H
#define READ_10(n) ((char*)this)[n] + ((char*)this)[n + 1] + ((char*)this)[n + 2] + ((char*)this)[n + 3] + ((char*)this)[n + 4] + \
    ((char*)this)[n + 5] + ((char*)this)[n + 6] + ((char*)this)[n + 7] + ((char*)this)[n + 8] + ((char*)this)[n + 9]
class ShareBase {
public:
    ShareBase() : refCount(0) {}
    virtual ~ShareBase() = 0;
    void decrementReferenceCount()
    {
        (void)(READ_10(0) + READ_10(10) + READ_10(20) + READ_10(30) + READ_10(40) + READ_10(50));
        if (--refCount == 0) delete this;
    }
    int refCount;
};
#include "_PackFSData.h"
#include "FileMap.h"
#include "FilePath.h"
#include "PackFS.h"

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);   // 0x100c70e0
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);   // 0x100c70e4
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char*);   // 0x100c7134
extern int _fourCC;   // 0x10a4fab0
extern "C" CRITICAL_SECTION _packfsCS;   // 0x10a4fa88

// These have files of their own, and the DLL's place for them is behind this function: so the compiler is kept from writing out copies here.
extern template class Share<StdFileMap>;   // its constructor, 0x100848a0
template<> Share<_PackFSData>::SharedT* __cdecl validateNonNullPointer(Share<_PackFSData>::SharedT*, const char*, int);   // 0x10085250
template<> SharedArray<_PackFileKey>::SharedT* __cdecl validateNonNullPointer(SharedArray<_PackFileKey>::SharedT*, const char*, int);

// Share.h's copy constructor, but the pointer is read from `other` each time: with the other spelling one instruction of the function is
// not the DLL's (0x100829f4). The copy that the compiler writes out of it is not used: the linker takes the one from 0x1002a6f0's file.
template<>
inline Share<_PackFSData>::Share(const Share<_PackFSData>& other) : shared(other.shared)
{
    if (other.shared)
        ++other.shared->refCount;
}

struct KeyCompare { };   // the library's less and allocator for the map: nothing is in them
struct Allocator { };

inline _PackFSData::_PackFSData()
{
    _FileMap* fileMap = new _FileMap((char*)&(const KeyCompare&)KeyCompare(), (char*)&(const Allocator&)Allocator());   // 0x10083430
    files = Share<StdFileMap>((StdFileMap*)validateNonNullPointer(fileMap, "new _FileMap",   // 0x10085100, 0x100848a0; 0x10085250; 0x100f9a7c
                                                                  pushVerifyStack(PACKFS_CPP, 0x69)));   // 0x1002a550
}

struct PackFSMapPair {   // what goes into _pfsMap, the library's std::pair<const unsigned long, Share<_PackFSData> >; our name
    unsigned int key;
    Share<_PackFSData> value;
    PackFSMapPair(unsigned int k, const Share<_PackFSData>& v);
};   // its destructor is 0x10082b30
// Depth 1: the copy constructor of Share is called (0x1002a6f0), not expanded.
#pragma inline_depth(1)
inline PackFSMapPair::PackFSMapPair(unsigned int k, const Share<_PackFSData>& v) : key(k), value(v) { }
#pragma inline_depth()

struct iterator {   // in the library each map has an iterator of its own
    PackFSMapNode* _Ptr;
    iterator() {}
    iterator(const iterator& other) { _Ptr = other._Ptr; }
};
struct ResultPair { PackFSMapNode* first; bool second; };   // the node, and whether the pair put in is new

// the library's operator[] of the map: the value of the key, which it puts in, with a value that is not set yet, when it is not there
static inline _PackFileKey& valueOf(_FileMap* map, const unsigned int& key)
{
    FileMapNode* node = (FileMapNode*)map->insert(FileMapPair(key, _PackFileKey())).first;   // 0x10083cd0
    return node->value;
}

static inline const char* textOf(const SharedString& string)   // its characters, 0 when there are none
{
    return string.m_pfs.getStringLength() > 0 ? &string.m_pfs[0] : 0;   // 0x1002abd0
}

char PackFS::addFileSystem(FilePath path)   // 0x100825d0
{
    EnterCriticalSection(&_packfsCS);   // 0x10a4fa88
    char result = 0;
    path._updateTag();   // 0x10082d10

    PackFSMapNode* found;
    {
        unsigned int key = path.tag;
        found = _pfsMap.find(&key)._Ptr;   // 0x10a4faa0; 0x10083c80
    }

    if (_pfsMap.header == found) {   // 0x10a4faa4
        _PackFSData* fs = new _PackFSData();
        fs = validateNonNullPointer(fs, "new _PackFSData", pushVerifyStack(PACKFS_CPP, 0xdd));   // 0x100f9a6c

        Share<_PackFSData> fsPtr(fs);   // 0x100852e0

        const char* name = textOf(path);
        int file = _open(name, 0x8000);   // 0x8000: _O_BINARY
        if (file != -1) {
            int listOffset, signature, version;   // where the list of files is, the mark, the version
            _read(file, &listOffset, 4);
            _read(file, &signature, 4);
            _read(file, &version, 4);

            pushVerifyStack(PACKFS_CPP, 0xea);
            __verify(_fourCC == signature, "Error - %s is not a PFS file", textOf(path));   // 0x10a4fab0; 0x10085580; 0x100f9a30

            pushVerifyStack(PACKFS_CPP, 0xee);
            __verify(version == 0x20000, "Error - Invalid version for %s", textOf(path));   // 0x10085580; 0x100f9a10

            _lseek(file, listOffset, 0);   // 0: from the start
            int count;
            _read(file, &count, 4);

            if (listOffset != 0 && count != 0) {
                SharedArray<_PackFileKey> fileKeys(count);   // 0x10085410
                int total = count * sizeof(_PackFileKey);
                if (_read(file, &fileKeys[0], total) == total) {
                    for (int i = count - 1; i >= 0; i--) {
                        valueOf((_FileMap*)fsPtr->files.operator->(), fileKeys[i].tag) = fileKeys[i];
                    }

                    fsPtr->name = path;   // 0x1002a850

                    if (_pfsList.shared != 0) {   // 0x10a4fab4
                        fsPtr->next = _pfsList;   // 0x100851a0; 0x100851b0
                        _pfsList->previous = fsPtr;
                    }
                    _pfsList = fsPtr;

                    path._updateTag();   // 0x10082d10
                    {
                        PackFSMapPair pair(path.tag, fsPtr);
                        _pfsMap.insert(&pair.key);   // 0x10083500
                    }
                    result = 1;
                }
            }
            _close(file);
        }
    } else {
        OutputDebugStringA(" - File system already in list, skipped.\n");   // 0x100f99e4
    }

    LeaveCriticalSection(&_packfsCS);   // 0x10a4fa88
    return result;
}
