/* 0x10015da0 s3dDMSpriteDefResortForLightPatch: writes to `file`, as text, an RGB deformation track for `definition`, with the tag of
   `lit` (both made by s3dDefineDMSprite2, with the same number of points): for each of its points, the color of the point of `lit` with
   the same place, UV, normal and material, each part of it divided by 256. Gives 0; -1 if either is of the other kind; -49858 if the
   numbers of points differ or a point has no match. In that last case the text stops there, and the two lists of
   materials are not freed: the DLL's own mistake. */
#include <stdio.h>
#include "Dmsprite.h"

int __cdecl s3dDMSpriteDefResortForLightPatch(S3D_DMSPRITEDEFINITION* definition, S3D_DMSPRITEDEFINITION* lit,
                                              FILE* file)   /* 0x10015da0 */
{
    int count;
    unsigned int* materials;
    unsigned int* litMaterials;
    unsigned short* group;
    unsigned int left;
    unsigned int material;
    S3D_PVERTEX2* point;
    S3D_PVERTEX2* litPoint;
    int found;
    int i;
    int j;

    if (!definition->data2)
        return -1;
    if (!lit->data2)
        return -1;
    count = definition->data2->numVertices;
    if (lit->data2->numVertices != count)
        return -49858;
    materials = (unsigned int*)t3dAllocateMemory(count * sizeof(unsigned int));
    if (!materials)
        return -49858;
    litMaterials = (unsigned int*)t3dAllocateMemory(count * sizeof(unsigned int));
    if (!litMaterials)
        return -49858;
    for (i = 0; i < count; i++) {
        materials[i] = 0;
        litMaterials[i] = 0;
    }
    left = 0;
    group = (unsigned short*)definition->data2->faceMaterialGroups;
    for (i = 0; i < definition->data2->numFaces; i++) {
        if (!left) {
            left = group[0];
            material = group[1];
            group += 2;
        }
        materials[definition->data2->faces[i].vertices[0]] = material;
        materials[definition->data2->faces[i].vertices[1]] = material;
        materials[definition->data2->faces[i].vertices[2]] = material;
        left--;
    }
    left = 0;
    group = (unsigned short*)lit->data2->faceMaterialGroups;
    for (i = 0; i < lit->data2->numFaces; i++) {
        if (!left) {
            left = group[0];
            material = group[1];
            group += 2;
        }
        litMaterials[lit->data2->faces[i].vertices[0]] = material;
        litMaterials[lit->data2->faces[i].vertices[1]] = material;
        litMaterials[lit->data2->faces[i].vertices[2]] = material;
        left--;
    }
    fprintf(file, "\n");
    fprintf(file, "RGBDEFORMATIONTRACKDEF\n");
    fprintf(file, "    TAG \"%s\"\n", lit->tag);
    fprintf(file, "    NUMVERTICES %d\n", count);
    fprintf(file, "    NUMFRAMES 1\n");
    fprintf(file, "    SLEEP 200\n");
    fprintf(file, "    RGBDEFORMATIONFRAME\n");
    fprintf(file, "      NUMRGBAS %d\n", count);
    point = definition->data2->vertices;
    for (i = 0; i < count; point++, i++) {
        found = 0;
        litPoint = lit->data2->vertices;
        for (j = 0; j < count && !found; litPoint++, j++) {
            if (materials[i] == litMaterials[j] && point->position.x == litPoint->position.x &&
                point->position.y == litPoint->position.y && point->position.z == litPoint->position.z &&
                point->u == litPoint->u && point->v == litPoint->v &&
                (short)point->normal == (short)litPoint->normal) {
                found = 1;
                fprintf(file, "      RGBA %9.7f, %9.7f, %9.7f, %9.7f\n", litPoint->red * 0.00390625f,
                        litPoint->green * 0.00390625f, litPoint->blue * 0.00390625f, litPoint->alpha * 0.00390625f);
            }
        }
        if (!found)
            return -49858;
    }
    fprintf(file, "    ENDRGBDEFORMATIONFRAME\n");
    fprintf(file, "ENDRGBDEFORMATIONTRACKDEF\n");
    t3dFreeMemory(materials);
    t3dFreeMemory(litMaterials);
    return 0;
}
