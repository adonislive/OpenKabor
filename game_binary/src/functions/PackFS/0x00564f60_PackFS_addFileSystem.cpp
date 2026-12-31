#include <io.h>  // _close, _lseek, _open, _read (the real C runtime header)
struct Ref_4d56cf { void decrementReferenceCount(); };   // 0x004d56cf; definer's declaration (?decrementReferenceCount@Ref_4d56cf@@QAEXXZ)
// 0x00564f60 PackFS::addFileSystem
// Object model derived from FuncInfo 0x005f1cc8 unwind map (14 states):
//   s0  -> dtor &arg1 (by-value param)          0x004d577b
//   s1  -> operator delete [P+0x28]             (new FileSystem guard)
//   s2  -> dtor fs+0x00 (CXStr)                 0x004d577b
//   s3  -> dtor fs+0x08 (SharedPointer)         0x00567c90
//   s4  -> dtor fs+0x0c (SharedPointer)         0x00567c90
//   s5  -> dtor fs+0x10 (SharedPointer)         0x00567c90
//   s6  -> operator delete [P+0x24]             (new HashMap guard, inside FileSystem ctor)
//   s7  -> operator delete [P+0x28]             (new SharedPointer2 guard, inside SPD ctor)
//   s8  -> dtor &[P+0x14]  (fsPtr)                0x00567c90
//   s9  -> operator delete [P+0x30]             (new SP2Data guard, inside SPD ctor)
//   s10 -> dtor &[P+0x30]  (rec)                0x00567c90
//   s11 -> dtor [P+0x28] recorded temp          0x00567c90
//   s12 -> dtor [P+0x28] recorded temp          0x00567c90
//   s13 -> dtor &[P+0x28]  (Pair)               0x005654f0
class ShareBase {   // this file's view of ShareBase.h (vtable 0x005e97a8): the same layout and members; its inline decrement carries a 100-read dead-read inline-budget knob (no code; passing range around 100: 80 -> 1391 B, 140 breaks the copies), so this caller's three sites call its out-of-line copy 0x004d56cf as the original while the dtor copies 0x00567c90 / 0x005654f0 expand it
public:
    virtual ~ShareBase() = 0;
    void decrementReferenceCount() { (void)(((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26] + ((char*)this)[27] + ((char*)this)[28] + ((char*)this)[29] + ((char*)this)[30] + ((char*)this)[31] + ((char*)this)[32] + ((char*)this)[33] + ((char*)this)[34] + ((char*)this)[35] + ((char*)this)[36] + ((char*)this)[37] + ((char*)this)[38] + ((char*)this)[39] + ((char*)this)[40] + ((char*)this)[41] + ((char*)this)[42] + ((char*)this)[43] + ((char*)this)[44] + ((char*)this)[45] + ((char*)this)[46] + ((char*)this)[47] + ((char*)this)[48] + ((char*)this)[49] + ((char*)this)[50] + ((char*)this)[51] + ((char*)this)[52] + ((char*)this)[53] + ((char*)this)[54] + ((char*)this)[55] + ((char*)this)[56] + ((char*)this)[57] + ((char*)this)[58] + ((char*)this)[59] + ((char*)this)[60] + ((char*)this)[61] + ((char*)this)[62] + ((char*)this)[63] + ((char*)this)[64] + ((char*)this)[65] + ((char*)this)[66] + ((char*)this)[67] + ((char*)this)[68] + ((char*)this)[69] + ((char*)this)[70] + ((char*)this)[71] + ((char*)this)[72] + ((char*)this)[73] + ((char*)this)[74] + ((char*)this)[75] + ((char*)this)[76] + ((char*)this)[77] + ((char*)this)[78] + ((char*)this)[79] + ((char*)this)[80] + ((char*)this)[81] + ((char*)this)[82] + ((char*)this)[83] + ((char*)this)[84] + ((char*)this)[85] + ((char*)this)[86] + ((char*)this)[87] + ((char*)this)[88] + ((char*)this)[89] + ((char*)this)[90] + ((char*)this)[91] + ((char*)this)[92] + ((char*)this)[93] + ((char*)this)[94] + ((char*)this)[95] + ((char*)this)[96] + ((char*)this)[97] + ((char*)this)[98] + ((char*)this)[99]); if (--refCount == 0) delete this; }
    int refCount;
};
#pragma optimize("t", on)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*); // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*); // 0x005e313c LeaveCriticalSection
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char*); // 0x005e31f4 OutputDebugStringA
extern int g_PackFSSignature; // 0x00809958

