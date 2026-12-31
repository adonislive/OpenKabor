// COMPILE_FLAGS: /O2
/* 0x10002ea0 s3dCollideMovingSphereWithHSprite: a moving sphere against a hierarchical sprite: each part whose sprite has a polyhedron
   as its collision volume, first by the sphere round it, then polygon by polygon in the part's own space. 1 if something is hit nearer
   than the sphere's nearest hit so far, which then becomes that hit, its normal turned back into the world. The ray's is
   s3dCollideRayWithHSprite 0x10006130. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Hsprite.h"
#include "Polyhdrn.h"
#include "Sprite.h"

int __cdecl t3dGetSpriteCenterOffset(T3D_OBJECT* sprite, T3D_XYZ* offset);             /* 0x10021fb0 */
int __cdecl t3dGetSpriteCollisionVolume(T3D_OBJECT* sprite, Volume** volume);         /* 0x10021ef0 */
void __cdecl transformPointBySpriteMatrix(T3D_DAG* dag, T3D_XYZ* point, T3D_XYZ* result);   /* 0x100053b0 */
int __cdecl s3dCullMovingSphereWithSphere(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* center, float radius);      /* 0x10003930 */
void __cdecl s3dFillDAGSpaceSphere(T3D_DAG* dag, T3D_ACTORINSTANCE* actor, T3D_XYZ* center,
    S3D_COLLSPHERE_INFO* sphere, S3D_COLLSPHERE_INFO* result);                                      /* 0x100032a0 */
int __cdecl s3dCollideMovingSphereWithEdgePolygon(S3D_COLLSPHERE_INFO* sphere, T3D_EDGEPOLYGON* polygon);       /* 0x10003a20 */

int __cdecl s3dCollideMovingSphereWithHSprite(S3D_COLLSPHERE_INFO* sphere, T3D_ACTORINSTANCE* actor,
    T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10002ea0 */
{
    int result = 0;
    T3D_DAG* dag = sprite->dags;
    T3D_DAG* end = dag + sprite->numDags;

    for (; dag < end; dag++) {
        T3D_OBJECT* object = dag->sprite;
        Volume* volume;                /* until t3dGetSpriteCollisionVolume fills it, the part's sprite */
        T3D_POLYHEDRONINSTANCE* polyhedron;
        T3D_XYZ center;
        T3D_XYZ point;
        S3D_COLLSPHERE_INFO local;
        float radius;

        if (!object)
            continue;
        volume = (Volume*)object;
        t3dGetSpriteCenterOffset((T3D_OBJECT*)object, &center);
        t3dGetSpriteCollisionVolume((T3D_OBJECT*)volume, &volume);
        polyhedron = (T3D_POLYHEDRONINSTANCE*)volume;
        if (!polyhedron)
            continue;
        switch (polyhedron->type) {
        case 2:   /* a polyhedron */
            transformPointBySpriteMatrix(dag, &center, &point);
            radius = polyhedron->definition->boundingRadius;
            radius *= dag->frameTransform.scale;
            radius *= actor->scaleFactor;
            if (s3dCullMovingSphereWithSphere(sphere, &point, radius) == 1) {
                int found;
                T3D_EDGEPOLYGON* polygon;
                T3D_EDGEPOLYGON* last;

                s3dFillDAGSpaceSphere(dag, actor, &center, sphere, &local);
                found = 0;
                polygon = polyhedron->definition->edgePolygons;
                last = polygon + polyhedron->definition->numEdgePolygons;
                for (; polygon < last; polygon++) {
                    if (s3dCollideMovingSphereWithEdgePolygon(&local, polygon))
                        found = 1;
                }
                if (found) {
                    float (*m)[3] = dag->axes;

                    sphere->hitDag = dag;
                    sphere->hitFraction = local.hitFraction;
                    sphere->hitNormal.x = local.hitNormal.x * m[0][0] + local.hitNormal.y * m[1][0]
                        + local.hitNormal.z * m[2][0];
                    sphere->hitNormal.y = local.hitNormal.x * m[0][1] + local.hitNormal.y * m[1][1]
                        + local.hitNormal.z * m[2][1];
                    sphere->hitNormal.z = local.hitNormal.x * m[0][2] + local.hitNormal.y * m[1][2]
                        + local.hitNormal.z * m[2][2];
                    result = 1;
                }
            }
        }
    }
    return result;
}
