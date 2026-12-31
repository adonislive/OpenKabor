// 0x1007e440 t3dDPVSInit: starts the visibility library (dpvs.dll) for a world: makes the object it calls back (a MyCommander), its camera
// and its cell, and empties the lists of entries. Nothing happens when the library is not in use (g_bUseUmbra 0). The name is as in the Mac
// symbols.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" void __cdecl t3dDPVSInit(T3D_WORLD* world)
{
    int i, j;
    DPVS::Camera* camera;
    DPVS::Matrix4x4 matrix;

    if (!g_bUseUmbra)
        return;
    s_iNumSavedActors = 0;
    s_iNumSavedDMActors = 0;
    s_iNumSavedRegions = 0;
    DPVS::Library::init(DPVS::LibraryDefs::MATRIXFORMAT_0, NULL);
    world->dpvsCommander = new MyCommander;
    world->dpvsCell = DPVS::Cell::create();
    camera = DPVS::Camera::create();
    world->dpvsCamera = camera;
    camera->setCell((DPVS::Cell*)world->dpvsCell);
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            matrix.m[i][j] = (i != j) ? 0.0f : 1.0f;
    matrix.m[3][0] = 0.0f;
    matrix.m[3][1] = 0.0f;
    matrix.m[3][2] = 0.0f;
    camera->setCameraToCellMatrix(matrix);
    for (i = 0; i < 30000; i++) {
        s_aDPVSObjects[i].object = NULL;
        s_aDPVSObjects[i].testModel = NULL;
        s_aDPVSObjects[i].writeModel = NULL;
        s_aDPVSObjects[i].sphereModel = NULL;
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
        s_aDPVSObjects[i].index = i;
        s_aDPVSObjects[i].visible = 0;
        s_aDPVSObjects[i].mesh = NULL;
        s_aDPVSObjects[i].numMaterials = 0;
        s_aDPVSObjects[i].materials = NULL;
    }
    s_iNumDPVSObjects = 0;
    for (i = 0; i < 20000; i++) {
        s_aDPVSObjectsR[i].object = NULL;
        s_aDPVSObjectsR[i].testModel = NULL;
        s_aDPVSObjectsR[i].writeModel = NULL;
        s_aDPVSObjectsR[i].sphereModel = NULL;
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
        s_aDPVSObjectsR[i].index = i;
        s_aDPVSObjectsR[i].visible = 0;
        s_aDPVSObjectsR[i].mesh = NULL;
        s_aDPVSObjectsR[i].numMaterials = 0;
        s_aDPVSObjectsR[i].materials = NULL;
    }
    s_iNumDPVSObjectsR = 0;
}
