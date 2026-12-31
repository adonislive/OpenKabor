#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
#pragma optimize("t", on)


#include "ArrayClass.h"   // after the pragma: ArrayClass's dtor copy (the unwind's 0x005705e0) is made under "t"
class CButtonWnd;

struct CRadioGroup {
    virtual ~CRadioGroup();   // 0x0056f480, declared only: the vptr at +0 (was int vtbl, the ctor writing 0x5eaa90 as a number)
    CXStr name;          // +4
    ArrayClass<CButtonWnd*> cont;   // +8 the buttons (AddButtonToRadioGroup 0x0056f150 adds them)
    int f18;             // +18
    CRadioGroup(CXStr labelText);
};

// 0x0056f390 CRadioGroup::CRadioGroup
CRadioGroup::CRadioGroup(CXStr labelText)
{
    // (the compiler's vptr store, ??_7CRadioGroup 0x005eaa90)
    f18 = -1;
    name = labelText;
}
