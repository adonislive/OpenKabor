// CSidlManager::GetRectFromParamPointSize (0x005971a0) -- the rectangle at the point, of the size
// (MMOBUGS EQClasses.h:3987 and Mac: static GetRectFromParamPointSize(const CParamPoint&, const CParamSize&))
#pragma optimize("ta", on)
#include "CSidlManager.h"
#include "CXPoint.h"
#include "CXSize.h"
#include "CXRect.h"

CXRect __cdecl CSidlManager::GetRectFromParamPointSize(const CParamPoint& pos, const CParamSize& size)   // 0x005971a0
{
    CXSize sz;
    CXPoint ps;
    sz = GetSizeFromParamSize(size), ps = GetPointFromParamPoint(pos);   // 0x00597180 x2
    sz.cx += ps.x;
    sz.cy += ps.y;
    return CXRect(ps.x, ps.y, sz.cx, sz.cy);
}
