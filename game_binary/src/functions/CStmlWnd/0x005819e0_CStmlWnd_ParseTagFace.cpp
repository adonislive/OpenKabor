#include "CXWndManager.h"

// 0x005819e0 CStmlWnd::ParseTagFace (MMOBUGS ParseTagFace(CXStr&, const CTextureFont**) const)
#include "Interlocked.h"

#pragma optimize("t", on)

#include "CXStr.h"



#include "CStmlWnd.h"
void CStmlWnd::ParseTagFace(CXStr fontName, const CTextureFont** resultFont) const   // 0x005819e0
{
    if (g_pCXWndManager) {   // 0x00809db4
        *resultFont = g_pCXWndManager->GetFont(*(CXStr*)&((*(CXStr*)&fontName))); // 0x00809db4; 0x005a0f40
    }
}
