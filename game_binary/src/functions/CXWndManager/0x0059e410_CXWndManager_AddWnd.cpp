struct DynArr_d6e0 { void ResizeDynamicArray(int requiredSize); };   // 0x0059d6e0; definer's declaration (?ResizeDynamicArray@DynArr_d6e0@@QAEXH@Z)
// 0x0059e410 CXWndManager::AddWnd (Mac, MMOBUGS EQClasses.h:5090 int AddWnd(CXWnd*); our earlier name: addWindowToZOrderArray): inserts
// the window before the first one with a higher ZLayer (or at the end), then invalidates FindWnd 0x005a0530's cache
// (CheckInvalidateLastFoundWnd 0x0059e6d0); 0


#pragma optimize("t", on)

#include "CXWnd.h"



#include "CXWndManager.h"

inline void InsertWindow(ArrayClass<CXWnd*>& a, int index, CXWnd* value)   // ArrayClass<T>::InsertElement's shape on the window array (an inline helper, as this function inlines it)
{
    if (index >= 0) {
        if (index >= a.count) {
            ((DynArr_d6e0*)&a)->ResizeDynamicArray(index + 1);   // Assure 0x0059d6e0 through DynArr_d6e0 on purpose: eqgame has one Assure for every 4-byte-element ArrayClass (CSidlManager, CTabWnd, CRadioGroup call it too) and our one definer is DynArr_d6e0's; an ArrayClass<CXWnd*>::Assure would need that definer split per type
            if (a.data != 0)
                a.count = index + 1;
            if (a.data != 0)
                a.data[index] = value;
        } else {
            int newSize = a.count + 1;
            if (newSize != 0 && (newSize > a.alloc || a.data == 0)) {
                CXWnd** newBuffer = (CXWnd**)::operator new(newSize * 8 + 0x20);  // 0x005c675d
                if (newBuffer != 0) {
                    if (a.data != 0) {
                        int copyIndex = 0;
                        if (a.count > 0) {
                            do {
                                copyIndex++;
                                newBuffer[copyIndex - 1] = a.data[copyIndex - 1];
                            } while (copyIndex < a.count);
                        }
                    }
                    ::operator delete(a.data);  // 0x005c63b3
                    a.data = newBuffer;
                    a.alloc = newSize * 2 + 8;
                } else {
                    ::operator delete(a.data);  // 0x005c63b3
                    a.data = 0;
                    a.alloc = 0;
                    a.flag = 0;
                }
            }
            if (a.data != 0) {
                int k = a.count;
                while (k > index) {
                    a.data[k] = a.data[k - 1];
                    k--;
                }
                a.data[index] = value;
                a.count = a.count + 1;
            }
        }
    }
}

int CXWndManager::AddWnd(CXWnd* pWnd)   // 0x0059e410
{
    for (int i = 0; i < Windows.count; i++) {
        if (Windows[i]->ZLayer > pWnd->ZLayer) {
            InsertWindow(Windows, i, pWnd);
            CheckInvalidateLastFoundWnd();   // 0x0059e6d0
            return 0;
        }
    }
    Windows.Add(pWnd);
    CheckInvalidateLastFoundWnd();   // 0x0059e6d0
    return 0;
}
#pragma optimize("", on)
