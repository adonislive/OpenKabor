// CSidlManager::AddAnimationInOrder (0x0059b600) -- appends the animation and hashes its name to its index
// (MMOBUGS EQClasses.h:3993 and Mac: AddAnimationInOrder(CTextureAnimation*)); ArrayClass's Assure 0x0059d6e0 is still defined
// on its stand-in name (DynArr_d6e0, ArrayClass/0x0059d6e0)
#include "CSidlManager.h"
#include "CTextureAnimation.h"
#pragma optimize("t", on)
struct DynArr_d6e0 { void ResizeDynamicArray(int requiredSize); };   // 0x0059d6e0; definer's declaration (?ResizeDynamicArray@DynArr_d6e0@@QAEXH@Z): ArrayClass's Assure

void CSidlManager::AddAnimationInOrder(CTextureAnimation* item)   // 0x0059b600
{
    if (item) {
        ArrayClass<CTextureAnimation*>* arr = &Animations;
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
            int newCount = Animations.count;
            int idx = newCount - 1;
            AnimationNames.Insert(item->GetName(), idx);          // 0x005814e0; 0x005adde0
        }
    }
}
