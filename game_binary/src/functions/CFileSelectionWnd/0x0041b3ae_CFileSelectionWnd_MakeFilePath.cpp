#include "CFileSelectionWnd.h"
// 0x0041b3ae CFileSelectionWnd_MakeFilePath
// MMOBUGS's list's name (EQClasses.h:1911), by elimination: of that list's 15 CFileSelectionWnd names, this body is left with
// MakeFilePath and GetSelectedFileCount (no function of ours has it), and it makes a file path. The list's signature is void (void); ours takes the file
// name and returns the full path. Mac and PPC have no CFileSelectionWnd. Ours: getFilePathString. The name as given if it has
// ':', else under the current folder: the special folder CSIDL 0x11 while there is no history, else the folder's path
// (GetPath 0x0041c0f0). Caller: WndNotification 0x0041b578 (three calls).
// The Compare argument is an implicit char* -> const CXStr& conversion (temporary built by CXStr(const char*) 0x00575f30).

#include "Interlocked.h"

extern "C" {
    extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
    __declspec(selectany) char g_0x005fcf10 = 0x5c;     // "\\"
    __declspec(dllimport) int __stdcall SHGetSpecialFolderPathA(int hwnd, char* path, int csidl, int fCreate);
    char* __cdecl strcat(char* dst, const char* src);
}

#include "CXStr.h"
#include "EQMisc.h"   // g_HWnd, the viewport
struct IShellFolder;   // the definer's parameter type

#pragma optimize("y", off)
// 0x0041b3ae
CXStr CFileSelectionWnd::MakeFilePath(CXStr param)   // 0x0041b3ae
{
    CXStr result("error");   // 0x005fcf14
    int outIdx;

    if (param.Find(':', outIdx)) {   // 0x00578250
        result = param;
    } else if (HistoryCount == 0) {
        char buf[260];
        SHGetSpecialFolderPathA(g_HWnd, buf, 0x11, 0);
        strcat(buf, &g_0x005fcf10);
        strcat(buf, (char*)param);
        result = buf;
    } else {
        GetPath(Folders[HistoryCount - 1], Pidls[HistoryCount], 1, &result);   // 0x0041c0f0
        char* sep = &g_0x005fcf10;
        char needsSep = (result.Right(1).Compare(sep, 0) != 0);
        if (needsSep) {
            result += CXStr((const char*)sep);
        }
        result += param;
    }
    return result;
}
#pragma optimize("", on)
