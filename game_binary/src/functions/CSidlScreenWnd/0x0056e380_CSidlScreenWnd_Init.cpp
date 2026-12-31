#include "CContextMenuManager.h"

#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x0056e380 CSidlScreenWnd::Init (Mac, MMOBUGS; our earlier name InitializeScreen)
// SEH frame, CXStr by-value, CXRect by-value, MoveAndInvalidate
// The same shape as 0x0056e510, the other Init
#include "Interlocked.h"

#pragma optimize("ty", on)
#pragma optimize("y", off)

#include "CSidlScreenWnd.h"

// CXRect passed by value to MoveAndInvalidate

// field_120 (+0x120) is INIStorageName; its assignment helper struct was replaced by CXStr::operator=


void CSidlScreenWnd::Init(CXWnd* parent, unsigned int xmlIndex, CXRect rect, CXStr str, int opacity, char* pKeyBindStr)   // 0x0056e380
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

    Fades = 1;
    WindowStyleFlags |= 0x800;
    IniResolutionX = 0x280;
    IniResolutionY = 0x1e0;
    MoveAndInvalidate(rect);

    XMLIndex = xmlIndex;
    IniVisible = 1;
    EnableINIStorage = opacity;

    if (pKeyBindStr) {
        INIStorageName = pKeyBindStr;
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
