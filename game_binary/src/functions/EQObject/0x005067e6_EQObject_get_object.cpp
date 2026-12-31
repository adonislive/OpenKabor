class EQObject; extern "C" EQObject* g_0x007f94ac;   // g_pObjectList

// 0x005067e6 EQObject::get_object
#include "EQObject.h"
int EQObject::get_object(T3D_tagACTORINSTANCE* targetId)   // 0x005067e6
{
    EQObject* node = g_pObjectList;   // 0x007f94ac
    while (node) {
        if ((int)targetId == node->actor)
            return (int)node;
        node = node->next;
    }
    return 0;
}
