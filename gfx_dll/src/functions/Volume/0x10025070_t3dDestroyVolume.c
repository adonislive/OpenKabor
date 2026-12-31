/* 0x10025070 t3dDestroyVolume: frees a volume, but not the four that stand for a kind without measures. Gives 0, -49858 for a type that
   it does not know, or what t3dDestroyPolyhedron or t3dDestroySphereList gave. */
#include "Volume.h"

void __cdecl t3dFreeMemory(void* memory);                                       /* 0x100813a0 */
int __cdecl t3dDestroyPolyhedron(T3D_WORLD* world, Volume* polyhedron);         /* 0x10021c40 */
int __cdecl t3dDestroySphereList(T3D_WORLD* world, Volume* list);               /* 0x10021c40 */

int __cdecl t3dDestroyVolume(T3D_WORLD* world, Volume* volume)   /* 0x10025070 */
{
    int result = 0;

    if (volume) {
        switch (volume->type) {
        case 0:      /* t3dgnNullDataType */
        case 0x2e:   /* t3dgnSpriteVolumeOnlyDataType */
        case 0x52:   /* t3dgnSpriteDefPolyhedronDataType */
        case 0x54:   /* t3dgnDAGCollisionsDataType */
            break;
        case 0x2a:   /* a sphere */
        case 0x2b:   /* a sphere with a place of its own */
        case 0x2c:   /* a sphylinder */
        case 0x2d:   /* a sphylinder with a place of its own */
            t3dFreeMemory(volume);
            result = 0;
            break;
        case 2:   /* a polyhedron */
            result = t3dDestroyPolyhedron(world, volume);
            break;
        case 4:   /* a sphere list */
            result = t3dDestroySphereList(world, volume);
            break;
        default:
            result = -49858;
        }
    }
    return result;
}
