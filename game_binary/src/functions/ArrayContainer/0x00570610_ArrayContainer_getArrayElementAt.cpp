
// 0x00570610 ArrayContainer_getArrayElementAt

#pragma optimize("t", on)

// Left on purpose: this is ArrayClass<T>::operator[] (ArrayClass.h, inline) for a 4-byte element, compiled out of line. Its one caller,
// AddButtonToRadioGroup 0x0056f150, inlines that operator once and calls this copy twice in the same function (see there); declared
// under ArrayClass's own name, the inline use there would be this call too. So the copy keeps the link name name_va.txt gives it
// (?getArrayElementAt@ArrayContainer@@QAEPAHH@Z), and ArrayContainer_v is ArrayClass's first two fields (data, count).
struct ArrayContainer_v {
    int* data;       // +0x00
    int count;       // +0x04

    int* getArrayElementAt(int index);
};

#include "ArrayContainer.h"
int* ArrayContainer::getArrayElementAt(int index)   // 0x00570610
{
    if (index >= ((ArrayContainer_v*)this)->count || index < 0 || (((ArrayContainer_v*)this)->data == 0))
        return (int*)((ArrayContainer_v*)this)->data;
    return (int*)(((ArrayContainer_v*)this)->data + index);
}
