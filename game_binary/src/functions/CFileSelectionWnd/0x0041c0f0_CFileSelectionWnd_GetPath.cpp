
// 0x0041c0f0 CFileSelectionWnd_GetPath

// MMOBUGS's list's name only (EQClasses.h:1908, unsigned long GetPath(IShellFolder*, _ITEMIDLIST*, bool, CXStr&); ours keeps
// int, char and CXStr*); ours: the free __stdcall getShellFolderPath, which its callers already reached with this in ECX. The
// folder item's in-folder display name, or with the flag its parsing name, into output; returns 1 when the name's kind is
// unknown. Callers: the constructor 0x0041af9a, MakeFilePath 0x0041b3ae, GoSubdirectory 0x0041b9e4, DirectoryEmpty
// 0x0041bb6b, UpdateFileList 0x0041bd2d.
extern "C" const char g_0x0062ffe0[];

#include "CXStr.h"
#include "CFileSelectionWnd.h"

struct STRRET_st {
    int uType;
    union {
        unsigned short* pOleStr;
        int   uOffset;
        char  cStr[260];
    };
};

struct IShellFolder;
struct IShellFolderVtbl {
    void* QueryInterface; void* AddRef; void* Release; void* ParseDisplayName;
    void* EnumObjects; void* BindToObject; void* BindToStorage; void* CompareIDs;
    void* CreateViewObject; void* GetAttributesOf; void* GetUIObjectOf;
    void (__stdcall *GetDisplayNameOf)(IShellFolder*, int, unsigned int, STRRET_st*);
};

struct IShellFolder {
    IShellFolderVtbl* vtbl;
};

int CFileSelectionWnd::GetPath(IShellFolder* pSF, int pidl, char fParsing, CXStr* output)   // 0x0041c0f0
{
    int err = 0;
    STRRET_st sr;

    *output = g_0x0062ffe0;

    if (fParsing) {
        pSF->vtbl->GetDisplayNameOf(pSF, pidl, 0x8000, &sr);
    } else {
        pSF->vtbl->GetDisplayNameOf(pSF, pidl, 1, &sr);
    }

    switch (sr.uType) {
        case 0: {
            CXStr temp(sr.pOleStr);   // CXStr(const wchar_t*) 0x00576030
            *output = temp;
            break;
        }
        case 2:   // written before case 1: case 1 then jumps into this case's operator= call, as in the binary
            *output = sr.cStr;
            break;
        case 1: {
            int sum = sr.uOffset;
            sum += pidl;
            *output = (const char*)sum;
            break;
        }
        default:
            err = 1;
            break;
    }
    return err;
}
