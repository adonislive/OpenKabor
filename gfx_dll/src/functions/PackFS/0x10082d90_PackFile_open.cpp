// COMPILE_FLAGS: /O2 /GR
// 0x10082d90 PackFile::open: opens a file inside a pack that PackFS::addFileSystem has read; true when it could.
// Whether the pack itself could be opened again is not tested, and when the first block cannot be read that handle stays open: the
// DLL's own mistakes.
// Written after eqgame's CreatePackFileSystem (0x005658f0), which does the same for the first pack that has the file.
#include <string.h>   // strlen, strcpy (the real C runtime header)
#include <io.h>   // _open, _lseek (the real C runtime header)
#include "Verify.h"
#include "_PackFileData.h"
#include "_PackFSData.h"
#include "FileMap.h"
#include "FilePath.h"
#include "PackFile.h"

// SharedString(const char*), 0x1002a410: most likely inline in the original's header, which gave this file a copy of its own. The linker
// kept the other copy, but this file's vtable of SharedArray<char>::SharedT (0x100c77f4): the one with a type record (0x100f9ac8).
inline SharedString::SharedString(const char* path)
    : m_pfs(0)
{
    tag = 0;
    if (path) {
        unsigned int length = strlen(path);
        if (length) {
            m_pfs = SharedArray<char>(length + 1);   // 0x1002a710
            strcpy(&m_pfs[0], path);
            tag = 0;
        }
    }
}

// 0x1002a5c0, also inline there: this file's copy brings the vtable of ShareBase with a type record (0x100c7804).
template<>
inline SharedArray<char>::SharedT::~SharedT()
{
    delete[] array;
}

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);
extern "C" CRITICAL_SECTION _packfsCS;   // 0x10a4fa88

struct iterator { PackFSMapNode* _Ptr; int* getValue(); };      // 0x10083420; in the library each map has an iterator of its own

// Depth 4: the count-down is expanded in this destructor's own copy (0x10085270) and at the end of PackFile::open, for its two paths, and
// called (0x1002a3d0) where the destructor stands one level deeper, for the name of a file that is given up again.
#pragma inline_depth(4)
template<>
inline SharedArray<char>::~SharedArray()
{
    if (shared)
        shared->decrementReferenceCount();   // 0x1002a3d0
}
#pragma inline_depth()

// 0x1002a850's body. Depth 1: the copy constructor (0x1002a6f0) and the operator= (0x1002a710) of SharedArray are called.
#pragma inline_depth(1)
inline SharedString& SharedString::operator=(const SharedString& src)
{
    m_pfs = src.m_pfs;
    tag = src.tag;
    return *this;
}
#pragma inline_depth()

static inline void LOGLINE(int line)   // the push on the check stack; out-of-line copy 0x1002a550
{
    if ((unsigned int)__vflStackTop < 0x40) {   // 0x10a4fecc
        __vflStack[__vflStackTop].str = "C:\\eq\\FFCREATE2\\ff\\packfs.cpp";   // 0x100f9a8c  this source file's name; 0x10a4fac8; 0x10a4fecc
        __vflStack[__vflStackTop].line = line;   // 0x10a4fac8; 0x10a4fecc
        __vflStackTop++;   // 0x10a4fecc
    }
}

static inline char* GetArg(const SharedString& string)   // a shared string's characters
{
    if (string.m_pfs.getStringLength() > 0)
        return string.m_pfs.shared->array;
    return 0;
}

bool PackFile::open(FilePath packPath, FilePath filePath)   // 0x10082d90
{
    bool success;
    EnterCriticalSection(&_packfsCS);   // 0x10a4fa88
    close();   // 0x10083060
    Share<_PackFSData> pack;
    packPath._updateTag();   // 0x10082d10
    unsigned int key = packPath.tag;
    iterator found;
    found._Ptr = _pfsMap.find(&key)._Ptr;   // 0x10083c80
    if (_pfsMap.header != found._Ptr) {   // 0x10a4faa4
        pack = *(Share<_PackFSData>*)(found.getValue() + 1);   // 0x100851b0; 0x10083420
        filePath._updateTag();   // 0x10082d10
        key = filePath.tag;
        FileMapNode* node = (FileMapNode*)((_FileMap*)pack->files.operator->())->find(&key)._Ptr;   // 0x10083d00
        if (((_FileMap*)pack->files.operator->())->header != node) {
            _PackFileData* file = new _PackFileData(node->value.offset);
            LOGLINE(774);
            if (!file)
                __verify(0, "There was an error allocating memory.", "new _PackFileData( iter->second.offset )");   // 0x10085580
            file->file = _open(GetArg(pack->name), 0x8000);   // 0x8000: _O_BINARY
            file->fileSize = node->value.size;
            _lseek(file->file, file->packOffset, 0);   // 0: from the start
            if (file) {
                if ((int)file->readBlock() > 0) {
                    file->currentOffset = 0;
                    file->bufferPos = 0;
                    (SharedString&)file->fileName = filePath;
                    success = true;
                    inner = file;
                    goto done;
                }
                delete file;
            }
        }
    }
    success = false;
done:
    LeaveCriticalSection(&_packfsCS);   // 0x10a4fa88
    return success;
}
