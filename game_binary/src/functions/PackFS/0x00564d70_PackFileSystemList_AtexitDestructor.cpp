// 0x00564d70 PackFileSystemList_AtexitDestructor
// Source shape: /Ot turns the refCount decrement into `mov r,[mem]; dec r; test r,r; mov [mem],r`, not `dec [mem]`, as in
// CEditWnd::HandleLButtonUp 0x005a3740.
#pragma optimize("t", on)

struct Obj_564d70 {
    virtual ~Obj_564d70();
    int refCount;
};

extern "C" Obj_564d70* g_PackFileSystemList;   // 0x0080995c

extern "C" void PackFileSystemList_AtexitDestructor()   // 0x00564d70
{
    if (g_PackFileSystemList) {   // 0x0080995c
        Obj_564d70* victim = g_PackFileSystemList;   // 0x0080995c
        g_PackFileSystemList->refCount = g_PackFileSystemList->refCount - 1;   // 0x0080995c
        if (victim->refCount == 0)
            delete victim;
    }
}
