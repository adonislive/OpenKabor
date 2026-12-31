#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// operator delete 0x005c63b3 (the C++ deallocation function)
void __cdecl operator delete(void* p);


#pragma optimize("t", on)





#include "CXWndManager.h"
#include "CSidlManager.h"
#include "CTextureFont.h"

// 0x0059de80 CXWndManager::~CXWndManager (Mac, MMOBUGS EQClasses.h:5135 virtual ~CXWndManager()): destroys every window
// (DestroyAllWindows 0x0059dfc0), deletes its fonts and, when it made it, the CSidlManager
CXWndManager::~CXWndManager()   // 0x0059de80
{
    DestroyAllWindows();   // 0x0059dfc0

    for (int i = 0; i < Fonts.count; i++) {
        CTextureFont* w = Fonts[i];
        if (w)
            delete w;
    }

    Fonts.~ArrayClass<CTextureFont*>();

    if (OwnsSidlManager && g_pSidlManager)   // 0x00809dbc
        delete g_pSidlManager;   // 0x00809dbc
    g_pSidlManager = 0;   // 0x00809dbc
}

#pragma optimize("", on)
