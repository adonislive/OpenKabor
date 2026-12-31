// 0x00419ba7 ArrayClass<TextureEntry>::Assure -- grows the loader's texture array to (newCapacity + 4) * 2 entries, copying
// the old ones

#pragma optimize("y", off)

#include "CEQSuiteTextureLoader.h"
#include "ArrayClass.h"

template<> void ArrayClass<TextureEntry>::Assure(int newCapacity)   // 0x00419ba7
{
    if (newCapacity != 0 && (newCapacity > alloc || data == 0)) {
        int newCap2 = newCapacity + 4;
        TextureEntry* newArray = (TextureEntry*)::operator new(newCap2 * 0x110);  // 0x005c675d

        if (newArray != 0) {
            if (data != 0) {
                for (int idx = 0; idx < count; idx++)
                    newArray[idx] = data[idx];
            }
            ::operator delete(data);  // 0x005c63b3
            data = newArray;
            alloc = newCap2 * 2;
        } else {
            ::operator delete(data);  // 0x005c63b3
            flag = 0;
            data = 0;
            alloc = 0;
        }
    }
}

#pragma optimize("", on)
