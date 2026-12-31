// CSidlManager::GetSliderDrawTemplateFromParamSliderDrawTemplate (0x0059a330) -- the template: the thumb (the parameter's
// button draw template, +0x20), three animations (by XML id), the name
// (MMOBUGS EQClasses.h:3973 and Mac: GetSliderDrawTemplateFromParamSliderDrawTemplate(const CParamSliderDrawTemplate&) const; the
// returned copy's button template is copied out of line: 0x0059a4c0)
#include "CSidlManager.h"
#include "CSliderDrawTemplate.h"
#include "CParamSliderDrawTemplate.h"
#include "CParamButtonDrawTemplate.h"
#pragma optimize("t", on)

// Link-steering item, NOT recovered source: never called, never emitted. Its body makes
// VC6 define CButtonDrawTemplate's implicit copy ctor before the main defines ~CSliderDrawTemplate, so the two out-of-line
// copies come after the main in eqgame's order (0x0059a4c0 copy ctor, then 0x0059a530 dtor).
inline void tu_context_0059a330_1(const CButtonDrawTemplate& b) { CButtonDrawTemplate c(b); }

CSliderDrawTemplate CSidlManager::GetSliderDrawTemplateFromParamSliderDrawTemplate(const CParamSliderDrawTemplate& p) const   // 0x0059a330
{
    CSliderDrawTemplate slider;
    slider.Thumb = GetButtonDrawTemplateFromParamButtonDrawTemplate(p.Thumb);   // 0x00597220
    slider.Background = FindAnimation(p.Background); // 0x0059b270
    slider.EndCapLeft = FindAnimation(p.EndCapLeft); // 0x0059b270
    slider.EndCapRight = FindAnimation(p.EndCapRight); // 0x0059b270
    slider.Name = p.ItemName;                       // 0x00576140
    return slider;
}
#pragma optimize("", on)
