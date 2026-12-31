class EQObject; extern "C" EQObject* g_0x007f94ac;   // g_pObjectList

// 0x0054714e CEverQuest::ClickedObject
#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQObject.h"
int CEverQuest::ClickedObject(short mouseX, short mouseY)   // 0x0054714e
{
    int result = 0;
    int actor = g_pDisplay->GetClickedActor((int)mouseX, (int)mouseY, 1); // 0x004b008a
    if (actor) {
        result = g_pObjectList->get_object((T3D_tagACTORINSTANCE*)actor); // 0x007f94ac; 0x005067e6
    }
    return result;
}
