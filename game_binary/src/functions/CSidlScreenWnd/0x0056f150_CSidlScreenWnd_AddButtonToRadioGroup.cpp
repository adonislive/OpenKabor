#include "ArrayContainer.h"
#include "CButtonWnd.h"
#include "CSidlScreenWnd.h"
struct DynArr_d6e0 { void ResizeDynamicArray(int requiredSize); };   // definer's declaration (?ResizeDynamicArray@DynArr_d6e0@@QAEXH@Z): eqgame's one Assure for every 4-byte-element ArrayClass (see ArrayClass/0x0059d6e0)
// 0x0056f150 CSidlScreenWnd::AddButtonToRadioGroup (Mac, MMOBUGS; our earlier name AddRadioButtonToGroup)
// member function, ECX=this, CXStr groupName by value + CButtonWnd* radioButton, RET 8
// The same shapes as 0x0056e380 CSidlScreenWnd::Init (CXStr byval, vtbl[0xfc], SEH)
//        and 0x005a1420 CComboWnd::CComboWnd (new ClassName(byval) -> state 2)
#include "Interlocked.h"

#pragma optimize("ty", on)
#pragma optimize("y", off)

#include "CXStr.h"
#include "ArrayClass.h"

struct CRadioGroup {
    int   field_0;            // +0x00
    CXStr name;               // +0x04
    ArrayClass<CButtonWnd*> buttons;   // +0x08
    int   selectedIndex;      // +0x18
    CRadioGroup(CXStr name);                      // 0x0056f390 CRadioGroup::CRadioGroup (ctor)
    CXStr GetName() const;                         // 0x0056f420 (MMOBUGS's type, as CRadioGroup.h)
    void AddButton(CButtonWnd* btn) {
        ArrayClass<CButtonWnd*>* arr = &buttons;
        int n = arr->count;
        if (n >= 0) {
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(n + 1);   // 0x0059d6e0
            if (arr->data) arr->count = n + 1;
            if (arr->data) arr->data[n] = btn;
        }
        btn->SetRadioGroup(this);   // slot 63
        btn->SetCheck(0); // 0x00595790
    }
};

// RadioGroups' slot i, ArrayClass<T>::operator[]'s shape (PPC): past the ends, the first slot (the accessor ~CSidlScreenWnd's RadioGroupAt is).
// The slots hold the CRadioGroup objects this function adds (the header keeps them as int*: typing the array in CSidlScreenWnd.h makes
// CTrackingWnd::CTrackingWnd 0x00437f45 0x352 bytes, not 0x350, measured).
inline int** RadioGroupSlot(ArrayClass_CRadioGroupPtr& groups, int index)
{
    if (index >= groups.count || index < 0 || groups.data == 0)
        return groups.data;
    return groups.data + index;
}

// 0x0056f150
void CSidlScreenWnd::AddButtonToRadioGroup(CXStr groupName, CButtonWnd* radioButton)   // 0x0056f150 (RadioGroups through this file's array view)
{
    for (int i = 0; i < RadioGroups.count; i++) {
        CRadioGroup* g = (CRadioGroup*)*RadioGroupSlot(RadioGroups, i);
        int m = g->GetName().operator==(groupName);   // 0x0056f420 ; 0x00576a70
        if (m) {
            g->AddButton(radioButton);
            return;
        }
    }
    CRadioGroup* group = new CRadioGroup(groupName);   // 0x0056f390
    CRadioGroup* createdGroup = group;
    group->AddButton(radioButton);
    group = createdGroup;
    group->selectedIndex = -1;
    int* volatile psel = &group->selectedIndex;
    {
        int j = 0;
        if (*(volatile int*)&group->buttons.count > 0) {
            ArrayClass<CButtonWnd*>* barr = &group->buttons;
            // Left on purpose: the two SetCheck calls read the slot through 0x00570610, ArrayClass's operator[] compiled out of line
            // (ArrayContainer::getArrayElementAt in name_va.txt), where the comparison uses it inline: eqgame's copy inlines it once and
            // calls the out-of-line copy twice. Declared under ArrayClass's own name, every use in this file would be the call.
            do {
                if ((*barr)[j] == radioButton) {
                    ((CButtonWnd*)*((ArrayContainer*)(barr))->getArrayElementAt(j))->SetCheck(1); // 0x00595790 ; 0x00570610
                    *psel = j;
                } else {
                    ((CButtonWnd*)*((ArrayContainer*)(barr))->getArrayElementAt(j))->SetCheck(0); // 0x00595790 ; 0x00570610
                }
            } while (++j < group->buttons.count);
        }
    }
    // Left on purpose: 0x00570630 is the array's out-of-line add (ArrayContainer::addElementToArray); ArrayClass_CRadioGroupPtr declares
    // no methods (changing it in CSidlScreenWnd.h moves four other functions, measured), so the add goes through ArrayContainer.
    ArrayContainer* gp = (ArrayContainer*)&RadioGroups;
    gp->addElementToArray(RadioGroups.count, (int*)&createdGroup); // 0x00570630
}
