// 0x10083420 iterator::getValue (our name; the library's std::map iterator has operator* for it; getDataOffset here before): the key
// and value of the map node the iterator stands on.

#include "PackFSTree.h"

struct iterator {
    PackFSMapNode* _Ptr;
    int* getValue();   // 0x10083420
};

int* iterator::getValue()   // 0x10083420
{
    return (int*)&_Ptr->key;
}
