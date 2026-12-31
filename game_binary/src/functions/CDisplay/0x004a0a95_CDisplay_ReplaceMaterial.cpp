#include <string.h>  // strcmp, strncmp (the real C runtime header)
// 0x004a0a95 CDisplay_ReplaceMaterial
// thiscall, this=ESI, RET 0x14 (5 stack args). zero/loop-index coalesce in EDI.
// Reassigns newMaterial (arg2) and dagIndex (arg3->count) param slots in place.
// Modeled on solved twin 0x004a0bbf CDisplay_ReplaceCloakMaterials (zero idiom).

#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // s3dGetMaterialPaletteEntry, s3dSetMaterialPaletteEntry, s3dSetMaterialPaletteEntryTint




// 0x004a0a95
int CDisplay::ReplaceMaterial(char* matName, int newMaterial, int dagIndex, char* tintColor, int flag)
{
    int zero = 0;
    char buf[64];
    if (dagIndex == zero) return 0;
    int skin = _imp__s3dGetSkinAttachedToHierarchicalSprite(zero, dagIndex);   // 0x007f9848
    if (skin == zero) return 0;
    int matPal = _imp__s3dGetDMSpriteMaterialPalette(skin);   // 0x007f9834
    if (matPal == zero) return 0;
    newMaterial = _imp__t3dGetPointerFromDictionary(World, (const char*)newMaterial);   // 0x007f9a24
    if (newMaterial == zero) return 0;
    int count = _imp__s3dGetNumMaterialPaletteEntries(World, matPal);   // 0x007f983c
    int i;
    for (i = zero; i < count; i++) {
        int mat = s3dGetMaterialPaletteEntry(World, matPal, i);   // 0x007f9838
        if (mat == 0) return 0;
        if (_imp__t3dGetObjectTag(mat, buf) != 0) return 0;   // 0x007f9a20
        if (flag) {
            if (strncmp(matName, buf, 5) == 0 && matName[7] == buf[7] && matName[8] == buf[8]) break;  // 0x005c87b0
        } else {
            if (strcmp(matName, buf) == 0) break;  // 0x005c6940
        }
    }
    if (i >= count) return 0;
    s3dSetMaterialPaletteEntry(World, matPal, i, newMaterial);   // 0x007f9870
    char* col = tintColor;
    if (col == 0 || (col[2] == 0 && col[1] == 0 && col[0] == 0)) {
        *((unsigned char*)&matName + 2) |= 0xff;
        *((unsigned char*)&matName + 0) |= 0xff;
        *((unsigned char*)&matName + 1) |= 0xff;
        col = (char*)&matName;
    }
    s3dSetMaterialPaletteEntryTint(World, matPal, i, col);   // 0x007f9874
    return 1;
}
