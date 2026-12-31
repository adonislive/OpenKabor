
// 0x0049ff51 CDisplay_SetDagSpriteTint
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // s3dSetMaterialPaletteEntryTint



#pragma optimize("y", off)
// 0x0049ff51
int CDisplay::SetDagSpriteTint(int dag, char* color)
{
    if (!dag || !color)
        goto fail;
    {
        int sprite = _imp__t3dGetDagSprite(dag);  // 0x007f99fc
        if (!sprite)
            goto fail;
        if (color[2] == 0 && color[1] == 0 && color[0] == 0) {
            ((char*)&dag)[2] |= (char)0xFF;
            ((char*)&dag)[0] |= (char)0xFF;
            ((char*)&dag)[1] |= (char)0xFF;
            color = (char*)&dag;
        }
        if (*(int*)sprite != 0x14) {
            if (*(int*)sprite != 0x48) goto fail;
        } else {
            sprite = _imp__s3dGetSkinAttachedToHierarchicalSprite(0, sprite);  // 0x007f9848
        }
        if (!sprite)
            goto fail;
        {
            int mp = _imp__s3dGetDMSpriteMaterialPalette(sprite);  // 0x007f9834
            if (!mp)
                goto fail;
            int n = _imp__s3dGetNumMaterialPaletteEntries(World, mp);  // 0x007f983c
            for (int i = 0; i < n; i++) {
                s3dSetMaterialPaletteEntryTint(World, mp, i, color);   // 0x007f9874
                *(int*)(mp + 0x20) = 1;
            }
            return 1;
        }
    }
fail:
    return 0;
}
#pragma optimize("", on)
