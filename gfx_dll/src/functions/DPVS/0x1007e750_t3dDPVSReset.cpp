// 0x1007e750 t3dDPVSReset: gives up everything the visibility library (dpvs.dll) has of the zone, and makes its camera and cell anew. The
// library's objects are only forgotten, not released: it got each with autoRelease. The last view is forgotten too, so t3dDPVSCameraSetup
// 0x1007e970 gives it again. The name is as in the Mac symbols.
// The DLL's own mistake: the camera's last place and turn are not forgotten, they are statics of t3dDPVSRenderRegions 0x1007eaf0. If the
// camera stands and looks exactly as at the last picture before, the new one is not told, and stays at 0, 0, 0, not turned, until the camera
// moves or turns.
#include "T3ddev.h"
#include "DPVS.h"

extern float fLastYon;              /* 0x100f9244 the far plane the library was given last, -1.0f at the start */
extern float fLastViewAngle;        /* 0x100f9248 and half the angle of view, -999.0f at the start */
extern int nLastRenderWidth;        /* 0x10a47e9c and the size of the screen, in pixels */
extern int nLastRenderHeight;       /* 0x10a47ea0 */

extern "C" void __cdecl t3dDPVSReset(T3D_WORLD* world)
{
    int i, j;
    DPVS::Camera* camera;
    DPVS::Matrix4x4 matrix;

    fLastYon = -1.0f;
    fLastViewAngle = -999.0f;
    nLastRenderWidth = 0;
    nLastRenderHeight = 0;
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
}
