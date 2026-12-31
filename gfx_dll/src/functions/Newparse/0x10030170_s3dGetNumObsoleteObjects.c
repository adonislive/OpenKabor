/* 0x10030170 s3dGetNumObsoleteObjects: how many objects in an old form the loader of binary worlds has met since the last call: track definitions
   whose frames are not packed (_t3dParseBinaryTrackDef 0x1002cee0) and mesh definitions made with s3dDefineDMSprite (_t3dParseBinaryDMSpriteDef
   0x1002ef40). The count starts at 0 again. */
extern int t3dgn_NumObseleteObjects;   /* 0x102089c8 */

int __cdecl s3dGetNumObsoleteObjects(void)   /* 0x10030170 */
{
    int count = t3dgn_NumObseleteObjects;   /* 0x102089c8 */

    t3dgn_NumObseleteObjects = 0;
    return count;
}
