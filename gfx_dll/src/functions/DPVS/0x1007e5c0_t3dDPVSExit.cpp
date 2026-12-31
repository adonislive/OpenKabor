// 0x1007e5c0 t3dDPVSExit: gives up everything the visibility library (dpvs.dll) has of the zone, and the library itself. The library's
// objects are only forgotten here, not released: it got each with autoRelease. Nothing happens when the library is not in use (g_bUseUmbra
// 0). The name is as in the Mac symbols.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" void __cdecl t3dDPVSExit(T3D_WORLD* world)
{
    int i;

    if (!g_bUseUmbra)
        return;
    s_iNumSavedActors = 0;
    s_iNumSavedDMActors = 0;
    s_iNumSavedRegions = 0;
    for (i = 0; i < 30000; i++) {
        if (s_aDPVSObjects[i].object) {
            if (s_aDPVSObjects[i].testModel) {
                s_aDPVSObjects[i].testModel->release();
                s_aDPVSObjects[i].testModel = NULL;
            }
            if (s_aDPVSObjects[i].writeModel) {
                s_aDPVSObjects[i].writeModel->release();
                s_aDPVSObjects[i].writeModel = NULL;
            }
            if (s_aDPVSObjects[i].sphereModel) {
                s_aDPVSObjects[i].sphereModel->release();
                s_aDPVSObjects[i].sphereModel = NULL;
            }
            s_aDPVSObjects[i].object = NULL;
            s_aDPVSObjects[i].owner = NULL;
            s_aDPVSObjects[i].ownerType = -1;
            s_aDPVSObjects[i].location.heading = -1.0f;
            s_aDPVSObjects[i].location.pitch = -1.0f;
            s_aDPVSObjects[i].location.roll = -1.0f;
            s_aDPVSObjects[i].location.regionNumber = 0;
            s_aDPVSObjects[i].location.position.x = -1.0f;
            s_aDPVSObjects[i].location.position.y = -1.0f;
            s_aDPVSObjects[i].location.position.z = -1.0f;
            s_aDPVSObjects[i].scaleFactor = -1.0f;
            s_aDPVSObjects[i].visible = 0;
            if (s_aDPVSObjects[i].mesh) {
                s_aDPVSObjects[i].mesh->Release();
                s_aDPVSObjects[i].mesh = NULL;
            }
            s_aDPVSObjects[i].numMaterials = 0;
            if (s_aDPVSObjects[i].materials) {
                t3dFreeMemory(s_aDPVSObjects[i].materials);
                s_aDPVSObjects[i].materials = NULL;
            }
        }
    }
    s_iNumDPVSObjects = 0;
    for (i = 0; i < 20000; i++) {
        if (s_aDPVSObjectsR[i].object) {
            if (s_aDPVSObjectsR[i].testModel) {
                s_aDPVSObjectsR[i].testModel->release();
                s_aDPVSObjectsR[i].testModel = NULL;
            }
            if (s_aDPVSObjectsR[i].writeModel) {
                s_aDPVSObjectsR[i].writeModel->release();
                s_aDPVSObjectsR[i].writeModel = NULL;
            }
            if (s_aDPVSObjectsR[i].sphereModel) {
                s_aDPVSObjectsR[i].sphereModel->release();
                s_aDPVSObjectsR[i].sphereModel = NULL;
            }
            s_aDPVSObjectsR[i].object = NULL;
            s_aDPVSObjectsR[i].owner = NULL;
            s_aDPVSObjectsR[i].ownerType = -1;
            s_aDPVSObjectsR[i].location.heading = -1.0f;
            s_aDPVSObjectsR[i].location.pitch = -1.0f;
            s_aDPVSObjectsR[i].location.roll = -1.0f;
            s_aDPVSObjectsR[i].location.regionNumber = 0;
            s_aDPVSObjectsR[i].location.position.x = -1.0f;
            s_aDPVSObjectsR[i].location.position.y = -1.0f;
            s_aDPVSObjectsR[i].location.position.z = -1.0f;
            s_aDPVSObjectsR[i].scaleFactor = -1.0f;
            s_aDPVSObjectsR[i].visible = 0;
            if (s_aDPVSObjectsR[i].mesh) {
                s_aDPVSObjectsR[i].mesh->Release();
                s_aDPVSObjectsR[i].mesh = NULL;
            }
            s_aDPVSObjectsR[i].numMaterials = 0;
            if (s_aDPVSObjectsR[i].materials) {
                t3dFreeMemory(s_aDPVSObjectsR[i].materials);
                s_aDPVSObjectsR[i].materials = NULL;
            }
        }
    }
    s_iNumDPVSObjectsR = 0;
    ((DPVS::Camera*)world->dpvsCamera)->release();
    ((DPVS::Cell*)world->dpvsCell)->release();
    delete (MyCommander*)world->dpvsCommander;
    DPVS::Library::exit();
}
