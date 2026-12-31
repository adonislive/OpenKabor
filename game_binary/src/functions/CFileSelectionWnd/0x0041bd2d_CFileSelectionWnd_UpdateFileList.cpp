#include "CFileSelectionWnd.h"
#include "CEditWnd.h"
#include "CListWnd.h"
#include "CComboWnd.h"
// 0x0041bd2d CFileSelectionWnd_UpdateFileList — CFileSelectionWnd, member fn, ECX=this(ESI), /Os, SEH
// MMOBUGS's list's name only (EQClasses.h:1913, void UpdateFileList(void)); ours: populateFileDialogContents. It clears the
// entry box, refills the folder-history combo, then empties the file list (ClearFileList 0x0041c077) and
// refills it from the current folder, sorted (qsort 0x005c6a4b with compareFileEntries 0x0041bb27). Callers: Activate
// 0x0041b276, WndNotification 0x0041b578 (three calls).
#pragma optimize("s", on)
#include "Interlocked.h"

extern "C" int g_0x0062ffe0;   // empty string
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
int __cdecl compareFileEntries(int* firstEntry, int* secondEntry);   // compareFileEntries (qsort comparator) -- the definer's C++ declaration; 0x0041bb27

#include <stdlib.h>  // qsort (the real C runtime header)

// ---- COM ----
struct IMalloc;
struct IMallocVtbl {
    int   (__stdcall *QueryInterface)(IMalloc*, const void*, void**);
    int   (__stdcall *AddRef)(IMalloc*);
    int   (__stdcall *Release)(IMalloc*);
    void* (__stdcall *Alloc)(IMalloc*, int);
    void* (__stdcall *Realloc)(IMalloc*, void*, int);
    void  (__stdcall *Free)(IMalloc*, void*);
};
struct IMalloc { IMallocVtbl* vtbl; };

struct IEnumIDList;
struct IEnumIDListVtbl {
    int (__stdcall *QueryInterface)(IEnumIDList*, const void*, void**);
    int (__stdcall *AddRef)(IEnumIDList*);
    int (__stdcall *Release)(IEnumIDList*);
    int (__stdcall *Next)(IEnumIDList*, int, void**, int*);
};
struct IEnumIDList { IEnumIDListVtbl* vtbl; };

struct IShellFolder;
struct IShellFolderVtbl {
    int (__stdcall *QueryInterface)(IShellFolder*, const void*, void**);   // 0x00
    int (__stdcall *AddRef)(IShellFolder*);                                 // 0x04
    int (__stdcall *Release)(IShellFolder*);                                // 0x08
    int (__stdcall *ParseDisplayName)(IShellFolder*, int, void*, void*, int*, void**, int*); // 0x0c
    int (__stdcall *EnumObjects)(IShellFolder*, int, int, IEnumIDList**);   // 0x10
    int (__stdcall *BindToObject)(IShellFolder*, void*, void*, const void*, void**);  // 0x14
    int (__stdcall *BindToStorage)(IShellFolder*, void*, void*, const void*, void**); // 0x18
    int (__stdcall *CompareIDs)(IShellFolder*, int, void*, void*);          // 0x1c
    int (__stdcall *CreateViewObject)(IShellFolder*, int, const void*, void**);  // 0x20
    int (__stdcall *GetAttributesOf)(IShellFolder*, int, void**, unsigned int*);  // 0x24
};
struct IShellFolder { IShellFolderVtbl* vtbl; };

extern "C" __declspec(dllimport) int __stdcall SHGetMalloc(IMalloc**);

// ---- CXStr ----
#include "CXStr.h"

struct FileEntry {
    CXStr name;   // +0
    void* pidl;   // +4
    int   attr;   // +8
};

// ---- CXWnd (m_pathEdit at +0x140); v0ec is vtable[0xec] taking CXStr by value ----
#include "CXWnd.h"
#include "EQMisc.h"   // g_HWnd, the viewport

// ---- CComboWnd_l (+0x144) ----

// ---- CListWnd_l (+0x13c) ----


void CFileSelectionWnd::UpdateFileList()   // 0x0041bd2d
{
    int i;
    if (Entry) {
        Entry->SetWindowTextA(CXStr((const char*)&g_0x0062ffe0));
        Entry->SetFocus();   // 0x00572290
    }

    if (DirHistory) {
        DirHistory->DeleteAll();
        i = 0;
        while (i < HistoryCount) {
            DirHistory->InsertChoice(History[i]);
            i++;
        }
        DirHistory->InsertChoice(Path);
        DirHistory->SetChoice(HistoryCount);
    }

    if (FileList) {
        ClearFileList();   // 0x0041c077
        IShellFolder* sf = CurFolder;
        IEnumIDList* pEnum;
        IMalloc* pMalloc;
        SHGetMalloc(&pMalloc);
        if (sf->vtbl->EnumObjects(sf, g_HWnd, 0x60, &pEnum) < 0) {
            pMalloc->vtbl->Release(pMalloc);
            return;
        }
        void* pidl;
        int count = 0;
        void* buffer[0x2800];
        int hr = pEnum->vtbl->Next(pEnum, 1, &pidl, 0);
        if (hr == 0) {
            int hr2;
            FileEntry** pBuf = (FileEntry**)buffer;
            do {
                if (*(volatile int*)&count >= 0x2800) break;
                CXStr nameStr;
                GetPath(sf, (int)pidl, 0, &nameStr);   // 0x0041c0f0
                unsigned int rgfInOut = 0x20000000;
                sf->vtbl->GetAttributesOf(sf, 1, &pidl, &rgfInOut);
                if (rgfInOut & 0x20000000) {
                    if (DirectoryEmpty((int)sf, (int)pidl)) continue;   // 0x0041bb6b
                    nameStr.Insert(0, (char)(0x5b));
                    nameStr += CXStr(0x5d);   // CXStr::operator+=(const CXStr&) 0x005770d0
                }
                FileEntry* fe = new FileEntry;
                *pBuf = fe;
                fe->name = nameStr;
                (*pBuf)->attr = rgfInOut;
                count++;
                (*pBuf)->pidl = pidl;
                pBuf++;
            } while ((hr2 = pEnum->vtbl->Next(pEnum, 1, &pidl, 0)) == 0);
        }
        bool notDotDot;
        {
            CXStr dotdot("My Computer");   // 0x005fcf2c
            notDotDot = (Path.Compare(*(CXStr*)&dotdot, 0) != 0);
        }
        if (notDotDot) {
            qsort((void*)buffer, count, 4, (int (__cdecl*)(const void*, const void*))&compareFileEntries);  // 0x0041bb27; 0x005c6a4b; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        }
        if (count > 0) {
            FileEntry** p = (FileEntry**)buffer;
            int n = count;
            do {
                FileEntry* fe = *p;
                int idx = FileList->AddString(fe->name, ((fe->attr & 0x20000000) ? 0xff8aa400 : 0) - 1, 0, 0); // 0x005797a0
                FileList->SetItemData(idx, (int)(*p)->pidl); // 0x00579d70
                delete *p;
                p++;
            } while (--n);
        }
        pMalloc->vtbl->Release(pMalloc);
        pEnum->vtbl->Release(pEnum);
    }
}
