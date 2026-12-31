// CSidlManager::AddTAFrameDrawInOrder (0x0059b780) -- appends the frame draw and hashes its name to its index
// (MMOBUGS EQClasses.h:3996 and Mac: AddTAFrameDrawInOrder(CTAFrameDraw*)); ArrayClass's Assure 0x0059d6e0 is still defined on
// its stand-in name (DynArr_d6e0, ArrayClass/0x0059d6e0)
#include "CSidlManager.h"
#include "CTAFrameDraw.h"
#pragma optimize("t", on)
struct DynArr_d6e0 { void ResizeDynamicArray(int requiredSize); };   // 0x0059d6e0; definer's declaration (?ResizeDynamicArray@DynArr_d6e0@@QAEXH@Z): ArrayClass's Assure

void CSidlManager::AddTAFrameDrawInOrder(CTAFrameDraw* item)   // 0x0059b780
{
    if (item) {
        ArrayClass<CTAFrameDraw*>* arr = &FrameDraws;
        int count = arr->count;
        if (count >= 0) {
            ((DynArr_d6e0*)arr)->ResizeDynamicArray(count + 1);   // 0x0059d6e0
            if (arr->data) {
                arr->count = count + 1;
            }
            if (arr->data) {
                arr->data[count] = item;
            }
        }
        {
            int newCount = FrameDraws.count;
            int idx = newCount - 1;
            FrameDrawNames.Insert(item->GetName(), idx);          // 0x00598730; 0x005adde0
        }
    }
}
