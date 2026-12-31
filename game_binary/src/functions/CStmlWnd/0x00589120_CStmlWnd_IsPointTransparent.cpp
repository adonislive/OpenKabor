#include "CStmlWnd.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00589120 CStmlWnd::IsPointTransparent (Mac, MMOBUGS IsPointTransparent(CXPoint) const; slot 57): false; CButtonWnd's slot 57 folds
// on it (below)


// 0x00589120
bool CStmlWnd::IsPointTransparent(int a, int b)
{
    return false;
}

#include "CButtonWnd.h"
bool CButtonWnd::IsPointTransparent(int x, int y)   // CButtonWnd vtable 0x005eaf00 slot 57 = 0x00589120: the same code (return 0), folded (compiler_generated.txt fold line)
{
    return false;
}
