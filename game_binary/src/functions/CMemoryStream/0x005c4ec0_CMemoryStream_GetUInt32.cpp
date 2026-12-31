// Left on purpose (measured): ArrayClass2<int>'s destructor 0x00580b70 called through this declaration
// (one of that address's names in name_va.txt); called by name, a.ArrayClass2<int>::~ArrayClass2(), it is inlined and the function
// is 0x160 bytes, not 0x130.
struct HashTable_0x00580b70 { void Destroy(); };   // definer's declaration (?Destroy@HashTable_0x00580b70@@QAEXXZ)
// 0x005c4ec0 CMemoryStream::GetUInt32(ArrayClass2<int>&) (Mac, there ArrayClass2<unsigned int>&): reads the count, sizes the array
// to it (its page table grown in place: ::operator new 0x005c675d, ::operator delete 0x005c63b3; on a failed allocation the array is
// freed by ArrayClass2<int>'s destructor 0x00580b70), then reads each value
// Source shape: the page fill loop as a guarded while (as in ArrayClass2<int>::Assure 0x005706f0); the value loop takes the slot (the
// mask) before the page.
#pragma optimize("t", on)


#include "ArrayClass2.h"   // the array
#include "CMemoryStream.h"


void CMemoryStream::GetUInt32(ArrayClass2<int>& a)   // 0x005c4ec0
{
    int count = *(int*)Cursor;
    Cursor += 4;
    if (a.Valid && count > 0) {
        int required = ((count - 1) >> a.PageShift) + 1;
        if (required > a.PageCount) {
            int** newPages = (int**)::operator new(required * 4);  // 0x005c675d
            if (newPages == 0) {
                a.Valid = 0;
            } else {
                int i = 0;
                if (a.PageCount > 0) {
                    do {
                        i++;
                        newPages[i - 1] = a.Pages[i - 1];
                    } while (i < a.PageCount);
                }
                i = a.PageCount;
                if (i < required) {
                    int** p = newPages + i;
                    while (i < required) {
                        int* newPage = (int*)::operator new(a.PageSize * 4);  // 0x005c675d
                        *p = newPage;
                        if (newPage == 0) {
                            a.Valid = 0;
                            break;
                        }
                        i++;
                        p++;
                    }
                }
                if (a.Valid) {
                    ::operator delete(a.Pages);  // 0x005c63b3
                    a.Pages = newPages;
                    a.PageCount = required;
                }
            }
        }
        if (!a.Valid) {
            ((HashTable_0x00580b70*)(&a))->Destroy();   // 0x00580b70
        }
    }
    if (a.Pages != 0) {
        a.Count = count;
    }
    int k = 0;
    if (count > 0) {
        do {
            int slot = a.PageMask & k;
            int page = k >> a.PageShift;
            a.Pages[page][slot] = *(int*)Cursor;
            Cursor += 4;
            k++;
        } while (k < count);
    }
}
