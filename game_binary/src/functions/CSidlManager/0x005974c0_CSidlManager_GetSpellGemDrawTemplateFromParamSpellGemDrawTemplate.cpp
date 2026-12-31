// CSidlManager::GetSpellGemDrawTemplateFromParamSpellGemDrawTemplate (0x005974c0) -- the template: the parameter's name and its animations (by XML id)
// (MMOBUGS EQClasses.h:3974 and Mac: GetSpellGemDrawTemplateFromParamSpellGemDrawTemplate(const CParamSpellGemDrawTemplate&) const)
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CSpellGemDrawTemplate.h"
#include "CParamSpellGemDrawTemplate.h"

CSpellGemDrawTemplate CSidlManager::GetSpellGemDrawTemplateFromParamSpellGemDrawTemplate(const CParamSpellGemDrawTemplate& p) const   // 0x005974c0
{
    CSpellGemDrawTemplate cs;
    cs.Name = p.ItemName;   // 0x00576140
    cs.Background = FindAnimation(p.Background);   // 0x0059b270
    cs.Holder = FindAnimation(p.Holder);   // 0x0059b270
    cs.Highlight = FindAnimation(p.Highlight);   // 0x0059b270
    return cs;
}
