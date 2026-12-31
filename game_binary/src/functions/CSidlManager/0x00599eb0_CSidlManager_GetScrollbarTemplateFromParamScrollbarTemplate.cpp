// 0x00599eb0 CSidlManager::GetScrollbarTemplateFromParamScrollbarTemplate (MMOBUGS EQClasses.h:3970 and Mac:
// GetScrollbarTemplateFromParamScrollbarTemplate(const CParamScrollbarDrawTemplate&) const): the template: both buttons (0x00597220)
// and the thumb (0x00599c60) from the parameter's templates, the middle tint (GetD3DCOLOR 0x005971f0), the middle texture
// (FindTexture 0x0059b8e0, when found) and the parameter's name
#include "CSidlManager.h"
#pragma optimize("t", on)   // before CScrollbarTemplate.h: its inline dtor's out-of-line copy 0x00570b10 compiles /Ot
#include "CScrollbarTemplate.h"
#include "CParamScrollbarDrawTemplate.h"

#pragma optimize("t", on)
// 0x00599eb0
CScrollbarTemplate CSidlManager::GetScrollbarTemplateFromParamScrollbarTemplate(const CParamScrollbarDrawTemplate& p) const
{
    CScrollbarTemplate t;
    t.DownButton = GetButtonDrawTemplateFromParamButtonDrawTemplate(p.DownButton);   // 0x00597220
    t.UpButton = GetButtonDrawTemplateFromParamButtonDrawTemplate(p.UpButton);   // 0x00597220
    t.Thumb = CreateTAFrameDrawFromSidlFrame(&p.Thumb);                    // 0x00599c60
    t.MiddleTint = GetD3DCOLOR(p.MiddleTint);                                         // 0x005971f0
    CUITextureInfo* ti = FindTexture(p.MiddleTextureInfo);                                  // 0x0059b8e0
    if (ti)
        t.Middle = *ti;
    t.Name = p.ItemName;
    return t;
}
#pragma optimize("", on)

