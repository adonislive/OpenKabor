// CSidlManager::GetPointFromParamPoint (0x00597180) -- the parameter's x / y (+0x1C / +0x20); and GetSizeFromParamSize, whose
// code is the same (folded at this address)
// (MMOBUGS EQClasses.h:3986 / :3988: static GetPointFromParamPoint(const CParamPoint&) / GetSizeFromParamSize(const CParamSize&))
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CXPoint.h"
#include "CXSize.h"
#include "CParamPoint.h"   // the parameter's class
#include "CParamSize.h"   // the parameter's class

CXPoint __cdecl CSidlManager::GetPointFromParamPoint(const CParamPoint& p)   // 0x00597180
{
    int y = p.Y;
    int x = p.X;
    return CXPoint(x, y);
}

CXSize __cdecl CSidlManager::GetSizeFromParamSize(const CParamSize& s)
{
    int height = s.CY;
    int width = s.CX;
    return CXSize(width, height);
}
