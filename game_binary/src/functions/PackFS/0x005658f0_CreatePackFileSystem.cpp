// COMPILE_FLAGS: /O1 /GR
#include <io.h>  // _filelength, _lseek, _open (the real C runtime header)
// SharedString comes from SharedString.h (through _PackFileData.h below); 0x004d56df, 0x00565700
struct stub_005656d0 {   // definer's declaration (?initializeStringIfEmpty@stub_005656d0@@QAEXXZ)
    void initializeStringIfEmpty();   // 0x005656d0
};
// (the default ctor 0x00565700 is declared in SharedString above)
struct SP_t;   // 0x00567cc0 definer's parameter type
struct SP_upd_t {   // definer's declaration (0x00567cc0_updateReferenceCount.cpp)
    SP_upd_t* assignSharedPointer(SP_t src);   // 0x00567cc0; updateReferenceCount
};
struct SmartPtrArg_4d6ac6;   // 0x004d6ac6 definer's parameter type
struct Holder_4d6ac6 {   // definer's declaration (0x004d6ac6_incrementReferenceCount.cpp)
    Holder_4d6ac6* assignReference(SmartPtrArg_4d6ac6 source);   // 0x004d6ac6; incrementReferenceCount
};
class PackFSData {   // definer's declaration (0x004d6b1c_PackFSData_getStringLength.cpp)
public:
    int getStringLength();   // 0x004d6b1c; getStringLength
};
// 0x005658f0 CreatePackFileSystem
// __stdcall, RET 0xc = 3 params. SEH state machine via #pragma optimize("t").
// Frame: locals 0x1c = l10(0x10) l14(0x14) newPackFS(0x18) l1c(0x1c) key(0x20) + 2 compiler temps.

#pragma optimize("t", on)
#include "_PackFileData.h"   // _PackFileData / _PackFileDataRawFile (vtables 0x005e97a0 / 0x005e9798), SharedString
extern "C" char strings_NewPackFileDataRawFile0[];   // 0x00628e14
extern "C" char g_0x00628d70[];   // 0x00628d70

void __cdecl __verify(bool condition, const char* format, ...);   // definer's C++ declaration; 0x00564c00

struct Lvl1;

struct SP_item {
    virtual void destroy(int) = 0;   // vtbl[0]
    int refCount;                    // +4
    Lvl1* lv1;                       // +8
    void Release() { if (--refCount == 0) { if (this) destroy(1); } }
};

struct SP {
    SP_item* ptr;
    SP() { ptr = 0; }
    SP(SP_item* p) { ptr = p; if (p) ++p->refCount; }
    SP(const SP& o) { ptr = o.ptr; if (o.ptr) ++o.ptr->refCount; }
    ~SP() { if (ptr) ptr->Release(); }
    SP*      assignSharedPointer(SP src);   // 0x00567cc0; operator= (updateReferenceCount)
    SP*      assignReference(SP src);   // 0x004d6ac6; operator= (incrementReferenceCount)
    unsigned getStringLength();         // 0x004d6b1c; CXStr::GetLength
    void     initializeStringIfEmpty();         // 0x005656d0; initializeStringIfEmpty
    char*    getObjectDataPointer();         // 0x00567cb0; getObjectDataPointer
};

// Embedded PackFS member. Its CONSTRUCTION is a SharedString constructor call (0x004d56df / 0x00565700),
// which can throw -> `new PackFS(...)`
// registers delete-on-throw (the SEH state 4 / 0xa transitions).
// (PackSP, the +0x2018 member type, is in _PackFileData.h now: struct PackSP: SharedString)

extern "C" SP g_PackFileSystemList;          // 0x0080995c; CommandFlag (global SP)

struct TreeNode;
struct _Bidit {};
struct const_iterator : public _Bidit {
    TreeNode* _Ptr;
    const_iterator() {}
    const_iterator(TreeNode* _P) : _Ptr(_P) {}
};
struct iterator : public const_iterator {
    iterator() {}
    iterator(TreeNode* _P) : const_iterator(_P) {}
};
struct TreeNode {
    TreeNode* left;         // +0x00
    TreeNode* sentinel;     // +0x04
    TreeNode* right;        // +0x08
    unsigned  flag;         // +0x0c
    int m10, m14, m18;
    iterator findNodeByMaxFlag(unsigned* key);   // 0x005667d0; find
};