extern "C" int g_0x00809924;
extern "C" int g_0x00809520[];
extern "C" int g_0x0080994c;
extern "C" int g_PackFileSystems;   // 0x00809948
extern "C" char g_0x00809930;

extern "C" char g_0x00628d70;

extern "C" int __cdecl pushVerifyStack(int file, int line);   // the definer's declaration (_pushVerifyStack 0x005654c0, a C name; our earlier name logErrorMessage)
extern "C" void* __cdecl validateNonNullPointer(void* ptr, int code, int lg);   // 0x00567f60
void __cdecl __verify(bool condition, const char* format, ...);   // definer's C++ declaration; 0x00564c00


class PackFSData {   // definer's declaration (0x004d6b1c_PackFSData_getStringLength.cpp)
public:
    int getStringLength();   // 0x004d6b1c; getStringLength
};
struct stub_005656d0 {   // definer's declaration (0x005656d0_initializeStringIfEmpty.cpp)
    void initializeStringIfEmpty();   // 0x005656d0; initializeStringIfEmpty
};
struct iterator;   // 0x00566750 definer's result type
struct RedBlackTree {   // definer's declaration (0x00566750_RedBlackTree_findNodeInRedBlackTree.cpp)
    iterator findNode(unsigned int* key);   // 0x00566750
};
class stub_0x00567cb0 {   // definer's declaration (0x00567cb0_getObjectDataPointer.cpp)
public:
    int getObjectDataPointer();   // 0x00567cb0; getObjectDataPointer
};
struct SP_t;   // 0x00567bd0 / 0x00567cc0 definers' parameter type
struct SP_upd_t {   // definers' declarations (0x00567bd0_SharedPointer_updateSharedPointer.cpp, 0x00567cc0_updateReferenceCount.cpp)
    SP_upd_t* updateSharedPointer(SP_t src);   // 0x00567bd0; updateSharedPointer
    SP_upd_t* assignSharedPointer(SP_t src);   // 0x00567cc0; updateReferenceCount
};
struct SharedString {   // definers' declarations (0x00565700 SharedString::SharedString(), 0x004d574a SharedString::operator=)
    SharedString();   // 0x00565700
    SharedString& operator=(const SharedString& src);   // 0x004d574a
};
struct SharedPtr_inc_t {   // definer's declaration (0x00567c70_SharedPointer_incrementReferenceCount.cpp)
    SharedPtr_inc_t(int* src);   // 0x00567c70
};
struct Rep { void decrementReferenceCount(); };   // 0x004d56cf

#pragma optimize("", on)   // this struct under the file's /O1 (/Os), so its inline dtor's out-of-line copy is the 12-B form eqgame keeps at 0x004d577b (under "t" it is a 16-B section that ICF cannot fold with the /O1 copies)
struct PackFSString {   // the PackFS string holder: constructor 0x00565700, destructor placed at 0x004d577b
    Rep* rep;
    PackFSString() { ((SharedString*)this)->SharedString::SharedString(); }   // 0x00565700 (the definer's SharedString constructor, called from an inline body)
    void initializeStringIfEmpty();                       // 0x005656d0; initializeStringIfEmpty
    unsigned int getStringLength();               // 0x004d6b1c; getStringLength
    char* data() { return (char*)*((int*)rep + 2); }
    ~PackFSString() { Rep* r = rep; if (r) ((Ref_4d56cf*)(r))->decrementReferenceCount(); }   // 0x004d577b (this destructor's placed copy); 0x004d56cf
};
#pragma optimize("t", on)   // back to the file's state
typedef PackFSString CXStr;   // 0x00565700

struct EmptyA { };
struct EmptyB { };

struct HashMap_g_0x00565f00 {
    char pad[0x10];
    void* operator new(unsigned int sz) { return ::operator new(sz); }  // 0x005c675d
};
struct HashMap : HashMap_g_0x00565f00 {   // definers' declarations (??0HashMap@@QAE@PAD0@Z 0x00565f00, ?findNodeInHashMap@HashMap@@QAEXPAH0@Z 0x005667a0); the layout stays on HashMap_g_0x00565f00
    HashMap(char* hashFunc, char* compareFunc);
    void findNodeInHashMap(int* outNode, int* key);   // 0x005667a0
};

