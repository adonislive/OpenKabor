#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0056e680 CSidlScreenWnd_~CSidlScreenWnd
// SEH destructor (/Ot inline EH): array element-loop + delete + 2 CXStr FreeReps + base CXWnd dtor
// Skeleton from CGaugeWnd::~CGaugeWnd (0x005a5cc0): base-with-vdtor + CXStr member + explicit virtual-call cleanup


#pragma optimize("t", on)


#include "CSidlScreenWnd.h"
#include "CRadioGroup.h"

// RadioGroups' element i, ArrayClass<T>::operator[]'s shape (PPC): past the ends, the first element. The elements are the
// CRadioGroup objects AddButtonToRadioGroup 0x0056f150 adds (the header keeps them as int*: typing the array there as
// CRadioGroup** makes CTrackingWnd::CTrackingWnd 0x00437f45 0x352 bytes, not 0x350, measured)
inline int*& RadioGroupAt(ArrayClass_CRadioGroupPtr& groups, int index)
{
    if (index >= groups.count || index < 0 || groups.data == 0)
        return *groups.data;
    return groups.data[index];
}

// 0x0056e680 CSidlScreenWnd_~CSidlScreenWnd
CSidlScreenWnd::~CSidlScreenWnd()   // 0x0056e680
{
    for (int i = 0; i < RadioGroups.count; i++) {
        CRadioGroup* e = (CRadioGroup*)RadioGroupAt(RadioGroups, i);
        if (e) delete e;   // virtual ~CRadioGroup 0x0056f480 (vtable slot 0, the deleting form 0x0056f460 with 1)
    }
    if (RadioGroups.data) ::operator delete(RadioGroups.data);  // 0x005c63b3
    RadioGroups.data = 0; RadioGroups.alloc = 0; RadioGroups.count = 0;
}
#pragma optimize("", on)