struct Rep { int m0; int m4; int text; unsigned len; };

struct Lvl2 { int m0; int m4; TreeNode* tree; };   // +8 = tree root
struct Lvl1 { Rep* rep; int m4; Lvl2* next; };     // +0 = name rep, +8 = next level

struct Ent { int a; int b; };
extern "C" Ent      g_0x00809520[];
extern "C" unsigned g_0x00809924;

struct PackFS;
// the local PackFS (a hand-set VT* vtbl = 0x5e9798 / 0x5e97a0 and fn0) is eqgame's _PackFileData /
// _PackFileDataRawFile (_PackFileData.h, eqgame RTTI): the compiler stores their vtables, readBlock is the virtual call.

// Link-steering item, NOT recovered source: eqgame's unwind of the by-value parameter
// jumps to 0x004d577b (the ~SharedString copy), the SP locals' and argument temporaries' to 0x00567c90; one dtor name cannot
// reach both. So the locals and the argument temporaries are this SP type (SP's ctors, inline); its dtor copy is de-defined
// onto ??1SP, and this object's own ??1SP copy (now the parameter's only) onto ??1SharedString. The signature is unchanged.
struct tu_context_005658f0_1 : SP {
    tu_context_005658f0_1() {}
    tu_context_005658f0_1(SP_item* p) : SP(p) {}
    tu_context_005658f0_1(const SP& o) : SP(o) {}
};
struct PackFSMgr { bool CreatePackFileSystem(SP filePathStr, unsigned flags, PackFS** outPackFS); };   // 0x005658f0
class stub_0x00567cb0 { public:
 int getObjectDataPointer(); };   // definer's declaration (?getObjectDataPointer@stub_0x00567cb0@@QAEHXZ)
