// CSidlManager::GetButtonDrawTemplateFromParamButtonDrawTemplate (0x00597220) -- the template: the parameter's name and its animations (by XML id)
// (MMOBUGS EQClasses.h:3965 and Mac: GetButtonDrawTemplateFromParamButtonDrawTemplate(const CParamButtonDrawTemplate&) const)
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CButtonDrawTemplate.h"
#include "CParamButtonDrawTemplate.h"

CButtonDrawTemplate CSidlManager::GetButtonDrawTemplateFromParamButtonDrawTemplate(const CParamButtonDrawTemplate& p) const   // 0x00597220
{
    CButtonDrawTemplate cs(0);   // the inline zeroing form (CButtonDrawTemplate.h): eqgame inlines the ctor here
    cs.Name = p.ItemName;   // 0x00576140
    cs.Normal = FindAnimation(p.Normal);   // 0x0059b270
    cs.Pressed = FindAnimation(p.Pressed);   // 0x0059b270
    cs.Flyby = FindAnimation(p.Flyby);   // 0x0059b270
    cs.PressedFlyby = FindAnimation(p.PressedFlyby);   // 0x0059b270
    cs.Disabled = FindAnimation(p.Disabled);   // 0x0059b270
    cs.NormalDecal = FindAnimation(p.NormalDecal);   // 0x0059b270
    cs.PressedDecal = FindAnimation(p.PressedDecal);   // 0x0059b270
    cs.FlybyDecal = FindAnimation(p.FlybyDecal);   // 0x0059b270
    cs.PressedFlybyDecal = FindAnimation(p.PressedFlybyDecal);   // 0x0059b270
    cs.DisabledDecal = FindAnimation(p.DisabledDecal);   // 0x0059b270
    return cs;
}
