
// 0x00419b8a ArrayClass_Item_~ArrayClass

struct Item;   // the element type 0x004195c0 (SendCommandB6) spells (struct key U)
// Left on purpose (measured): a local copy of ArrayClass.h's template (its field names) with the dtor only declared,
// so this file defines ~ArrayClass<Item> out of line (0x00419b8a, which 0x004195c0 calls). On ArrayClass.h, whose dtor is
// inline, the specialization below is not emitted.
template <class T> class ArrayClass {   // the 12-byte ArrayClass<T> form of 0x004195c0 (ArrayClass.h's is 16 bytes)
public:
    T*  data;       // +0
    int count;       // +4
    int alloc;       // +8
    ~ArrayClass();
};

// 0x00419b8a
template<> ArrayClass<Item>::~ArrayClass()   // the dtor ??1?$ArrayClass@UItem@@@@QAE@XZ, which SendCommandB6 0x004195c0 calls; 0x00419b8a
{
    if (data != 0) {
        ::operator delete((void*)data);  // 0x005c63b3
    }
    data = 0;
    alloc = 0;
    count = 0;
}
