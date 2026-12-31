struct Node;
struct iterator;   // 0x00566750 findNode return type (the definer's struct iterator)
struct stub_005656d0 { void initializeStringIfEmpty(); };   // 0x005656d0; definer's declaration (?initializeStringIfEmpty@stub_005656d0@@QAEXXZ)
struct RedBlackTree { void* removeNode(void* resultPtr, Node* nodeToRemove); iterator findNode(unsigned int* key); };   // 0x00566100; definer's declarations (?removeNode@RedBlackTree@@QAEPAXPAXPAUNode@@@Z; ?findNode@RedBlackTree@@QAE?AUiterator@@PAI@Z 0x00566750)
// 0x00565510 PackFS::removeFileSystem

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);
extern "C" CRITICAL_SECTION g_0x00809930;

struct DataObj;
class stub_0x00567cb0 {   // definer's declaration (?getObjectDataPointer@stub_0x00567cb0@@QAEHXZ, 0x00567cb0)
public:
    int getObjectDataPointer();   // 0x00567cb0
};
struct SP_t;   // 0x00567cc0 definer's parameter type

#pragma optimize("t", on)   // (placement): from before Ref, so the SP / FilePath dtor copies inline Release as the binary's 0x00567c90
struct Ref {
    virtual void destroy(int) = 0;   // vtable[0] @0
    int refCount;                    // @4
    DataObj* data;                   // @8
    void AddRef() { int rc = refCount; refCount = rc + 1; }
    void Release() { if (--refCount == 0) { if (this) destroy(1); } }
};

struct SP {
    Ref* block;
    SP(Ref* const& b) { block = b; if (block) block->AddRef(); }
    SP(const SP& o) { Ref* p = o.block; block = p; if (p) ++p->refCount; }
    ~SP();
    DataObj* getObjectDataPointer() const;   // 0x00567cb0; getObjectDataPointer (external)
    DataObj* get() const { return block->data; }
};

inline SP::~SP() { if (block) block->Release(); }

struct DataObj {
    char pad[0xc];
    SP field_c;       // @0xc
    SP field_10;      // @0x10
};

struct SP_upd_t {
    Ref* ptr;
    SP_upd_t* assignSharedPointer(SP_t src);   // 0x00567cc0 updateReferenceCount (definer's declaration ?assignSharedPointer@SP_upd_t@@QAEPAU1@USP_t@@@Z)
};
extern "C" SP_upd_t g_PackFileSystemList;     // 0x0080995c

struct RBNode {
    char pad[0x10];
    Ref* fsRef;       // @0x10 = node[4]
};
extern "C" RBNode* g_0x0080994c;      // RBTree nil sentinel

struct RBTree {
    void* removeNode(RBNode** resultPtr, RBNode* node);   // 0x00566100; removeNode (external)
};
extern "C" RBTree g_PackFileSystems;   // 0x00809948

struct FilePath {
    Ref* pData;       // field_0
    int m_flag;       // field_4
    void initializeStringIfEmpty();   // 0x005656d0; initializeStringIfEmpty (external)
    ~FilePath() { if (pData) pData->Release(); }
};

struct PackFS { void removeFileSystem(FilePath path); };   // 0x00565510
void PackFS::removeFileSystem(FilePath path)   // 0x00565510
{
    EnterCriticalSection(&g_0x00809930);
    ((stub_005656d0*)(&path))->initializeStringIfEmpty();   // 0x005656d0
    RBNode* node;
    {
        RBNode* tmp;
        int key = path.m_flag;
        node = *(((RedBlackTree*)&g_PackFileSystems)->*(RBNode** (RedBlackTree::*)(RBNode**, int*))&RedBlackTree::findNode)(&tmp, &key);   // 0x00809948; 0x00566750 (definer returns struct iterator by value and takes unsigned int*)
    }
    if (g_0x0080994c != node) {
    SP fs(node->fsRef);
    if (fs.get()->field_10.block != 0) {
        (((SP_upd_t*)&((DataObj*)((stub_0x00567cb0*)&((DataObj*)((stub_0x00567cb0*)&fs)->getObjectDataPointer())->field_10)->getObjectDataPointer())->field_c)->*(void (SP_upd_t::*)(SP))&SP_upd_t::assignSharedPointer)( ((DataObj*)((stub_0x00567cb0*)&fs)->getObjectDataPointer())->field_c );   // 0x00567cb0 x3, 0x00567cc0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    } else {
        ((&g_PackFileSystemList)->*(void (SP_upd_t::*)(SP))&SP_upd_t::assignSharedPointer)( ((DataObj*)((stub_0x00567cb0*)&fs)->getObjectDataPointer())->field_c );   // 0x0080995c; 0x00567cc0, 0x00567cb0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }
    if (fs.get()->field_c.block != 0) {
        (((SP_upd_t*)&((DataObj*)((stub_0x00567cb0*)&((DataObj*)((stub_0x00567cb0*)&fs)->getObjectDataPointer())->field_c)->getObjectDataPointer())->field_10)->*(void (SP_upd_t::*)(SP))&SP_upd_t::assignSharedPointer)( ((DataObj*)((stub_0x00567cb0*)&fs)->getObjectDataPointer())->field_10 );   // 0x00567cb0 x3, 0x00567cc0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }
    {
        RBNode* found;
        ((RedBlackTree*)(&g_PackFileSystems))->removeNode(&found, (Node*)(node));   // 0x00809948; 0x00566100
    }
    }
    LeaveCriticalSection(&g_0x00809930);
}
#pragma optimize("", on)
