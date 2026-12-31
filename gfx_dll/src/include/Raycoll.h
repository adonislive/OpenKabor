/* Raycoll.h -- what a ray hit: a record that s3dcoll and Pcloud share. Its name is as in the Mac and PPC clients' symbols; the header's
   own name is ours. */
#ifndef RAYCOLL_H
#define RAYCOLL_H

struct T3D_tagACTORINSTANCE;                /* Zoneapi.h's */

typedef struct S3D_RAYCOLLISION {           /* what s3dCollideRaySegmentWithWorldEx 0x10005460 reports; 0x14 */
    struct T3D_tagACTORINSTANCE* actor;     /* 0x00 the actor hit, or the region when it was the region's own mesh; 0: none */
    void* sprite;                           /* 0x04 the sprite hit, or what stands for it (hitSprite in s3dcoll.h) */
    unsigned int regionFlags;               /* 0x08 the flags, of those asked for, of the region that stopped the ray; 0: none did */
    int face;                               /* 0x0C the face hit, -1: none */
    float fraction;                         /* 0x10 how far along the ray the hit is, 0..1 (1: nothing hit) */
} S3D_RAYCOLLISION;

#endif
