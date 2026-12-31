/* 0x10080d10 t3dReadDib: reads an 8-bit picture from a pack file into shared memory; _t3dFastFileReadDibToSharedMemory 0x100727c0 does the
   work, and its answer is given: 0, or -1 to -7. The Mac client's file list has this function in SRC/support/Dib.c; here it stands
   between two functions of T3dinit.c. */
typedef struct FastFilePack FastFilePack;     /* an open pack file */
typedef struct T3D_tagBMINFO T3D_tagBMINFO;   /* a texture: T3dbminfo.h */

int _t3dFastFileReadDibToSharedMemory(FastFilePack* pack, char* name, T3D_tagBMINFO* texture);   /* 0x100727c0 */

int t3dReadDib(FastFilePack* pack, char* name, T3D_tagBMINFO* texture)
{
    return _t3dFastFileReadDibToSharedMemory(pack, name, texture);
}