// SharedPointer stored in FileSystem's members; ctor(void*) is out-of-line 0x00567370
struct SharedPointer_t {
    Rep* p;
    SharedPointer_t() { p = 0; }
    SharedPointer_t(int* d);                 // 0x00567370
    SharedPointer_t(const SharedPointer_t& o) { p = o.p; if (o.p) ++*((int*)o.p + 1); }
    ~SharedPointer_t() { if (p) ((ShareBase*)p)->decrementReferenceCount(); }   // out-of-line copy = 0x00567c90
    void updateSharedPointer(SharedPointer_t s);     // 0x00567bd0; updateSharedPointer(by value)
};
typedef SharedPointer_t SPA;

struct FileSystem {
    CXStr m0;                                  // +0x00
    int   m4;                                  // +0x04
    SPA   m8;                                  // +0x08
    SPA   mC;                                  // +0x0c
    SPA   m10;                                 // +0x10
    FileSystem() {
        HashMap_g_0x00565f00* hm = new HashMap((char*)&(const EmptyA&)EmptyA(), (char*)&(const EmptyB&)EmptyB());   // 0x00565f00 (the definer's char* parameters)
        int (__cdecl* logErr)(int, int) = pushVerifyStack;   // 0x005654c0: the definer's C name through a pointer, so /GX keeps the call as may-throw
        (((SP_upd_t*)&m8)->*(void (SP_upd_t::*)(SPA))&SP_upd_t::updateSharedPointer)(SPA((int*)validateNonNullPointer(hm, (int)"new _FileMap",   // 0x00567f60; 0x00567bd0 (re-typed: the caller's by-value SPA argument kept); 0x00628d60
                                         logErr((int)&g_0x00628d70, 0x69))));
    }
    void* operator new(unsigned int sz) { return ::operator new(sz); }  // 0x005c675d
};

struct Entry { int a, b, c; };
struct Pair2 { int a, b; };
struct _PackFSData;   // the definer 0x00567db0's parameter type (eqgame RTTI .?AUSharedT@?$Share@U_PackFSData@@@@)
template <class T> class Share {   // the definer's class (??0SharedT@?$Share@U_PackFSData@@@@QAE@PAU_PackFSData@@@Z, 0x00567db0; Share.h)
public:
    struct SharedT {
        char pad[0xc];
        SharedT(T* pNewT);                                 // 0x00567db0
        void* operator new(unsigned int sz) { return ::operator new(sz); }  // 0x005c675d
    };
};
struct _PackFileKey;   // the definer 0x00567ee0's element type
template <class T> struct SharedArray {   // the definer's class (??0SharedT@?$SharedArray@U_PackFileKey@@@@QAE@PAU_PackFileKey@@H@Z, 0x00567ee0)
    struct SharedT {
        char pad[0x10];
        SharedT(T* buf, int n);                            // 0x00567ee0
        void* operator new(unsigned int sz) { return ::operator new(sz); }  // 0x005c675d
    };
};
typedef SharedArray<_PackFileKey>::SharedT SP2Data;

struct SPD {
    Rep* p;
    SPD(FileSystem* fs) {
        p = 0;
        if (fs) {
            Share<_PackFSData>::SharedT* n = new Share<_PackFSData>::SharedT((_PackFSData*)fs);   // 0x00567db0 (was new SharedPointer2((int)fs))
            int (__cdecl* logErr)(int, int) = pushVerifyStack;   // 0x005654c0: the definer's C name through a pointer, so /GX keeps the call as may-throw
            p = (Rep*)validateNonNullPointer(n, (int)"new SharedT( pNewT )",   // 0x00567f60; 0x00628d1c
                                   logErr((int)"C:\\eq\\FFCREATE2\\ff\\share.h", 0x102));   // 0x00628d34
            ++*((int*)p + 1);
        }
    }
    SPD(Entry* buf, int n) {
        SP2Data* raw = new SP2Data((_PackFileKey*)buf, n);   // 0x00567ee0
        int (__cdecl* logErr)(int, int) = pushVerifyStack;   // 0x005654c0: the definer's C name through a pointer, so /GX keeps the call as may-throw
        int lg = logErr((int)"C:\\eq\\FFCREATE2\\ff\\share.h", 0x1b2);   // 0x00628d34
        p = (Rep*)validateNonNullPointer(raw, (int)"new SharedT( aT, len )", lg);   // 0x00567f60; 0x00608c78
        ++*((int*)p + 1);
    }
    SPD(const SPD& o) { p = o.p; if (o.p) ++*((int*)o.p + 1); }
    ~SPD() { if (p) ((ShareBase*)p)->decrementReferenceCount(); }
    FileSystem* getObjectDataPointer();                // 0x00567cb0; getObjectDataPointer
    void assignSharedPointer(SPD s);                  // 0x00567cc0; updateReferenceCount(by value)
};

