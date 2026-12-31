/* 0x1003fd20 writeVolumeDataToEnvironmentFile: an actor's volume: a sphere, a sphylinder, a polyhedron or a sphere list; for
   another kind it writes nothing. The DLL's own mistake: nothing checks that a tag fits into the 32 bytes for it; eqgame never calls
   the functions that lead here. The words behind the tokens are the text scanner's (_t3dScanAsciiGetToken 0x10030500). The name is ours. */
#include "worldcache.h"
#include "Polyhdrn.h"

int __cdecl t3dGetPolyhedronDefinitionTag(PolyhedronDefinition* definition, char* tag);                    /* 0x1000a0a0 */
int __cdecl t3dGetPolyhedronTag(T3D_POLYHEDRONINSTANCE* polyhedron, char* tag);                            /* 0x1000a0a0 */
int __cdecl t3dGetSphereListDefinitionTag(SphereListDefinition* definition, char* tag);                    /* 0x1000a0a0 */
int __cdecl t3dGetSphereListTag(T3D_SPHERELISTINSTANCE* list, char* tag);                                  /* 0x1000a0a0 */
unsigned int __cdecl t3dGetPolyhedronDefinitionTagLength(PolyhedronDefinition* definition);                /* 0x100229c0 */
unsigned int __cdecl t3dGetPolyhedronTagLength(T3D_POLYHEDRONINSTANCE* polyhedron);                        /* 0x100229c0 */
unsigned int __cdecl t3dGetSphereListDefinitionTagLength(SphereListDefinition* definition);                /* 0x100229c0 */
unsigned int __cdecl t3dGetSphereListTagLength(T3D_SPHERELISTINSTANCE* list);                              /* 0x100229c0 */
float __cdecl t3dGetPolyhedronScaleFactor(T3D_POLYHEDRONINSTANCE* polyhedron);                             /* 0x1000d200 */
float __cdecl t3dGetSphereListScaleFactor(T3D_SPHERELISTINSTANCE* list);                                   /* 0x1000d200 */

void __cdecl writeVolumeDataToEnvironmentFile(EnvironmentWriter* writer, Volume* volume)   /* 0x1003fd20 */
{
    char tag[32];

    switch (volume->type) {
    case 0x2A:   /* a sphere */
        writeTokenToEnvironmentFile(writer, 0x5A);   /* SPHERE */
        writeFloatToEnvironmentFile(writer, ((Sphere*)volume)->radius);
        break;
    case 0x2C:   /* a sphylinder */
        writeTokenToEnvironmentFile(writer, 0x106);   /* SPRITESIZE */
        writeFloatToEnvironmentFile(writer, ((Sphylinder*)volume)->radius);
        writeFloatToEnvironmentFile(writer, ((Sphylinder*)volume)->height);
        break;
    case 2: {   /* a polyhedron */
        PolyhedronDefinition* definition = ((T3D_POLYHEDRONINSTANCE*)volume)->definition;

        writeTokenToEnvironmentFile(writer, 0xF7);   /* POLYHEDRON */
        writeTokenToEnvironmentFile(writer, 0x2D);   /* DEFINITION */
        t3dGetPolyhedronDefinitionTag(definition, tag);
        writeStringToEnvironmentFile(writer, tag, t3dGetPolyhedronDefinitionTagLength(definition));
        t3dGetPolyhedronTag((T3D_POLYHEDRONINSTANCE*)volume, tag);
        if (tag[0]) {
            writeTokenToEnvironmentFile(writer, 0x5C);   /* TAG */
            writeStringToEnvironmentFile(writer, tag, t3dGetPolyhedronTagLength((T3D_POLYHEDRONINSTANCE*)volume));
        }
        writeTokenToEnvironmentFile(writer, 0x57);   /* SCALEFACTOR */
        writeFloatToEnvironmentFile(writer, t3dGetPolyhedronScaleFactor((T3D_POLYHEDRONINSTANCE*)volume));
        writeTokenToEnvironmentFile(writer, 0xCD);   /* ENDPOLYHEDRON */
        break;
    }
    case 4: {   /* a sphere list */
        SphereListDefinition* definition = ((T3D_SPHERELISTINSTANCE*)volume)->definition;

        writeTokenToEnvironmentFile(writer, 0x11F);   /* SPHERELIST */
        writeTokenToEnvironmentFile(writer, 0x2D);   /* DEFINITION */
        t3dGetSphereListDefinitionTag(definition, tag);
        writeStringToEnvironmentFile(writer, tag, t3dGetSphereListDefinitionTagLength(definition));
        t3dGetSphereListTag((T3D_SPHERELISTINSTANCE*)volume, tag);
        if (tag[0]) {
            writeTokenToEnvironmentFile(writer, 0x5C);   /* TAG */
            writeStringToEnvironmentFile(writer, tag, t3dGetSphereListTagLength((T3D_SPHERELISTINSTANCE*)volume));
        }
        writeTokenToEnvironmentFile(writer, 0x57);   /* SCALEFACTOR */
        writeFloatToEnvironmentFile(writer, t3dGetSphereListScaleFactor((T3D_SPHERELISTINSTANCE*)volume));
        writeTokenToEnvironmentFile(writer, 0x120);   /* ENDSPHERELIST */
        break;
    }
    }
}