bool PackFSMgr::CreatePackFileSystem(SP filePathStr, unsigned flags, PackFS** outPackFS)   // 0x005658f0
{
    _PackFileData* newPackFS = 0;

    int length;
    if ((((PackFSData*)&filePathStr)->*(unsigned (PackFSData::*)())&PackFSData::getStringLength)() > 0) length = *(int*)((char*)filePathStr.ptr + 8);   // 0x004d6b1c (re-typed: the caller's unsigned result kept)
    else length = 0;
    int fh = _open((const char *)(length), 0x8000);  // 0x005cb07e

    if (fh == -1) {
        tu_context_005658f0_1 l10(g_PackFileSystemList);   // 0x0080995c
        tu_context_005658f0_1 l1c;
        tu_context_005658f0_1 l14;
        while (l10.ptr != 0 && newPackFS == 0) {
            SP_item** src = (SP_item**)(((stub_0x00567cb0*)(&l10))->getObjectDataPointer() + 0xc);   // 0x00567cb0
            (((SP_upd_t*)&l14)->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(*src);   // 0x00567cc0 (re-typed: the caller's SP argument kept)
            ((stub_005656d0*)(&filePathStr))->initializeStringIfEmpty();   // 0x005656d0
            unsigned key = flags;
            Lvl1* r1 = l10.ptr->lv1;
#define RX (r1->next->tree)
            TreeNode* node = (RX ? RX : RX)->findNodeByMaxFlag(&key)._Ptr;   // 0x005667d0

            r1 = l10.ptr->lv1;
            if (r1->next->tree->sentinel != node) {
                _PackFileData* inst = new _PackFileData(node->m14);
                unsigned n = g_0x00809924;
                if (n < 0x40) {
                    g_0x00809520[n].a = (int)g_0x00628d70;   // 0x00628d70
                    g_0x00809520[n].b = 0x3f7;
                    g_0x00809924 = n + 1;
                }
                if (!inst) __verify(0, "There was an error allocating memory.", strings_NewPackFileDataRawFile0 + 32);   // 0x00564c00; 0x00608ca0; 0x00628e34
                newPackFS = inst;
                SP_item** pp = &l10.ptr;
                SP_item* p0 = *pp;
                Lvl1** lp = &p0->lv1;
                Lvl1* lv = *lp;
                int textPtr;
                if (lv->rep != 0 && lv->rep->len > 0)
                    textPtr = lv->rep->text;
                else textPtr = 0;
                int fh2 = _open((const char *)(textPtr), 0x8000);  // 0x005cb07e
                inst->file = fh2;
                inst->fileSize = node->m18;
                ((int)_lseek(fh2, (long)(inst->field_2014), 0));  // 0x005cafa6

                if (l1c.ptr) {
                    if (l14.ptr) {
                        SP_item** s2 = (SP_item**)(((stub_0x00567cb0*)(&l10))->getObjectDataPointer() + 0x10);   // 0x00567cb0
                        (((SP_upd_t*)(((stub_0x00567cb0*)(&l14))->getObjectDataPointer() + 0x10))->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(*s2);   // 0x00567cb0; 0x00567cc0 (re-typed: the caller's SP argument kept)
                    }
                    (((SP_upd_t*)(((stub_0x00567cb0*)(&l1c))->getObjectDataPointer() + 0xc))->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(l14);   // 0x00567cb0; 0x00567cc0 (re-typed: the caller's SP argument kept)
                    (((SP_upd_t*)(((stub_0x00567cb0*)(&l10))->getObjectDataPointer() + 0xc))->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(g_PackFileSystemList);   // 0x0080995c; 0x00567cb0; 0x00567cc0 (re-typed: the caller's SP argument kept)
                    (((SP_upd_t*)(((stub_0x00567cb0*)(&g_PackFileSystemList))->getObjectDataPointer() + 0x10))->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(l10);   // 0x0080995c; 0x00567cb0; 0x00567cc0 (re-typed: the caller's SP argument kept)
                    (((SP_upd_t*)&g_PackFileSystemList)->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(l10);   // 0x0080995c; 0x00567cc0 (re-typed: the caller's SP argument kept)
                    (((SP_upd_t*)(((stub_0x00567cb0*)(&l10))->getObjectDataPointer() + 0x10))->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(tu_context_005658f0_1());   // 0x00567cb0; 0x00567cc0 (re-typed: the caller's SP argument kept)
                }
            } else {
                (((SP_upd_t*)&l1c)->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(l10);   // 0x00567cc0 (re-typed: the caller's SP argument kept)
                SP_item** s3 = (SP_item**)(((stub_0x00567cb0*)(&l10))->getObjectDataPointer() + 0xc);   // 0x00567cb0
                (((SP_upd_t*)&l10)->*(SP* (SP_upd_t::*)(tu_context_005658f0_1))&SP_upd_t::assignSharedPointer)(*s3);   // 0x00567cc0 (re-typed: the caller's SP argument kept)
                continue;
            }
        }
    } else {
        _PackFileData* inst = new _PackFileDataRawFile();
        unsigned n2 = g_0x00809924;
        if (n2 < 0x40) {
            g_0x00809520[n2].a = (int)g_0x00628d70;   // 0x00628d70
            g_0x00809520[n2].b = 0x41e;
            g_0x00809924 = n2 + 1;
        }
        if (!inst) __verify(0, "There was an error allocating memory.", strings_NewPackFileDataRawFile0);   // 0x00564c00; 0x00608ca0; 0x00628e14
        newPackFS = inst;
        inst->file = fh;
        inst->fileSize = ((int)_filelength(fh));  // 0x005c96b4
    }

    bool success;
    if (newPackFS != 0) {
        if ((int)newPackFS->readBlock() > 0) {   // the virtual call (was newPackFS->vtbl->fn0(newPackFS))
            newPackFS->field_200c = 0;
            newPackFS->field_2010 = 0;
            SharedString* q = &newPackFS->field_2018;
            (((Holder_4d6ac6*)q)->*(SP* (Holder_4d6ac6::*)(SP))&Holder_4d6ac6::assignReference)(filePathStr);   // 0x004d6ac6 (re-typed: the caller's SP argument kept)
            q->m_flag = (int)flags;
            *outPackFS = (PackFS*)newPackFS;
            goto setok;
setok:
            success = true;
            goto done;
        }
        delete newPackFS;
    }
    success = false;
done:
    return success;
}
