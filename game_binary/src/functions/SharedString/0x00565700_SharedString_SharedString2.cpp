// 0x00565700 SharedString::SharedString() -- default constructor of the 8-byte PackFS string holder
// ({ _PackFSData m_pfs; int m_flag; }, released by 0x004d577b). It runs the holder's const char* constructor
// (out-of-line copy 0x004d56df) with a null path, and _PackFSData(unsigned) (out-of-line copy 0x004d6991) is
// inline here. With a null path / zero size every branch is dead, so the code is the two zero stores; the EH
// table keeps the states of that dead code (original FuncInfo 0x005f1d98):
//   0 (-1, no action)  the `new DataHeader` inside m_pfs(0)
//   1 (-1, mov ecx,[ebp-0x50]; jmp ~_PackFSData)  m_pfs
//   2 (1, no action)  the `new DataHeader` inside the dead branch's _PackFSData(len + 1)
#pragma optimize("t", on)

extern "C" unsigned int __cdecl strlen(const char* s);   // 0x005c69d0; strlen
extern "C" char* __cdecl strcpy(char* d, const char* s); // 0x005c63c0; strcpy
void __cdecl __verify(bool condition, const char* format, ...);    // __verify (definer's C++ declaration) // 0x00564c00
extern "C" unsigned int g_0x00809924;
extern "C" int g_0x00809520[];

struct DataHeader_5700 {
    int vtable;
    int refCount;
    char* buffer;
    int size;
    DataHeader_5700(void* b, unsigned int s);   // only in dead code here
};

struct Ref_4d56cf {
    void decrementReferenceCount();   // 0x004d56cf
};   // definer's declaration (?decrementReferenceCount@Ref_4d56cf@@QAEXXZ)
#pragma optimize("", on)   // this struct under the file's /O1 (/Os), so its inline dtor's out-of-line copy is the 12-B form eqgame keeps at 0x004d577b (under "t" it is a 16-B section that ICF cannot fold with the /O1 copies)
struct _PackFSData_5700 {
    DataHeader_5700* pData;
    _PackFSData_5700(unsigned int bufferSize) {   // inline copy of 0x004d6991's body
        pData = 0;
        if (bufferSize) {
            void* buffer = ::operator new(bufferSize);   // 0x005c675d
            int const1 = (int)"..\\ffcreate2\\ff\\share.h";   // 0x00608cc8
            if (g_0x00809924 < 0x40) {
                g_0x00809520[g_0x00809924 * 2] = const1;
                g_0x00809520[g_0x00809924 * 2 + 1] = 0x1b0;
                g_0x00809924++;
            }
            int const2 = (int)"There was an error allocating memory.";   // 0x00608ca0
            if (!buffer) {
                __verify((bool)buffer, (const char*)(const2), "new T[ len ]");   // 0x00564c00; 0x00608c90
            }
            DataHeader_5700* cb = new DataHeader_5700(buffer, bufferSize);
            if (g_0x00809924 < 0x40) {
                g_0x00809520[g_0x00809924 * 2] = const1;
                g_0x00809520[g_0x00809924 * 2 + 1] = 0x1b2;
                g_0x00809924++;
            }
            if (!cb) {
                __verify((bool)cb, (const char*)(const2), "new SharedT( aT, len )");   // 0x00564c00; 0x00608c78
            }
            pData = cb;
            cb->refCount++;
        }
    }
    _PackFSData_5700(const _PackFSData_5700& o) { pData = o.pData; }
    _PackFSData_5700& operator=(const _PackFSData_5700& other) throw();   // only in dead code here (0x004d6ac6 takes it by value)
    ~_PackFSData_5700() { if (pData) ((Ref_4d56cf*)pData)->decrementReferenceCount(); }   // 0x004d577b; release 0x004d56cf (was pData->decrementReferenceCount())
};

#pragma optimize("t", on)   // back to the file's state
struct _PackFSDataHolder_5700 {
    _PackFSData_5700 m_pfs;     // +0x00
    int m_flag;                 // +0x04
    _PackFSDataHolder_5700(const char* path) : m_pfs(0) {   // inline copy of 0x004d56df's body
        m_flag = 0;
        if (path != 0) {
            unsigned int len = strlen(path);   // 0x005c69d0
            if (len != 0) {
                m_pfs = _PackFSData_5700(len + 1);
                strcpy(m_pfs.pData->buffer, path);   // 0x005c63c0
                m_flag = 0;
            }
        }
    }
};

struct SharedString : _PackFSDataHolder_5700 {
    SharedString();
};

// 0x00565700
SharedString::SharedString() : _PackFSDataHolder_5700(0)
{
}

#pragma optimize("", on)
