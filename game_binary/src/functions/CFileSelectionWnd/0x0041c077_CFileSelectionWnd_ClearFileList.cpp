// 0x0041c077 CFileSelectionWnd_ClearFileList
// MMOBUGS's list's name only (EQClasses.h:1909, void ClearFileList(void)); ours: clearFileListAndReleaseResources. It frees each
// line's item id (its item data, through the shell's IMalloc) and empties the list. Callers: Deactivate 0x0041b342,
// UpdateFileList 0x0041bd2d.
#include "CFileSelectionWnd.h"
#include "CListWnd.h"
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

extern "C" __declspec(dllimport) int __stdcall SHGetMalloc(void** ppMalloc);

void CFileSelectionWnd::ClearFileList()   // 0x0041c077
{
    if (FileList == 0) return;
    if (FileList->Lines.count > 0) {
        IMalloc* pMalloc;
        SHGetMalloc((void**)&pMalloc);
        for (int i = 0; i < FileList->Lines.count; i++) {
            unsigned int data = FileList->GetItemData(i); // 0x00578e80
            pMalloc->vtbl->Free(pMalloc, (void*)data);
        }
        pMalloc->vtbl->Release(pMalloc);
    }
    FileList->ClearAllSel(); // 0x00579cc0
    FileList->DeleteAll();
}
