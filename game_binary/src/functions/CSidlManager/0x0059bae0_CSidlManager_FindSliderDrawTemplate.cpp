// CSidlManager::FindSliderDrawTemplate(CXStr) (0x0059bae0) -- the slider draw template of that name
// (MMOBUGS EQClasses.h:3971 and Mac: FindSliderDrawTemplate(CXStr) const)
#include "CSidlManager.h"
#include "CSliderDrawTemplate.h"   // Name
#pragma optimize("t", on)

CSliderDrawTemplate* CSidlManager::FindSliderDrawTemplate(CXStr name) const   // 0x0059bae0
{
    if (name.rep == 0)
        goto do_invalid;
    if (*(int*)(name.rep + 8) == 0) {
do_invalid:
        return 0;
    }
    {
        for (int i = 0; i < SliderDrawTemplates.count; i++) {
            if (SliderDrawTemplates[i]->Name.operator==(name))   // 0x00576a70
                return SliderDrawTemplates[i];
        }
    }
    return 0;
}
