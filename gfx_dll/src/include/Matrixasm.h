/* Matrixasm.h -- a point turned and moved by a 4 x 3 matrix: *to = *from * matrix. It is for the five functions
   only: transformVerticesByMatrix 0x1004b200, s3dTransformDMSkinSpriteVerticesToEyeSpace3 0x1004b3e0,
   s3dTransformDMSkinSpriteToWorldSpace2 0x1004b5f0, s3dTransformObjectDMSpriteToEyeSpace2 0x1004e200 and
   s3dTransformObjectDAGDMSpriteToEyeSpace2 0x1004e730. Nothing else belongs in this file. That the original was assembly
   here is concluded from the code, no text in the DLL says so: the block is the same in all five, byte for byte but for the places of
   from, matrix and to; two of them save ebx around it; and VC6 makes fmul [mem] from C where it has fld [mem] and fmulp st(1), a pair
   none of the 6,907 solved functions of eqgame.exe and this DLL has. The name
   of the file and of the macro are ours. */
#ifndef MATRIXASM_H
#define MATRIXASM_H

/* from, matrix, to: the caller's own pointer variables, to three floats, twelve floats (the last three are the move) and three floats.
   A macro, because the code reads the caller's variables where they are. */
#define TRANSFORM_POINT_ASM(from, matrix, to) \
    __asm { mov ecx, dword ptr [from] } \
    __asm { mov eax, dword ptr [matrix] } \
    __asm { fld dword ptr [eax + 24h] } \
    __asm { mov ebx, dword ptr [to] } \
    __asm { fld dword ptr [eax] } \
    __asm { fld dword ptr [eax + 0ch] } \
    __asm { fld dword ptr [eax + 18h] } \
    __asm { fld dword ptr [ecx + 8] } \
    __asm { fmulp st(1), st } \
    __asm { fld dword ptr [ecx + 4] } \
    __asm { fmulp st(2), st } \
    __asm { fld dword ptr [ecx] } \
    __asm { fmulp st(3), st } \
    __asm { faddp st(1), st } \
    __asm { faddp st(1), st } \
    __asm { faddp st(1), st } \
    __asm { fld dword ptr [eax + 28h] } \
    __asm { fld dword ptr [eax + 4] } \
    __asm { fld dword ptr [eax + 10h] } \
    __asm { fld dword ptr [eax + 1ch] } \
    __asm { fld dword ptr [ecx + 8] } \
    __asm { fmulp st(1), st } \
    __asm { fld dword ptr [ecx + 4] } \
    __asm { fmulp st(2), st } \
    __asm { fld dword ptr [ecx] } \
    __asm { fmulp st(3), st } \
    __asm { faddp st(1), st } \
    __asm { faddp st(1), st } \
    __asm { faddp st(1), st } \
    __asm { fld dword ptr [eax + 2ch] } \
    __asm { fld dword ptr [eax + 8] } \
    __asm { fld dword ptr [eax + 14h] } \
    __asm { fld dword ptr [eax + 20h] } \
    __asm { fld dword ptr [ecx + 8] } \
    __asm { fmulp st(1), st } \
    __asm { fld dword ptr [ecx + 4] } \
    __asm { fmulp st(2), st } \
    __asm { fld dword ptr [ecx] } \
    __asm { fmulp st(3), st } \
    __asm { faddp st(1), st } \
    __asm { faddp st(1), st } \
    __asm { faddp st(1), st } \
    __asm { fstp dword ptr [ebx + 8] } \
    __asm { fstp dword ptr [ebx + 4] } \
    __asm { fstp dword ptr [ebx] }

#endif
