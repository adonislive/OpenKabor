// CFileSelectionWnd.h -- shared class header.
// Base CSidlScreenWnd (the ctor 0x0041af9a calls the CSidlScreenWnd ctor); `new 0x7d0`; vtable 0x005e5058.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CFILESELECTIONWND_H
#define CFILESELECTIONWND_H

#include "CSidlScreenWnd.h"
#include "CXStr.h"
#include "CXRect.h"

class CXWnd;
struct IShellFolder;   // the shell folder interface: each file that calls it declares its own layout (no shell header in the build)
class CListWnd;
class CEditWnd;
class CComboWnd;
class CButtonWnd;
class CFileSelectionWnd : public CSidlScreenWnd {   // vtable 0x005e5058
public:
    CFileSelectionWnd(int* parent);
    void  UpdateFileList();                                                   // 0x0041bd2d (MMOBUGS's list's name; ours: populateFileDialogContents)
    void  ClearFileList();                                                    // 0x0041c077 (MMOBUGS's list's name; ours: clearFileListAndReleaseResources)
    CXStr MakeFilePath(CXStr);                                                // 0x0041b3ae (MMOBUGS's list's name, by elimination; its signature there is void (void); ours: getFilePathString)
    void Activate(int, unsigned int);                                         // 0x0041b276 (MMOBUGS's list's name; ours: showFileSelectionDialog. Not a base virtual)
    void Callback(bool);                                                      // 0x0041b382 (MMOBUGS's list's name and type; ours: HandleFileDialogResult(unsigned char))
    void GoSubdirectory(int);                                                 // 0x0041b9e4 (MMOBUGS's list's name; ours: AddFolderToHistory)
    void UpdateButtons();                                                     // 0x0041ba6a (MMOBUGS's list's name; ours: updateFileDialogButtonStates)
    CXStr GetSelectedFile(int);                                          // 0x0041c1ac (the by-value result; MMOBUGS's list's name; ours: getFileSelectionWindowReference)
    char  DirectoryEmpty(int, int);                                           // 0x0041bb6b (MMOBUGS's list's name; ours: the free __stdcall isDirectoryExists, called with this in ECX)
    int   GetPath(IShellFolder*, int, char, CXStr*);                          // 0x0041c0f0 (MMOBUGS's list's name; ours: the free __stdcall getShellFolderPath, called with this in ECX)
    virtual void Deactivate();                                                // 0x0041b342 (override of CXWnd::Deactivate)
    virtual int WndNotification(CXWnd*, unsigned int, void*);                          // 0x0041b578 (override of CSidlScreenWnd::WndNotification)

    unsigned char Activated;         // +0x134  our local name m_flag134; Activate 0x0041b276 tests it and sets it, the ctor 0x0041af9a and Deactivate 0x0041b342 clear it
    char          Unknown135[0x3];   // +0x135  no access found
    CXWnd*        CallerWnd;         // +0x138  Activate 0x0041b276 parameter; Deactivate 0x0041b342 gives it the focus back
    CListWnd*     FileList;          // +0x13C  GetChildItem("FileList"), xml Listbox
    CEditWnd*     Entry;             // +0x140  GetChildItem("Entry"), xml Editbox
    CComboWnd*    DirHistory;        // +0x144  GetChildItem("DirHistory"), xml Combobox
    CButtonWnd*   UpButton;          // +0x148  GetChildItem("UpButton"), xml Button
    CButtonWnd*   OK;                // +0x14C  GetChildItem("OK"), xml Button
    CButtonWnd*   Cancel;            // +0x150  GetChildItem("Cancel"), xml Button
    char          Unknown154[0x4];   // +0x154  no access found
    CXStr         Name;              // +0x158  our local m_name
    IShellFolder* CurFolder;         // +0x15C  our local m_pCurFolder: the folder shown (the ctor 0x0041af9a binds the desktop's CSIDL 0x11, GoSubdirectory 0x0041b9e4 the chosen one)
    CXStr         Path;              // +0x160  our local m_path
    char          Unknown164[0x68];  // +0x164  no access found
    IShellFolder* Folders[128];      // +0x1CC  our local m_folders[128]; GoSubdirectory 0x0041b9e4 stores at HistoryCount. MakeFilePath 0x0041b3ae reads [HistoryCount - 1], which is +0x1C8 + count * 4 in the co
    CXStr         History[128];      // +0x3CC  our local m_history[128]
    int           Pidls[128];        // +0x5CC  our local m_pidls[128]. Kept int on purpose: they are ITEMIDLIST pointers, and every function that takes one has an int pidl in its link name (GoSubdirectory(int) 0x0041b9e4, GetPath(IShellFolder*, int, char, CXStr*) 0x0041c0f0); IMalloc::Free (COM, no address in eqgame) gets them as void*
    int           HistoryCount;      // +0x7CC  our local m_historyCount; the Up button is enabled while > 0

};                                                                // 0x7D0 bytes

#define g_pFileSelectionWnd    g_0x0063d698   // 0x0063d698  new CFileSelectionWnd

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CFileSelectionWnd* g_0x0063d698;   // g_pFileSelectionWnd

#endif // CFILESELECTIONWND_H
