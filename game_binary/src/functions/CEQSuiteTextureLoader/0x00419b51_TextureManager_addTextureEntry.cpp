// 0x00419b51 TextureManager_addTextureEntry
// thiscall, ECX=this, 1 stack arg (void* textureEntryData), RET 4
// EBX saved/restored INSIDE conditional (around Assure 0x00419ba7 + store)
// Two separate if(arr) checks: first stores entryCount, second does memcpy
// POP EBX between the two checks

extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int size);

#pragma intrinsic(memcpy)

#include "CEQSuiteTextureLoader.h"
#include "ArrayClass.h"

// Left on purpose: TextureManager_0x419b51 carries this function's link name (?addTextureEntry@TextureManager_0x419b51@@QAEXPAX@Z,
// name_va.txt; CreateTexture 0x004196a0 calls it under that name). It is ArrayClass<TextureEntry>'s add, derived from the
// real array so its fields are ArrayClass.h's; it is not ArrayClass.h's Add, which takes the element by value (the 4-byte
// pointer arrays inline it), where this copy takes the element's address and memcpy's 0x88 bytes from it.
struct TextureManager_0x419b51 : ArrayClass<TextureEntry> {
    void addTextureEntry(void* textureEntryData);
};

void TextureManager_0x419b51::addTextureEntry(void* textureEntryData)
{
    int index = count;
    if (index >= 0) {
        {
            int newCount = index + 1;
            Assure(newCount);   // 0x00419ba7
            TextureEntry* arr = data;
            if (arr)
                count = newCount;
        }
        TextureEntry* arr2 = data;
        if (arr2)
            memcpy(&arr2[index], textureEntryData, 0x88);
    }
}
