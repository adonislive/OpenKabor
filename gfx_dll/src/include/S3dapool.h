/* S3dapool.h -- memory taken in big pieces (pools) and given out in small ones; nothing is given back one by one.
   "S3dapool" is a hint from the Mac client's file list (SRC/database/S3dapool.c); nothing in this DLL names the file. */
#ifndef S3DAPOOL_H
#define S3DAPOOL_H

#include "World.h"

typedef struct S3D_ALLOCATIONPOOL {         /* the name is the PPC client's (s3dDetatchAllocationPoolFromWorldChain,
                                               here 0x1001fd80, takes one). 0x1001fbb0 */
    int type;                               /* 0x00 always 0x53 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x10: the pool is of kind 1 */
    int shareCount;                         /* 0x10 as long as this is not 0 the pool stays */
    unsigned int size;                      /* 0x14 how much it has to give out, in bytes */
    unsigned int used;                      /* 0x18 how much is given out */
    unsigned int fullSize;                  /* 0x1C from here on the pool counts as full and leaves its list; 98 % of size */
    char* memory;                           /* 0x20 right behind this header */
    int kind;                               /* 0x24 1: it stays when the world is emptied; every other one goes */
    struct S3D_ALLOCATIONPOOL* next;        /* 0x28 */
    struct S3D_ALLOCATIONPOOL* previous;    /* 0x2C */
} S3D_ALLOCATIONPOOL;

void* __cdecl t3dAllocateMemory(unsigned int size);                                     /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                               /* 0x100813a0 */

#endif
