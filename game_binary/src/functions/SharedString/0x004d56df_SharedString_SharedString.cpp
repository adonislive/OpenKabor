// COMPILE_FLAGS: /O1 /GX
// 0x004d56df SharedString_SharedString (const char*)
// SEH, __EH_prolog, this=ESI, zero cache EDI, RET 4 (1 stack arg)

#include <string.h>  // strcpy, strlen (the real C runtime header)
#pragma optimize("s", on)


struct DataHeader {
    int vtable;
    int refCount;
    char* buffer;
    int size;
};

struct _PackFSData {
    DataHeader* pData;
    _PackFSData(unsigned int bufferSize);        // 0x004d6991
    _PackFSData(const _PackFSData& o) { pData = o.pData; }  // inline copy
    ~_PackFSData();                              // 0x004d6a79
};

struct SmartPtrArg_4d6ac6;   // the definer 0x004d6ac6's by-value parameter type
struct Holder_4d6ac6 { Holder_4d6ac6* assignReference(SmartPtrArg_4d6ac6 other); };   // definer's declaration (?assignReference@Holder_4d6ac6@@QAEPAU1@USmartPtrArg_4d6ac6@@@Z, 0x004d6ac6: the by-value assignment)

struct SharedString {
    _PackFSData m_pfs;      // +0x00
    int m_flag;             // +0x04

    SharedString(const char* path);
};

// 0x004d56df SharedString_SharedString (const char*)
SharedString::SharedString(const char* path)
    : m_pfs(0)
{
    m_flag = 0;
    if (path != 0) {
        unsigned int len = strlen(path);  // 0x005c69d0
        if (len != 0) {
            (((Holder_4d6ac6*)&m_pfs)->*(_PackFSData& (Holder_4d6ac6::*)(_PackFSData))&Holder_4d6ac6::assignReference)(_PackFSData(len + 1));   // 0x004d6ac6 (re-typed: the caller's by-value _PackFSData argument kept)
            strcpy(m_pfs.pData->buffer, path);  // 0x005c63c0
            m_flag = 0;
        }
    }
}