extern "C" SPD g_PackFileSystemList;   // 0x0080995c

// Pair inserted into the tree: { int key; SPE val; }  -- dtor 0x005654f0
struct SPE_g_0x00567c70 {
    Rep* p;
    SPE_g_0x00567c70(const SPD& o) { ((SharedPtr_inc_t*)this)->SharedPtr_inc_t::SharedPtr_inc_t((int*)&o); }   // 0x00567c70 (the definer's SharedPtr_inc_t constructor, from an inline body)
    ~SPE_g_0x00567c70() { if (p) ((ShareBase*)p)->decrementReferenceCount(); }
};
typedef SPE_g_0x00567c70 SPE;

struct Pair {
    int key;
    SPE val;
    Pair(int k, const SPD& s) : key(k), val(s) { }
};

struct RP { int* first; char second; };

struct ResultPair;   // the definer 0x00565fd0's result type
struct RBTree_t { ResultPair findNodeInRedBlackTree(unsigned int* v); };   // definer's declaration (?findNodeInRedBlackTree@RBTree_t@@QAE?AUResultPair@@PAI@Z, 0x00565fd0: insert -> pair<iterator,bool>)
struct RBTree {
};

#define LOGLINE(L) { int i = g_0x00809924; if ((unsigned int)i < 0x40) { g_0x00809520[i*2] = (int)&g_0x00628d70; g_0x00809520[i*2+1] = (L); g_0x00809924 = i + 1; } }

