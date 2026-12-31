// COMPILE_FLAGS: /O2
/* 0x1005b000 t3dUpdateSpawnMatrix_T3D: gets a cloud ready for new particles: brings the place where they start up to date, and writes to `matrix`
   (3 by 3) the spawn frame, turned as the object is that the place follows. With flag 0x4000 the particles are counted from that object, so the
   place is 0, 0, 0 and the frame is not turned. With flag 0x8000 both are counted from the part above it. Always gives 1.
   t3dUpdateSpawnMatrix 0x100f6a0c points here from the start. */
#include "Hsprite.h"
#include "Zoneapi.h"
#include "Pcloudbase.h"

int t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(float heading, float pitch, float roll, float m[3][3]);   /* 0x1007c7d0 */
int t3dMultiply3x3Matrices(float a[3][3], float b[3][3], float to[3][3]);                                         /* 0x1007cab0 */

/* The DLL has one copy of the zero stores and the spawn frame's copy, which both cases go to; the compiler joins them only when the
   function is not the first in its file. This one was not, so an empty function stands in front of it; the linker leaves it out. */
__inline void notFirst(void)
{
}
extern void notFirst(void);

static __inline void copySpawnFrame(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, float* matrix)
{
    matrix[0] = cloud->spawnFrame[0].x;
    matrix[1] = cloud->spawnFrame[0].y;
    matrix[2] = cloud->spawnFrame[0].z;
    matrix[3] = cloud->spawnFrame[1].x;
    matrix[4] = cloud->spawnFrame[1].y;
    matrix[5] = cloud->spawnFrame[1].z;
    matrix[6] = cloud->spawnFrame[2].x;
    matrix[7] = cloud->spawnFrame[2].y;
    matrix[8] = cloud->spawnFrame[2].z;
}

int __cdecl t3dUpdateSpawnMatrix_T3D(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, float* matrix)
{
    float turn[3][3];
    T3D_ACTORINSTANCE* actor;
    T3D_DAG* dag;

    if (cloud->spawn.object != NULL) {
        t3dEvaluateInheritedXYZ(cloud, &cloud->spawn);
        switch (cloud->spawn.object->type) {
        case 0x3b:
            dag = (T3D_DAG*)cloud->spawn.object;
            if ((cloud->flags & 0x8000) && dag->parent != NULL) {
                cloud->spawn.xyz.x = dag->frameTransform.position.x;
                cloud->spawn.xyz.y = dag->frameTransform.position.y;
                cloud->spawn.xyz.z = dag->frameTransform.position.z;
                t3dQuaternionToMatrix(&dag->frameTransform.rotation, turn);
                t3dMultiply3x3Matrices((float (*)[3])cloud->spawnFrame, turn, (float (*)[3])matrix);
            } else if (cloud->flags & 0x4000) {
                cloud->spawn.xyz.x = 0.0f;
                cloud->spawn.xyz.y = 0.0f;
                cloud->spawn.xyz.z = 0.0f;
                copySpawnFrame(cloud, matrix);
            } else {
                t3dMultiply3x3Matrices((float (*)[3])cloud->spawnFrame, dag->objectToWorld, (float (*)[3])matrix);
            }
            break;
        case 0x18:
            if (cloud->flags & 0x4000) {
                cloud->spawn.xyz.x = 0.0f;
                cloud->spawn.xyz.y = 0.0f;
                cloud->spawn.xyz.z = 0.0f;
                copySpawnFrame(cloud, matrix);
            } else {
                actor = (T3D_ACTORINSTANCE*)cloud->spawn.object;
                t3dCalculateAccurateCoefficientsFromHeadingPitchRoll(actor->location.heading, actor->location.pitch, actor->location.roll, turn);
                t3dMultiply3x3Matrices((float (*)[3])cloud->spawnFrame, turn, (float (*)[3])matrix);
            }
            break;
        }
    } else {
        copySpawnFrame(cloud, matrix);
    }
    return 1;
}
