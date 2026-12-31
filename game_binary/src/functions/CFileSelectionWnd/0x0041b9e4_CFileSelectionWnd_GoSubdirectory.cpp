struct _GUID; extern const _GUID g_0x005e9018;   // IID_IShellFolder (.rdata, const; the SDK GUID, was const int[])
#include "CFileSelectionWnd.h"

// 0x0041b9e4 CFileSelectionWnd_GoSubdirectory
// MMOBUGS's list's name only (EQClasses.h:1910, void GoSubdirectory(_ITEMIDLIST*)); ours: AddFolderToHistory. It binds to the
// clicked folder and pushes it on the folder history: the folder, its path (GetPath 0x0041c0f0) and the item id.
// Caller: WndNotification 0x0041b578.

#include "CXStr.h"
struct IShellFolder {
    struct VTBL {
        int (__stdcall *QueryInterface)(IShellFolder*, int*, int*);
        int (__stdcall *AddRef)(IShellFolder*);
        int (__stdcall *Release)(IShellFolder*);
        int (__stdcall *ParseDisplayName)(IShellFolder*, int, int, void*, int*, int*, int*);
        int (__stdcall *EnumObjects)(IShellFolder*, int, int, int*);
        int (__stdcall *BindToObject)(IShellFolder*, int pidl, int, int* iid, int* ppv);
    } *vtbl;
};



#pragma optimize("y", off)
void CFileSelectionWnd::GoSubdirectory(int pidl)   // 0x0041b9e4
{
    int ppv = 0;
    IShellFolder* pFolder = CurFolder;
    int hr = pFolder->vtbl->BindToObject(pFolder, pidl, 0, (int*)&g_0x005e9018, &ppv);
    if (hr >= 0) {
        ++HistoryCount;
        GetPath(CurFolder, pidl, 0, &Path);   // 0x0041c0f0
        int c = HistoryCount;
        CurFolder = (IShellFolder*)ppv;   // ppv: BindToObject's int out parameter
        Folders[c] = (IShellFolder*)ppv;
        int c2 = HistoryCount;
        History[c2] = Path; // 0x00576140
        int c3 = HistoryCount;
        Pidls[c3] = pidl;
    }
}
#pragma optimize("", on)