struct FilePath { CXStr m0; int m4; };
struct PackFS { char addFileSystem(FilePath path); };   // 0x00564f60
char PackFS::addFileSystem(FilePath path)   // 0x00564f60
{

    EnterCriticalSection(&g_0x00809930); // 0x005e3138
    char result = 0;
    ((stub_005656d0*)&path.m0)->initializeStringIfEmpty();   // 0x005656d0

    RBTree* tree = (RBTree*)&g_PackFileSystems;   // 0x00809948
    int found;
    {
        int node;
        unsigned int key = path.m4;
        found = *(((RedBlackTree*)tree)->*(int* (RedBlackTree::*)(int*, unsigned int*))&RedBlackTree::findNode)(&node, &key);   // 0x00566750 (definer returns its iterator by value; re-typed to this file's explicit result pointer)
    }

    if (g_0x0080994c == found) {
        FileSystem* fs = new FileSystem();

        LOGLINE(0xdd);
        if ((int)fs == 0) __verify(0, "There was an error allocating memory.", "new _PackFSData");   // 0x00564c00; 0x00608ca0; 0x00628d50

        SPD fsPtr(fs);

        int name = (((PackFSData*)&path.m0)->*(unsigned (PackFSData::*)())&PackFSData::getStringLength)() > 0 ? (int)path.m0.data() : 0;   // 0x004d6b1c (re-typed: the caller's unsigned result kept)
        int file = _open((const char *)(name), 0x8000);  // 0x005cb07e
        if (file != -1) {
            int off, ver, magic;
            _read(file, &off, (unsigned int)(4));  // 0x005cac88
            _read(file, &ver, (unsigned int)(4));  // 0x005cac88
            _read(file, &magic, (unsigned int)(4));  // 0x005cac88

            LOGLINE(0xea);
            __verify(g_PackFSSignature == ver, "Error - %s is not a PFS file",   // 0x00809958; 0x00564c00; 0x00628cfc
                         (((PackFSData*)&path.m0)->*(unsigned (PackFSData::*)())&PackFSData::getStringLength)() > 0 ? (int)path.m0.data() : 0);   // 0x004d6b1c (re-typed: the caller's unsigned result kept)

            LOGLINE(0xee);
            __verify(magic == 0x20000, "Error - Invalid version for %s",   // 0x00564c00; 0x00628cdc
                         (((PackFSData*)&path.m0)->*(unsigned (PackFSData::*)())&PackFSData::getStringLength)() > 0 ? (int)path.m0.data() : 0);   // 0x004d6b1c (re-typed: the caller's unsigned result kept)

            ((int)_lseek(file, (long)(off), 0));  // 0x005cafa6
            int count;
            _read(file, &count, (unsigned int)(4));  // 0x005cac88

            if (off != 0 && count != 0) {
                int n = count;
                Entry* buf = (Entry*)::operator new(count * sizeof(Entry));  // 0x005c675d
                int (__cdecl* logErr)(int, int) = pushVerifyStack;   // 0x005654c0: the definer's C name through a pointer, so /GX keeps the call as may-throw
                int lg1 = logErr((int)"C:\\eq\\FFCREATE2\\ff\\share.h", 0x1b0);   // 0x00628d34
                buf = (Entry*)validateNonNullPointer(buf, (int)"new T[ len ]", lg1);   // 0x00567f60; 0x00608c90
                SPD rec(buf, n);

                int total = count * 0xc;
                if (_read(file, (void*)((int*)rec.p)[2], (unsigned int)(total)) == total) {  // 0x005cac88
                    {
                    int kn[3];
                    int k2[4];
                    int last = count - 1;
                    if (last >= 0) {
                    int x = kn[2];
                    for (int i = last; i >= 0; i--) {
                        k2[3] = x;
                        FileSystem* f = (FileSystem*)((int*)fsPtr.p)[2];
                        HashMap* hm2 = (HashMap*)((int*)f->m8.p)[2];
                        Entry* e = ((Entry*)((int*)rec.p)[2]) + i;
                        k2[0] = (unsigned int)e->a;
                        *(Pair2*)&k2[1] = *(Pair2*)&kn[0];
                        int** r = (hm2->*(int** (HashMap::*)(int*, int*))&HashMap::findNodeInHashMap)(kn, k2);   // 0x005667a0 (re-typed: the caller's int** result kept)
                        Entry* e2 = ((Entry*)((int*)rec.p)[2]) + i;
                        *(Entry*)(*r + 4) = *e2;
                    }
                    }
                    }

                    FileSystem* fsx = (FileSystem*)((int*)fsPtr.p)[2];
                    *(SharedString*)(&fsx->m0) = *(SharedString*)(&path.m0);   // 0x004d574a

                    if (g_PackFileSystemList.p != 0) {   // 0x0080995c
                        (((SP_upd_t*)((int)((stub_0x00567cb0*)&fsPtr)->getObjectDataPointer() + 0xc))->*(void (SP_upd_t::*)(SPD))&SP_upd_t::assignSharedPointer)(SPD(g_PackFileSystemList));   // 0x0080995c; 0x00567cb0, 0x00567cc0 (re-typed: the callers' result / by-value SPD argument kept)
                        (((SP_upd_t*)((int)((stub_0x00567cb0*)&g_PackFileSystemList)->getObjectDataPointer() + 0x10))->*(void (SP_upd_t::*)(SPD))&SP_upd_t::assignSharedPointer)(SPD(fsPtr));   // 0x0080995c; 0x00567cb0, 0x00567cc0 (re-typed: the callers' result / by-value SPD argument kept)
                    }
                    (((SP_upd_t*)&g_PackFileSystemList)->*(void (SP_upd_t::*)(SPD))&SP_upd_t::assignSharedPointer)(SPD(fsPtr));   // 0x0080995c; 0x00567cc0 (re-typed: the caller's by-value SPD argument kept)

                    ((stub_005656d0*)&path.m0)->initializeStringIfEmpty();   // 0x005656d0
                    {
                        Pair pr(path.m4, fsPtr);
                        RP rr = (((RBTree_t*)tree)->*(RP (RBTree_t::*)(const Pair&))&RBTree_t::findNodeInRedBlackTree)(pr);   // 0x00565fd0 (re-typed: the caller's Pair& argument and RP result kept)
                    }
                    result = 1;
                }
            }
            _close(file);  // 0x005caec6
        }
    } else {
        OutputDebugStringA(" - File system already in list, skipped.\n"); // 0x005e31f4; 0x00628cb0
    }

    LeaveCriticalSection(&g_0x00809930); // 0x005e313c
    return result;
}
#pragma optimize("", on)
