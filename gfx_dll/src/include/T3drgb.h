/* T3drgb.h -- a color as four bytes. The name is as in the Mac client's symbols; the header's own name is ours. It stands alone, not in
   Renderinfo.h: with one more record declared, CParticleSystem::ReadEmitterDefData 0x10058960 gets two instructions swapped. */
#ifndef T3DRGB_H
#define T3DRGB_H

typedef struct T3D_RGB {                    /* the Mac's s3dCulledColorConvertWithTint takes one; here s3dCulledColorConvertWithTint_C 0x1007a6a0 */
    unsigned char b, g, r, a;               /* 0x00 */
} T3D_RGB;

#endif
