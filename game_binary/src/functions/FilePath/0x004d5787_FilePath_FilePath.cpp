struct Ref_4d56cf { void decrementReferenceCount(); };   // 0x004d56cf; definer's declaration (?decrementReferenceCount@Ref_4d56cf@@QAEXXZ)
// 0x004d5787 FilePath_FilePath -- the constructor that normalizes a path (from a SharedString)
// __thiscall ctor, this=ECX, returns this, RET 4, __EH_prolog SEH frame
// Structs mirror solved siblings: 0x004d56df SharedString::SharedString(const char*), 0x004d5659 FilePath::FilePath(const char*)

#pragma optimize("s", on)

struct DataHeader {
    int vtable;          // +0x00
    int refCount;        // +0x04
    char* buffer;        // +0x08
    unsigned int size;   // +0x0c
    void decrementReferenceCount(); // 0x004d56cf; decrementReferenceCount (thiscall on header)
};

#include "CXStr.h"
class PackFSData {   // the class of 0x004d6b1c, in the PackFSData folder; it was declared in CXStr.h
public:
    int getStringLength();   // 0x004d6b1c
};

struct _PackFSData {
    DataHeader* pData;   // +0x00
    _PackFSData(unsigned int size);   // 0x004d6991
    ~_PackFSData() { if (pData) ((Ref_4d56cf*)(pData))->decrementReferenceCount(); }   // 0x004d56cf
};

struct SharedString {
    _PackFSData m_pfs;   // +0x00
    int m_flag;          // +0x04
    SharedString(const char* path);                       // 0x004d56df
    SharedString& operator=(const SharedString& src);   // 0x004d574a
};

class FilePath : public SharedString {
public:
    FilePath(const SharedString& src);   // 0x004d5787
};

// 0x004d5787 FilePath::FilePath(const SharedString&), as Mac and PPC declare it (ours took CXStr*)
FilePath::FilePath(const SharedString& source) : SharedString(0)
{
    CXStr* src = (CXStr*)&source;   // the body reads the source string through CXStr's layout, as before
    _PackFSData buf((((src->rep ? ((DataHeader*)src->rep)->size : 0) > 0) ? (((PackFSData*)src)->getStringLength() - 1) : 0) + 1);   // 0x004d6b1c
    int destIndex = 0;
    int len = ((src->rep ? ((DataHeader*)src->rep)->size : 0) > 0) ? (((PackFSData*)src)->getStringLength() - 1) : 0;   // 0x004d6b1c
    int i = 0;
    bool sep = false;
    if (len > 0) {
        do {
            char c = ((DataHeader*)src->rep)->buffer[i];
            int w;
            if (c >= 'A' && c <= 'Z') {
                w = destIndex++;
                c = c + ' ';
                buf.pData->buffer[w] = c;
                sep = false;
            } else if (c != '\\' && c != '/') {
                w = destIndex++;
                buf.pData->buffer[w] = c;
                sep = false;
            } else if (!sep) {
                w = destIndex++;
                buf.pData->buffer[w] = '/';
                sep = true;
            }
            i++;
        } while (i < len);
    }
    buf.pData->buffer[destIndex] = 0;
    SharedString tmp(buf.pData->buffer);
    SharedString::operator=(tmp);   // 0x004d574a
}
