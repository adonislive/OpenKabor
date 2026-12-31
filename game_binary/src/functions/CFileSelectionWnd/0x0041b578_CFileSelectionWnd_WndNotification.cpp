#include "CSidlScreenWnd.h"
#include "CFileSelectionWnd.h"
#include "CComboWnd.h"
// 0x0041b578 CFileSelectionWnd_WndNotification 1132B
// __thiscall, this=ESI, RET 0xc (3 params), SEH __EH_prolog (cookie 0x5d8ee4)
#include "Interlocked.h"


extern "C" __declspec(dllimport) int __stdcall SHGetMalloc(void** ppMalloc);

#include "CXStr.h"
#include "CListWnd.h"
#include "CEditWnd.h"
#include "CButtonWnd.h"

struct IMallocVtbl;
struct IMalloc { IMallocVtbl* vtbl; };
struct IMallocVtbl {
    void* QueryInterface;
    void* AddRef;
    int  (__stdcall* Release)(IMalloc*);          // +8
    void* Alloc;
    void* Realloc;
    void (__stdcall* Free)(IMalloc*, void*);      // +0x14
};

struct IShellFolderVtbl;
struct IShellFolder { IShellFolderVtbl* vtbl; };
struct IShellFolderVtbl {
    void* QueryInterface;       // 0
    void* AddRef;               // 4
    int  (__stdcall* Release)(IShellFolder*);     // +8
    void* ParseDisplayName;     // 0xc
    void* EnumObjects;          // 0x10
    void* BindToObject;         // 0x14
    void* BindToStorage;        // 0x18
    void* CompareIDs;           // 0x1c
    void* CreateViewObject;     // 0x20
    int  (__stdcall* GetAttributesOf)(IShellFolder*, unsigned int, int*, unsigned int*); // +0x24
};






int CFileSelectionWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0041b578
{
    if (msg == 0xd) {
        if (sender == Entry) {
            if (FileList) FileList->ClearAllSel();
            UpdateButtons(); // 0x0041ba6a
            return 0;
        }
    }
    else if (msg == 6) {
        if (sender == Entry) {
            CXStr text = Entry->GetWindowTextA();
            if (OK != 0 && OK->IsEnabled != 0) {
                Name = "nofileselected";   // CXStr::operator=(const char*) 0x00576190; 0x005fcf1c
                Name = MakeFilePath(text);   // 0x0041b3ae; CXStr::operator=(const CXStr&) 0x00576140
                Callback(1); // 0x0041b382
            }
            return 0;
        }
    }
    else if (msg == 1) {
        if (sender == UpButton) {
            if (HistoryCount > 0) {
                IMalloc* pMalloc;
                SHGetMalloc((void**)&pMalloc);
                CurFolder->vtbl->Release(CurFolder);
                pMalloc->vtbl->Free(pMalloc, (void*)Pidls[HistoryCount]);   // left on purpose: Pidls are int (the reason is on their declaration, include/CFileSelectionWnd.h)
                HistoryCount--;
                CurFolder = Folders[HistoryCount];
                Path = History[HistoryCount];   // CXStr::operator=(const CXStr&) 0x00576140
                pMalloc->vtbl->Release(pMalloc);
                UpdateFileList();   // 0x0041bd2d
                UpdateButtons(); // 0x0041ba6a
                return 0;
            }
            return 0;
        }
        else if (sender == DirHistory) {
            int choice = DirHistory->GetCurChoice(); // 0x005a18a0
            if (choice != HistoryCount) {
                IMalloc* pMalloc;
                SHGetMalloc((void**)&pMalloc);
                for (int i = HistoryCount; i > choice; i--) {
                    Folders[i]->vtbl->Release(Folders[i]);
                    pMalloc->vtbl->Free(pMalloc, (void*)Pidls[i]);   // left on purpose: Pidls are int (the reason is on their declaration, include/CFileSelectionWnd.h)
                }
                HistoryCount = choice;
                CurFolder = Folders[choice];
                Path = History[choice];   // CXStr::operator=(const CXStr&) 0x00576140
                pMalloc->vtbl->Release(pMalloc);
                UpdateFileList();   // 0x0041bd2d
                UpdateButtons(); // 0x0041ba6a
            }
        }
        else if (sender == OK) {
            Name = "nofileselected";   // CXStr::operator=(const char*) 0x00576190; 0x005fcf1c
            if (Entry != 0) {
                CXStr text = Entry->GetWindowTextA();
                Name = MakeFilePath(text);   // 0x0041b3ae; CXStr::operator=(const CXStr&) 0x00576140
            }
            Callback(1); // 0x0041b382
            return 0;
        }
        else if (sender == Cancel) {
            Callback(0); // 0x0041b382
            return 0;
        }
        else if (sender == FileList) {
            int sel = FileList->GetCurSel();
            CXStr itemText = FileList->GetItemText(sel, 0);
            if ((short)itemText.GetUnicode(0) != 0x5b) {
                Entry->SetWindowTextA(itemText);
            }
            UpdateButtons(); // 0x0041ba6a
        }
    }
    else if (msg == 4) {
        if (sender == FileList) {
            int itemData;
            unsigned int flags;
            itemData = FileList->GetItemData((int)data);
            flags = 0x20000000;
            CurFolder->vtbl->GetAttributesOf(
                CurFolder, 1, &itemData, &flags);
            if ((flags & 0x20000000) != 0) {
                GoSubdirectory(itemData); // 0x0041b9e4
                FileList->RemoveString((int)data);
                UpdateFileList();   // 0x0041bd2d
                UpdateButtons(); // 0x0041ba6a
                return 0;
            }
            Name = MakeFilePath(FileList->GetItemText((int)data, 0));   // 0x0041b3ae; CListWnd::GetItemText 0x00578ed0; CXStr::operator=(const CXStr&) 0x00576140
            Callback(1); // 0x0041b382
            return 0;
        }
    }
    else if (msg == 9) {
        Callback(0); // 0x0041b382
    }
    return CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
