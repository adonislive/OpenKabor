#include "CContextMenuManager.h"

#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x0056e510 CSidlScreenWnd::Init1, Mac's and MMOBUGS's second Init overload (MMOBUGS's define CSidlScreenWnd__Init1). It keeps the
// name Init1: renamed Init, the build reads 0 of 4 (with the old and the new parameter types). A single-file
// compile shows why: with that Init overload pair in CSidlScreenWnd.h, CTrackingWnd's ctor 0x00437f45 compiles to 0x352 bytes, not 0x350.
// SEH frame, CXStr by-value, inline ArrayClass2 helper
#include "Interlocked.h"

#pragma optimize("ty", on)
#pragma optimize("y", off)


// field_120 (+0x120) is INIStorageName; its assignment helper struct was replaced by CXStr::operator=

#include "CSidlScreenWnd.h"

void CSidlScreenWnd::Init1(CXWnd* parent, CXStr str, int enableIniStorage, char* iniStorageName)   // 0x0056e510
{
    ArrayClass2_int* arr = &RuntimeTypes;   // laid out as ArrayClass2<int> (CXWnd.h), so its Assure 0x005706f0 / GetElementRefIdx 0x00591cd0 are ArrayClass2<int>'s
    int idx = arr->PageTable.Count;
    if (idx >= 0) {
        ((ArrayClass2<int>*)(arr))->Assure(idx + 1);
        if (arr->Valid) {
            arr->PageTable.Count = idx + 1;
        }
        if (arr->Valid) {
            int* val = &((ArrayClass2<int>*)(arr))->GetElementRefIdx(idx);   // 0x00591cd0 (ArrayClass2.h, as Assure above)
            *val = 14;
        }
    }

    SidlPiece = 0;
    FirstVScrollChild = 0;
    SetScreen(str);

    WindowStyleFlags |= 0x800;
    Fades = 1;
    IniVisible = 1;
    EnableINIStorage = enableIniStorage;
    IniResolutionX = 0x280;
    IniResolutionY = 0x1e0;

    if (iniStorageName) {
        INIStorageName = iniStorageName;
    } else {
        INIStorageName = str;
    }

    if (!(WindowStyleFlags & 0x200)) {
        EnableINIStorage &= ~2;
    }

    ContextMenu = 0xfffffffe;

    if (g_pContextMenuManager) {
        int v;
        if (parent == 0) {
            v = g_pContextMenuManager->DefaultMenuIndex;
        } else {
            v = -1;
        }
        ContextMenu = v;
    }

    LoadIniInfo();
}
