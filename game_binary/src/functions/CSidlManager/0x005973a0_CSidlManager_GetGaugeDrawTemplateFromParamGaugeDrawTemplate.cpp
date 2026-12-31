// CSidlManager::GetGaugeDrawTemplateFromParamGaugeDrawTemplate (0x005973a0) -- the template: the parameter's name and its animations (by XML id)
// (MMOBUGS EQClasses.h:3966 and Mac: GetGaugeDrawTemplateFromParamGaugeDrawTemplate(const CParamGaugeDrawTemplate&) const)
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CGaugeDrawTemplate.h"
#include "CParamGaugeDrawTemplate.h"

CGaugeDrawTemplate CSidlManager::GetGaugeDrawTemplateFromParamGaugeDrawTemplate(const CParamGaugeDrawTemplate& p) const   // 0x005973a0
{
    CGaugeDrawTemplate cs;
    cs.Name = p.ItemName;   // 0x00576140
    cs.Background = FindAnimation(p.Background);   // 0x0059b270
    cs.Fill = FindAnimation(p.Fill);   // 0x0059b270
    cs.Lines = FindAnimation(p.Lines);   // 0x0059b270
    cs.LinesFill = FindAnimation(p.LinesFill);   // 0x0059b270
    cs.EndCapLeft = FindAnimation(p.EndCapLeft);   // 0x0059b270
    cs.EndCapRight = FindAnimation(p.EndCapRight);   // 0x0059b270
    return cs;
}
