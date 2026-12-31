#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)
// 0x004a0bbf CDisplay_ReplaceCloakMaterials

#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // s3dGetMaterialPaletteEntry




// 0x004a0bbf
int CDisplay::ReplaceCloakMaterials(int cloakType, int dagIndex, int materialData)
{
    int zero = 0;
    char newPath[64];
    char matName[64];
    if (dagIndex == zero) return 0;
    int skin = _imp__s3dGetSkinAttachedToHierarchicalSprite(zero, dagIndex);   // 0x007f9848
    if (skin == zero) return 0;
    int matPal = _imp__s3dGetDMSpriteMaterialPalette(skin);   // 0x007f9834
    if (matPal == zero) return 0;
    int count = _imp__s3dGetNumMaterialPaletteEntries(World, matPal);   // 0x007f983c
    for (int i = zero; i < count; i++) {
        int mat = s3dGetMaterialPaletteEntry(World, matPal, i);   // 0x007f9838
        if (_imp__t3dGetObjectTag(mat, matName) != 0)   // 0x007f9a20
            continue;
        if ((unsigned)strlen(matName) < 10)  // 0x005c69d0
            continue;
        if (matName[0] != 'C' || matName[1] != 'L' || matName[2] != 'K')
            continue;
        if (matName[4] >= '0' && matName[4] <= '9') {
            strcpy(newPath, "CLK");  // 0x005c63c0; 0x00603c04
            sprintf(newPath + 3, "%02d", cloakType);  // 0x005c5f6c; 0x005fe700
            strcpy(newPath + 5, matName + 5);  // 0x005c63c0
            ReplaceMaterial(matName, (int)(newPath), dagIndex, (char*)(materialData), 0);
        } else {
            strcpy(newPath, "CLK");  // 0x005c63c0; 0x00603c04
            sprintf(newPath + 3, "%02d", cloakType);  // 0x005c5f6c; 0x005fe700
            strcpy(newPath + 5, matName + 6);  // 0x005c63c0
            ReplaceMaterial(matName, (int)(newPath), dagIndex, (char*)(materialData), 0);
        }
    }
    return 1;
}
