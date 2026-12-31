// 0x10080210 t3dDPVSRemoveActor: gives up what the visibility library (dpvs.dll) has of an actor. Its entry still counts as used, until
// t3dDPVSAddActor 0x1007f650 has none left and looks for such a one. The name is as in the Mac symbols.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" void __cdecl t3dDPVSRemoveActor(T3D_ACTORINSTANCE* actor)
{
    DPVSEntry* entry;

    if (!g_bUseUmbra)
        return;
    entry = *(DPVSEntry**)&actor->tag;
    if (!entry)
        return;
    if (entry->object) {
        entry->object->release();
        entry->object = NULL;
    }
    if (entry->testModel) {
        entry->testModel->release();
        entry->testModel = NULL;
    }
    if (entry->writeModel) {
        entry->writeModel->release();
        entry->writeModel = NULL;
    }
    if (entry->sphereModel) {
        entry->sphereModel->release();
        entry->sphereModel = NULL;
    }
    entry->owner = NULL;
    entry->ownerType = -1;
    entry->location.heading = -1.0f;
    entry->location.pitch = -1.0f;
    entry->location.roll = -1.0f;
    entry->location.regionNumber = 0;
    entry->location.position.x = -1.0f;
    entry->location.position.y = -1.0f;
    entry->location.position.z = -1.0f;
    entry->visible = 0;
    *(DPVSEntry**)&actor->tag = NULL;
}
