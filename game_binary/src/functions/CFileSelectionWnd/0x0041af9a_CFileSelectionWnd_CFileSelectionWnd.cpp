#include "CXWnd.h"
#include "CFileSelectionWnd.h"
struct _GUID; extern const _GUID g_0x005e9018; // IID_IShellFolder (.rdata, const; the SDK GUID, was const int[])
// 0x0041af9a CFileSelectionWnd_CFileSelectionWnd (the constructor: MMOBUGS's list; Mac and PPC have no CFileSelectionWnd; ours: InitializeFileSelectionWindow)
// __thiscall, RET 4 (1 stack param = parent), returns this in EAX
// SEH __EH_prolog (cookie 0x5d8e2b) — 3 CXStr members: m_name, m_path, m_history[128]
// Twin: CAlarmWnd_CAlarmWnd (0x00403bc2) — same 2-arg CSidlScreenWnd ctor pattern


extern "C" __declspec(dllimport) int __stdcall SHGetMalloc(void** ppMalloc);
extern "C" __declspec(dllimport) int __stdcall SHGetDesktopFolder(void** ppshf);
extern "C" __declspec(dllimport) int __stdcall SHGetSpecialFolderLocation(int hwnd, int csidl, void** ppidl);

extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CListWnd.h"
#include "EQMisc.h"   // g_HWnd, the viewport

struct IMallocVTbl;
struct IMalloc { IMallocVTbl* vtbl; };
struct IMallocVTbl {
    int (__stdcall *QueryInterface)(IMalloc*, int*, int*);
    int (__stdcall *AddRef)(IMalloc*);
    int (__stdcall *Release)(IMalloc*);
    void* (__stdcall *Alloc)(IMalloc*, int);
    void* (__stdcall *Realloc)(IMalloc*, void*, int);
    void (__stdcall *Free)(IMalloc*, void*);
};

struct IShellFolderVTbl;
struct IShellFolder { IShellFolderVTbl* vtbl; };
struct IShellFolderVTbl {
    int (__stdcall *QueryInterface)(IShellFolder*, int*, int*);
    int (__stdcall *AddRef)(IShellFolder*);
    int (__stdcall *Release)(IShellFolder*);
    int (__stdcall *ParseDisplayName)(IShellFolder*, int, int, void*, int*, int*, int*);
    int (__stdcall *EnumObjects)(IShellFolder*, int, int, int*);
    int (__stdcall *BindToObject)(IShellFolder*, int pidl, int, int* iid, int* ppv);
};



// 0x0041af9a CFileSelectionWnd_CFileSelectionWnd
CFileSelectionWnd::CFileSelectionWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("FileSelectionWnd"))   // 0x005fcefc
{
    FileList = 0;
    Entry = 0;
    DirHistory = 0;
    UpButton = 0;
    OK = 0;
    Cancel = 0;
    CallerWnd = 0;
    HistoryCount = 0;

    IMalloc* pMalloc;
    SHGetMalloc((void**)&pMalloc);

    IShellFolder* pSF;
    SHGetDesktopFolder((void**)&pSF);

    int pidl = 0;
    SHGetSpecialFolderLocation(g_HWnd, 0x11, (void**)&pidl);

    int ppv;
    pSF->vtbl->BindToObject(pSF, pidl, 0, (int*)&g_0x005e9018, &ppv);

    GetPath(pSF, pidl, 0, &Path);   // 0x0041c0f0

    CurFolder = (IShellFolder*)ppv;   // ppv: BindToObject's int out parameter
    Folders[0] = (IShellFolder*)ppv;
    History[0] = Path;
    Pidls[0] = pidl;

    pSF->vtbl->Release(pSF);
    pMalloc->vtbl->Free(pMalloc, (void*)pidl);
    pMalloc->vtbl->Release(pMalloc);

    Activated = 0;

    if (SidlPiece) {
        CreateChildren();
        FileList = (CListWnd*)GetChildItem(CXStr("FileList"));   // 0x005fcef0
        Entry = (CEditWnd*)GetChildItem(CXStr((const char*)"Entry"));   // 0x005fcee8
        DirHistory = (CComboWnd*)GetChildItem(CXStr("DirHistory"));   // 0x005fcedc
        UpButton = (CButtonWnd*)GetChildItem(CXStr("UpButton"));   // 0x005fced0
        OK = (CButtonWnd*)GetChildItem(CXStr((const char*)"OK"));   // 0x005fcecc
        Cancel = (CButtonWnd*)GetChildItem(CXStr((const char*)"Cancel"));   // 0x005fcec4
        SetZLayer(199);
        if ((int)FileList) {
            FileList->SetColors(-1, 0xffffff00, 0xff808080);
            FileList->WindowStyleFlags &= ~0x200000;
        }
    }
}
