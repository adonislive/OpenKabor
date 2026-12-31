// CSidlManager::CreateTAFrameDrawFromSidlFrame (0x00599c60) -- the frame draw: the parameter's name, its 13 pieces (by XML
// id) and its four values; an unnamed one for no parameter
// (MMOBUGS EQClasses.h:3976 and Mac: CreateTAFrameDrawFromSidlFrame(const CParamFrameTemplate*) const)
extern "C" {
    extern char g_0x0062ffe0;   // defined in EQ_Main_data.cpp
}
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CTAFrameDraw.h"
#include "CParamFrameTemplate.h"   // the parameter's class

CTAFrameDraw CSidlManager::CreateTAFrameDrawFromSidlFrame(const CParamFrameTemplate* param) const   // 0x00599c60
{
    if (param == 0) {
        return CTAFrameDraw(CXStr((const char*)&g_0x0062ffe0));
    } else {
        CTAFrameDraw bd(param->ItemName);
        CTextureAnimation* colors[13];
        colors[0]  = FindAnimation(param->TopLeft); // 0x0059b270
        colors[1]  = FindAnimation(param->Top); // 0x0059b270
        colors[2]  = FindAnimation(param->TopRight); // 0x0059b270
        colors[3]  = FindAnimation(param->RightTop); // 0x0059b270
        colors[4]  = FindAnimation(param->Right); // 0x0059b270
        colors[5]  = FindAnimation(param->RightBottom); // 0x0059b270
        colors[6]  = FindAnimation(param->BottomRight); // 0x0059b270
        colors[7]  = FindAnimation(param->Bottom); // 0x0059b270
        colors[8]  = FindAnimation(param->BottomLeft); // 0x0059b270
        colors[9]  = FindAnimation(param->LeftTop); // 0x0059b270
        colors[10] = FindAnimation(param->Left); // 0x0059b270
        colors[11] = FindAnimation(param->LeftBottom); // 0x0059b270
        colors[12] = FindAnimation(param->Middle); // 0x0059b270
        bd.OverlapLeft = param->OverlapLeft;
        bd.OverlapTop = param->OverlapTop;
        bd.OverlapRight = param->OverlapRight;
        bd.OverlapBottom = param->OverlapBottom;
        bd.Set(colors);                                 // 0x005a4ea0
        return bd;
    }
}
#pragma optimize("", on)
