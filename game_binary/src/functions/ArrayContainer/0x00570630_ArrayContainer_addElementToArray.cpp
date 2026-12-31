

#pragma optimize("t", on)

// Left on purpose: this is ArrayClass<T>::SetElementIdx (PPC-attested) for a 4-byte element: grow to index + 1, then store. Its one caller,
// AddButtonToRadioGroup 0x0056f150, adds to CSidlScreenWnd's RadioGroups, whose type is ArrayClass_CRadioGroupPtr (ArrayClass<CRadioGroup*>'s layout written out)
// in CSidlScreenWnd.h (measured there: typed ArrayClass<CRadioGroup*>, four other functions move) and has no members of its own. So
// the add keeps the link name name_va.txt gives it (?addElementToArray@ArrayContainer@@QAEXHPAH@Z), on ArrayContainer_v, ArrayClass's
// four fields (data, count, alloc, valid).
struct ArrayContainer_v {
    int* data;     // +0x00
    int  count;        // +0x04
    int  alloc;     // +0x08
    char flag;        // +0x0c

    int* getArrayElementAt(int index);
    void addElementToArray(int index, int* elementValue);
};

int* ArrayContainer_v::getArrayElementAt(int index)
{
    if (index >= count || index < 0 || (data == 0))
        return data;
    return (int*)(data + index);
}

// 0x00570630 ArrayContainer_addElementToArray
#include "ArrayContainer.h"
void ArrayContainer::addElementToArray(int index, int* elementValue)   // 0x00570630
{
    if (index < 0)
        return;

    if (index >= ((ArrayContainer_v*)this)->count) {
        int newSize = index + 1;
        if (newSize != 0 && (newSize > ((ArrayContainer_v*)this)->alloc || ((ArrayContainer_v*)this)->data == 0)) {
            int* newBuffer = (int*)::operator new(newSize * 8 + 0x20);  // 0x005c675d
            if (newBuffer != 0) {
                if (((ArrayContainer_v*)this)->data != 0) {
                    int copyIndex = 0;
                    if (((ArrayContainer_v*)this)->count > 0) {
                        do {
                            copyIndex++;
                            newBuffer[copyIndex - 1] = ((ArrayContainer_v*)this)->data[copyIndex - 1];
                        } while (copyIndex < ((ArrayContainer_v*)this)->count);
                    }
                }
                ::operator delete(((ArrayContainer_v*)this)->data);  // 0x005c63b3
                ((ArrayContainer_v*)this)->data = newBuffer;
                ((ArrayContainer_v*)this)->alloc = newSize * 2 + 8;
            } else {
                ::operator delete(((ArrayContainer_v*)this)->data);  // 0x005c63b3
                ((ArrayContainer_v*)this)->data = 0;
                ((ArrayContainer_v*)this)->alloc = 0;
                ((ArrayContainer_v*)this)->flag = 0;
            }
        }
        if (((ArrayContainer_v*)this)->data != 0) {
            ((ArrayContainer_v*)this)->count = newSize;
        }
    }

    if (((ArrayContainer_v*)this)->data != 0) {
        ((ArrayContainer_v*)this)->data[index] = *elementValue;
    }
}

#pragma optimize("", on)
