; RenderFunctions.asm -- the 21 pieces at 0x10081400..0x100823aa that are assembly in the DLL: other versions of the loops in
; RenderFunctions, eleven plain and ten for 3DNow!. Nothing in the DLL calls them. The only .asm file the tools accept; built
; with MASM 6.13.7299, most likely the original's too. The names are ours.
;
; _x87 and _3DNow say which version it is, as _C does in the DLL's own t3dFloatInvSqrt_C. The comment in front of each piece names the C
; function with the same arguments. In all of them used[i] is 0 for a vertex to leave out, a point / normal / color is 3 numbers
; (12 bytes), and m is float[4][3]. The records are in RenderFunctions.h.
; The loops start on 32 bytes, so the segment needs more than the usual 16. PAGE comes out as 64 in the object file, and 0x10081400
; is the first multiple of 64 after the function before it.

        .586
        .MMX
        .K3D

_TEXT   SEGMENT PAGE PUBLIC USE32 'CODE'
_TEXT   ENDS
_DATA   SEGMENT PAGE PUBLIC USE32 'DATA'
_DATA   ENDS
        ASSUME  CS:FLAT, DS:FLAT, SS:FLAT, ES:FLAT
        OPTION  LANGUAGE:C

EXTERN  g_pColorToFloat:DWORD              ; points to _t3dgGlobals.colorToFloat, 0x10a4df20
EXTERN  _t3dgGlobals:BYTE               ; the globals record, 0x10a47ed8 (T3dglob.h)
EXTERN  t3dFloatInvSqrt:DWORD           ; 0x10a50f50, points to the function for 1 / square root

PUBLIC  g_f255, g_fOne, g_fZero, g_fNotNeeded, g_fMinusOne, g_dwSignOfFloat

_DATA   SEGMENT
g_f255          REAL4   255.0           ; 0x100f99c0
g_fOne          REAL4   1.0             ; 0x100f99c4
g_fZero         REAL4   0.0             ; 0x100f99c8
g_fNotNeeded    REAL4   0.0             ; 0x100f99cc: a place to store what is not needed
g_fMinusOne     REAL4   -1.0            ; 0x100f99d0: not used
g_dwSignOfFloat DWORD   80000000h       ; 0x100f99d4: the sign of a float
_DATA   ENDS

_TEXT   SEGMENT

; ---------------------------------------------------------------------------------------------------------------- plain

; 0x10081400, as s3dTransform4x3_C 0x1007a530: to = from * m
; (from, to, m, count)
transformVertices_x87 PROC
        push    esi
        mov     eax, dword ptr [esp + 16]       ; m
        mov     esi, dword ptr [esp + 8]        ; from
        mov     ecx, dword ptr [esp + 20]       ; count
        mov     edx, dword ptr [esp + 12]       ; to
        ALIGN   32
next:
        fld     dword ptr [eax]
        fmul    dword ptr [esi]
        fld     dword ptr [eax + 12]
        fmul    dword ptr [esi + 4]
        faddp   st(1), st
        fld     dword ptr [eax + 24]
        fmul    dword ptr [esi + 8]
        faddp   st(1), st
        fadd    dword ptr [eax + 36]
        fstp    dword ptr [edx]
        fld     dword ptr [eax + 4]
        fmul    dword ptr [esi]
        fld     dword ptr [eax + 16]
        fmul    dword ptr [esi + 4]
        faddp   st(1), st
        fld     dword ptr [eax + 28]
        fmul    dword ptr [esi + 8]
        faddp   st(1), st
        fadd    dword ptr [eax + 40]
        fstp    dword ptr [edx + 4]
        fld     dword ptr [eax + 8]
        fmul    dword ptr [esi]
        fld     dword ptr [eax + 20]
        fmul    dword ptr [esi + 4]
        faddp   st(1), st
        fld     dword ptr [eax + 32]
        fmul    dword ptr [esi + 8]
        faddp   st(1), st
        add     esi, 12
        add     edx, 12
        dec     ecx
        fadd    dword ptr [eax + 44]
        fstp    dword ptr [edx - 4]
        jne     next
        pop     esi
        ret
transformVertices_x87 ENDP

; 0x1008147a, as s3dCulledTransform4x3_C 0x1007a4b0: to = from * m, for the vertices in use
; (from, to, m, count, used)
transformUsedVertices_x87 PROC
        push    esi
        push    edi
        mov     eax, dword ptr [esp + 20]       ; m
        mov     esi, dword ptr [esp + 12]       ; from
        mov     ecx, dword ptr [esp + 24]       ; count
        mov     edi, dword ptr [esp + 16]       ; to
        mov     edx, dword ptr [esp + 28]       ; used
        ALIGN   32
next:
        cmp     byte ptr [edx], 0
        je      skip
        fld     dword ptr [eax]
        fmul    dword ptr [esi]
        fld     dword ptr [eax + 12]
        fmul    dword ptr [esi + 4]
        faddp   st(1), st
        fld     dword ptr [eax + 24]
        fmul    dword ptr [esi + 8]
        faddp   st(1), st
        fadd    dword ptr [eax + 36]
        fstp    dword ptr [edi]
        fld     dword ptr [eax + 4]
        fmul    dword ptr [esi]
        fld     dword ptr [eax + 16]
        fmul    dword ptr [esi + 4]
        faddp   st(1), st
        fld     dword ptr [eax + 28]
        fmul    dword ptr [esi + 8]
        faddp   st(1), st
        fadd    dword ptr [eax + 40]
        fstp    dword ptr [edi + 4]
        fld     dword ptr [eax + 8]
        fmul    dword ptr [esi]
        fld     dword ptr [eax + 20]
        fmul    dword ptr [esi + 4]
        faddp   st(1), st
        fld     dword ptr [eax + 32]
        fmul    dword ptr [esi + 8]
        faddp   st(1), st
        fadd    dword ptr [eax + 44]
        fstp    dword ptr [edi + 8]
skip:
        inc     edx
        add     esi, 12
        add     edi, 12
        dec     ecx
        jne     next
        pop     edi
        pop     esi
        ret
transformUsedVertices_x87 ENDP

; 0x10081501, as s3dCulledColorConvert_C 0x1007a5b0: colors from 0..1 to 0..255, in place. A color is compared with 1.0 as a whole
; number without a sign, so one below 0 becomes 255 here, not 0 as in the C version; nothing jumps to the three places that store 0
; (color, count, used)
convertVertexColors_x87 PROC
        push    ebx
        mov     eax, dword ptr [esp + 8]        ; color
        mov     ecx, dword ptr [esp + 12]       ; count
        mov     ebx, dword ptr [esp + 16]       ; used
        fld     g_f255
        mov     edx, dword ptr g_fOne
        ALIGN   32
next:
        cmp     byte ptr [ebx], 0
        je      skip
        cmp     dword ptr [eax], edx
        jbe     red
        mov     dword ptr [eax], 255
        jmp     green_test
        mov     dword ptr [eax], 0
        jmp     green_test
red:
        fld     dword ptr [eax]
        fmul    st, st(1)
        fistp   dword ptr [eax]
green_test:
        cmp     dword ptr [eax + 4], edx
        jbe     green
        mov     dword ptr [eax + 4], 255
        jmp     blue_test
        mov     dword ptr [eax + 4], 0
        jmp     blue_test
green:
        fld     dword ptr [eax + 4]
        fmul    st, st(1)
        fistp   dword ptr [eax + 4]
blue_test:
        cmp     dword ptr [eax + 8], edx
        jbe     blue
        mov     dword ptr [eax + 8], 255
        jmp     skip
        mov     dword ptr [eax + 8], 0
        jmp     skip
blue:
        fld     dword ptr [eax + 8]
        fmul    st, st(1)
        fistp   dword ptr [eax + 8]
skip:
        add     eax, 12
        inc     ebx
        dec     ecx
        jne     next
        fstp    g_fNotNeeded
        pop     ebx
        ret
convertVertexColors_x87 ENDP

; 0x1008158c, as s3dCulledColorConvertWithTint_C 0x1007a6a0: colors from 0..1 to 0..scale, in place. scale is blue, green, red. Only
; for used[i] = 1. A color below 0 comes out as a far too large number, not as 0
; (color, count, used, scale)
convertVertexColorsScaledBGR_x87 PROC
        push    esi
        push    edi
        push    ebx
        mov     eax, dword ptr [esp + 16]       ; color
        mov     ecx, dword ptr [esp + 20]       ; count
        mov     ebx, dword ptr [esp + 24]       ; used
        mov     esi, dword ptr [esp + 28]       ; scale
        fld     g_f255
        mov     edx, dword ptr g_fOne
        movzx   edi, byte ptr [esi]
        push    edi                             ; [esp + 12]: scale of blue
        movzx   edi, byte ptr [esi + 1]
        push    edi                             ; [esp + 8]: scale of green
        movzx   edi, byte ptr [esi + 2]
        push    edi                             ; [esp + 4]: scale of red
        sub     esp, 4                          ; [esp]: the color, 0..255
        ALIGN   32
next:
        cmp     byte ptr [ebx], 1
        jne     skip
        mov     edi, dword ptr [esp + 4]
        cmp     dword ptr [eax], edx
        jg      red_full
        fld     dword ptr [eax]
        fmul    st, st(1)
        fistp   dword ptr [esp]
        imul    edi, dword ptr [esp]
        shr     edi, 8
        mov     dword ptr [eax], edi
        jmp     green
red_full:
        mov     dword ptr [eax], edi
green:
        mov     edi, dword ptr [esp + 8]
        cmp     dword ptr [eax + 4], edx
        jg      green_full
        fld     dword ptr [eax + 4]
        fmul    st, st(1)
        fistp   dword ptr [esp]
        imul    edi, dword ptr [esp]
        shr     edi, 8
        mov     dword ptr [eax + 4], edi
        jmp     blue
green_full:
        mov     dword ptr [eax + 4], edi
blue:
        mov     edi, dword ptr [esp + 12]
        cmp     dword ptr [eax + 8], edx
        jg      blue_full
        fld     dword ptr [eax + 8]
        fmul    st, st(1)
        fistp   dword ptr [esp]
        imul    edi, dword ptr [esp]
        shr     edi, 8
        mov     dword ptr [eax + 8], edi
        jmp     skip
blue_full:
        mov     dword ptr [eax + 8], edi
skip:
        add     eax, 12
        inc     ebx
        dec     ecx
        jne     next
        fstp    g_fNotNeeded
        add     esp, 16
        pop     ebx
        pop     edi
        pop     esi
        ret
convertVertexColorsScaledBGR_x87 ENDP

; 0x10081635, as s3dCulledDirectionalLightSourceEffect_C 0x1007ae30: color += light * -(normal . direction), where that is not negative; the sign is
; tested in memory
; (direction, light, normal, color, count, used)
addDirectionalLightSignTest_x87 PROC
        sub     esp, 16
        mov     eax, dword ptr [esp + 20]       ; direction
        mov     ecx, dword ptr [eax]
        mov     edx, dword ptr [eax + 4]
        mov     eax, dword ptr [eax + 8]
        mov     dword ptr [esp], eax
        mov     eax, dword ptr [esp + 24]       ; light
        push    edi
        mov     edi, dword ptr [esp + 40]       ; count
        mov     dword ptr [esp + 24], ecx       ; the places of the first two arguments are used again
        mov     ecx, dword ptr [eax]
        mov     dword ptr [esp + 8], edx
        mov     edx, dword ptr [eax + 4]
        mov     eax, dword ptr [eax + 8]
        mov     dword ptr [esp + 28], ecx
        mov     dword ptr [esp + 12], edx
        mov     dword ptr [esp + 16], eax
        mov     ecx, dword ptr [esp + 36]       ; color
        mov     edx, dword ptr [esp + 32]       ; normal
        push    esi
        mov     esi, dword ptr [esp + 48]       ; used
        lea     eax, g_fNotNeeded
        ALIGN   32
next:                                           ; direction: [esp + 28], [esp + 12], [esp + 8]; light: [esp + 32], [esp + 16], [esp + 20]
        cmp     byte ptr [esi], 0
        je      skip
        fld     dword ptr [edx]
        fmul    dword ptr [esp + 28]
        fld     dword ptr [edx + 8]
        fmul    dword ptr [esp + 8]
        faddp   st(1), st
        fld     dword ptr [edx + 4]
        fmul    dword ptr [esp + 12]
        faddp   st(1), st
        fchs
        fst     dword ptr [eax]
        cmp     dword ptr [eax], 0
        js      dark
        fld     dword ptr [esp + 32]
        fmul    st, st(1)
        fadd    dword ptr [ecx]
        fstp    dword ptr [ecx]
        fld     dword ptr [esp + 16]
        fmul    st, st(1)
        fadd    dword ptr [ecx + 4]
        fstp    dword ptr [ecx + 4]
        fld     dword ptr [esp + 20]
        fmul    st, st(1)
        fadd    dword ptr [ecx + 8]
        fstp    dword ptr [ecx + 8]
dark:
        fstp    st(0)
skip:
        add     edx, 12
        add     ecx, 12
        inc     esi
        dec     edi
        jne     next
        pop     esi
        pop     edi
        add     esp, 16
        ret
addDirectionalLightSignTest_x87 ENDP

; 0x100816da, as s3dCulledDirectionalLightSourceEffect_C 0x1007ae30 and 0x10081635: the sum is compared with 0.0
; (direction, light, normal, color, count, used)
addDirectionalLightFloatCompare_x87 PROC
        sub     esp, 24
        push    edi
        push    ebx
        mov     edi, dword ptr [esp + 40]       ; light
        mov     eax, dword ptr [esp + 36]       ; direction
        fld     qword ptr [edi]                 ; two floats at once
        mov     ecx, dword ptr [eax + 8]
        fstp    qword ptr [esp + 12]
        mov     ebx, dword ptr [edi + 8]
        fld     qword ptr [eax]
        mov     dword ptr [esp + 8], ebx
        fstp    qword ptr [esp + 24]
        mov     dword ptr [esp + 20], ecx
        mov     ebx, dword ptr [esp + 56]       ; used
        mov     edi, dword ptr [esp + 52]       ; count
        mov     edx, dword ptr [esp + 44]       ; normal
        mov     ecx, dword ptr [esp + 48]       ; color
        lea     eax, g_fNotNeeded
        ALIGN   32
next:                                           ; direction: [esp + 24], [esp + 28], [esp + 20]; light: [esp + 12], [esp + 16], [esp + 8]
        cmp     byte ptr [ebx], 0
        je      skip
        fld     dword ptr [edx]
        fmul    dword ptr [esp + 24]
        fld     dword ptr [edx + 8]
        fmul    dword ptr [esp + 20]
        faddp   st(1), st
        fld     dword ptr [edx + 4]
        fmul    dword ptr [esp + 28]
        faddp   st(1), st
        fchs
        fcom    g_fZero
        fnstsw  ax
        test    ax, 4100h
        jne     dark
        fld     st(0)
        fmul    dword ptr [esp + 12]
        fadd    dword ptr [ecx]
        fstp    dword ptr [ecx]
        fld     dword ptr [esp + 16]
        fmul    st, st(1)
        fadd    dword ptr [ecx + 4]
        fstp    dword ptr [ecx + 4]
        fld     dword ptr [esp + 8]
        fmul    st, st(1)
        fadd    dword ptr [ecx + 8]
        fstp    dword ptr [ecx + 8]
dark:
        fstp    st(0)
skip:
        add     edx, 12
        add     ecx, 12
        inc     ebx
        dec     edi
        jne     next
        pop     ebx
        pop     edi
        add     esp, 24
        ret
addDirectionalLightFloatCompare_x87 ENDP

; 0x10081781, as s3dCulledPointLightSourceEffect_C 0x1007afa0: the light of a lamp at position; it falls with the square of the distance
; (position, light, point, normal, color, count, used)
addPointLight_x87 PROC
        sub     esp, 28
        push    esi
        push    edi
        push    ebx
        push    ebp
        mov     edi, dword ptr [esp + 52]       ; light
        mov     eax, dword ptr [esp + 48]       ; position
        fld     qword ptr [edi]
        mov     ecx, dword ptr [eax + 8]
        fstp    qword ptr [esp + 24]
        mov     ebx, dword ptr [edi + 8]
        fld     qword ptr [eax]
        mov     dword ptr [esp + 20], ebx
        fstp    qword ptr [esp + 36]
        mov     dword ptr [esp + 32], ecx
        mov     esi, dword ptr [esp + 56]       ; point
        mov     edi, dword ptr [esp + 60]       ; normal
        mov     ebx, dword ptr [esp + 64]       ; color
        mov     ebp, dword ptr [esp + 72]       ; used
        mov     ecx, dword ptr [esp + 68]       ; count
        ALIGN   32
next:                                           ; position: [esp + 36], [esp + 40], [esp + 32]; light: [esp + 24], [esp + 28], [esp + 20]
        cmp     byte ptr [ebp], 0
        je      skip
        fld     dword ptr [esp + 36]
        fsub    dword ptr [esi]
        fld     dword ptr [esp + 40]
        fsub    dword ptr [esi + 4]
        fld     dword ptr [esp + 32]
        fsub    dword ptr [esi + 8]
        fld     st(2)
        fmul    dword ptr [edi]
        fld     dword ptr [edi + 4]
        fmul    st, st(3)
        faddp   st(1), st
        fld     dword ptr [edi + 8]
        fmul    st, st(2)
        faddp   st(1), st
        fst     dword ptr [esp + 16]            ; the way to the lamp . normal
        fcomp   g_fZero
        fnstsw  ax
        test    ax, 4100h
        jne     dark
        fld     st(2)
        fmul    st, st(3)
        fld     st(2)
        fmul    st, st(3)
        faddp   st(1), st
        fld     st(1)
        fmul    st, st(2)
        push    ecx
        sub     esp, 4
        faddp   st(1), st
        fstp    dword ptr [esp]
        fstp    st(0)
        fstp    st(0)
        fstp    st(0)
        call    t3dFloatInvSqrt                 ; 1 / distance
        add     esp, 4
        pop     ecx
        fld     st(0)
        fmul    st, st(1)
        fmulp   st(1), st
        fmul    dword ptr [esp + 16]
        fld     st(0)
        fmul    dword ptr [esp + 24]
        fadd    dword ptr [ebx]
        fstp    dword ptr [ebx]
        fld     st(0)
        fmul    dword ptr [esp + 28]
        fadd    dword ptr [ebx + 4]
        fstp    dword ptr [ebx + 4]
        fmul    dword ptr [esp + 20]
        fadd    dword ptr [ebx + 8]
        fstp    dword ptr [ebx + 8]
        add     ebx, 12
        add     edi, 12
        add     esi, 12
        inc     ebp
        dec     ecx
        jne     next
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        add     esp, 28
        ret
dark:
        fstp    st(0)
        fstp    st(0)
        fstp    st(0)
skip:
        add     ebx, 12
        add     edi, 12
        add     esi, 12
        inc     ebp
        dec     ecx
        jne     next
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        add     esp, 28
        ret
addPointLight_x87 ENDP

; 0x1008188b, as s3dCulledScaledDirectionalLightSourceEffect_C 0x1007aee0: 0x100816da times a number from a table by each vertex's fourth byte
; (direction, light, normal, scale, color, count, used)
addDirectionalLightScaled_x87 PROC
        sub     esp, 24
        push    esi
        push    edi
        push    ebx
        mov     eax, dword ptr [esp + 40]       ; direction
        mov     ecx, dword ptr [esp + 44]       ; light
        mov     edx, dword ptr [eax]
        mov     ebx, dword ptr [ecx]
        mov     dword ptr [esp + 32], edx
        mov     dword ptr [esp + 20], ebx
        mov     edx, dword ptr [eax + 4]
        mov     ebx, dword ptr [ecx + 4]
        mov     dword ptr [esp + 28], edx
        mov     dword ptr [esp + 16], ebx
        mov     edx, dword ptr [eax + 8]
        mov     ebx, dword ptr [ecx + 8]
        mov     dword ptr [esp + 24], edx
        mov     dword ptr [esp + 12], ebx
        mov     eax, dword ptr [esp + 52]       ; scale
        mov     esi, dword ptr [esp + 64]       ; used
        lea     ebx, [eax + 3]
        mov     ecx, dword ptr [esp + 60]       ; count
        mov     edx, dword ptr [esp + 56]       ; color
        mov     edi, dword ptr [esp + 48]       ; normal
next:                                           ; direction: [esp + 32], [esp + 28], [esp + 24]; light: [esp + 20], [esp + 16], [esp + 12]
        cmp     byte ptr [esi], 0
        je      skip
        fld     dword ptr [edi]
        fmul    dword ptr [esp + 32]
        fld     dword ptr [edi + 8]
        fmul    dword ptr [esp + 24]
        faddp   st(1), st
        fld     dword ptr [edi + 4]
        fmul    dword ptr [esp + 28]
        faddp   st(1), st
        fchs
        fcom    g_fZero
        fnstsw  ax
        test    ah, 41h
        jne     dark
        xor     eax, eax
        mov     al, byte ptr [ebx]
        fld     real4 ptr _t3dgGlobals[eax * 4 + 6048h]   ; colorToFloat: a byte as a number, 0..1
        fld     st(0)
        fmul    dword ptr [esp + 20]
        fmul    st, st(2)
        fadd    dword ptr [edx]
        fstp    dword ptr [edx]
        fld     st(0)
        fmul    dword ptr [esp + 16]
        fmul    st, st(2)
        fadd    dword ptr [edx + 4]
        fstp    dword ptr [edx + 4]
        fmul    dword ptr [esp + 12]
        fmul    st, st(1)
        fadd    dword ptr [edx + 8]
        fstp    dword ptr [edx + 8]
dark:
        fstp    st(0)
skip:
        add     edi, 12
        add     edx, 12
        add     ebx, 4
        inc     esi
        dec     ecx
        jne     next
        pop     ebx
        pop     edi
        pop     esi
        add     esp, 24
        ret
addDirectionalLightScaled_x87 ENDP

; 0x1008194b, no C function has the same arguments: screen vertices with texture and color, no fog. places[i] = the screen vertex
; a vertex became. The texture coordinates are scaled by view's second and third number and by 1 / z
; (count, used, point, coord, color, view, to, places)
makeScreenVerticesNoFog_x87 PROC
        push    esi
        push    edi
        push    ebx
        push    ebp
        sub     esp, 4
        mov     eax, dword ptr [esp + 24]       ; count
        mov     ebx, dword ptr [esp + 52]       ; places
        mov     dword ptr [esp], eax
        mov     ecx, dword ptr [esp + 44]       ; view
        mov     eax, dword ptr [esp + 48]       ; to
        mov     edx, dword ptr [esp + 32]       ; point
        mov     esi, dword ptr [esp + 40]       ; color
        mov     edi, dword ptr [esp + 36]       ; coord
        mov     ebp, dword ptr [esp + 28]       ; used
        ALIGN   32
next:
        cmp     byte ptr [ebp], 0
        je      skip
        fld     g_fOne
        fdiv    dword ptr [edx + 8]             ; 1 / z
        push    ebp
        push    ebx
        push    edi
        mov     ebp, dword ptr [ecx]
        mov     ebx, dword ptr [esi]
        shl     ebp, 24
        mov     edi, dword ptr [esi + 4]
        shl     ebx, 16
        or      ebp, ebx
        shl     edi, 8
        or      ebp, edi
        or      ebp, dword ptr [esi + 8]
        mov     dword ptr [eax + 16], ebp       ; color
        pop     edi
        pop     ebx
        pop     ebp
        fst     dword ptr [eax + 12]            ; rhw
        fld     dword ptr [ecx + 12]
        fadd    dword ptr [edi]
        fmul    dword ptr [ecx + 4]
        fmul    st, st(1)
        fstp    dword ptr [eax + 24]            ; tu
        fld     dword ptr [edi + 4]
        fadd    dword ptr [ecx + 16]
        fmul    dword ptr [ecx + 8]
        fmul    st, st(1)
        fstp    dword ptr [eax + 28]            ; tv
        fld     dword ptr [ecx + 20]
        fmul    st, st(1)
        fmul    dword ptr [edx]
        fadd    dword ptr [ecx + 28]
        fstp    dword ptr [eax]                 ; x
        fld     dword ptr [edx + 4]
        fmul    dword ptr [ecx + 24]
        fmul    st, st(1)
        fsubr   dword ptr [ecx + 32]
        fstp    dword ptr [eax + 4]             ; y
        fld     dword ptr [ecx + 40]
        fmul    st, st(1)
        fmul    dword ptr [ecx + 36]
        fsubr   dword ptr [ecx + 36]
        fstp    dword ptr [eax + 8]             ; z
        mov     dword ptr [ebx], eax
        fstp    st(0)
        add     eax, 32
skip:
        add     edx, 12
        add     edi, 8
        add     esi, 12
        inc     ebp
        add     ebx, 4
        dec     dword ptr [esp]
        jne     next
        add     esp, 4
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        ret
makeScreenVerticesNoFog_x87 ENDP

; 0x10081a1a, as s3dTransformDMSpriteToD3DScreenSpaceText1_C 0x1007a950: screen vertices with texture, color and fog. Gives the place after
; the last one
; (count, index, used, point, coord, color, view, to, indexes)
makeScreenVerticesWithFog_x87 PROC
        push    esi
        push    edi
        push    ebx
        push    ebp
        sub     esp, 8                          ; [esp]: 1 / z; [esp + 4]: fog
        mov     edi, dword ptr [esp + 56]       ; to
        mov     esi, dword ptr [esp + 52]       ; view
        mov     ebp, dword ptr [esp + 44]       ; coord
        mov     ebx, dword ptr [esp + 40]       ; point
next:
        mov     eax, dword ptr [esp + 36]       ; used
        cmp     byte ptr [eax], 0
        je      skip
        fld     g_fOne
        fdiv    dword ptr [ebx + 8]
        mov     eax, dword ptr [esp + 48]       ; color
        mov     ecx, dword ptr [esi]
        shl     ecx, 8
        mov     edx, dword ptr [eax]
        or      ecx, edx
        mov     edx, dword ptr [eax + 4]
        shl     ecx, 8
        or      ecx, edx
        mov     edx, dword ptr [eax + 8]
        shl     ecx, 8
        or      ecx, edx
        mov     dword ptr [edi + 16], ecx       ; color
        fstp    dword ptr [esp]
        fld     dword ptr [ebx + 8]
        fsub    dword ptr [esi + 8]
        fmul    dword ptr [esi + 4]
        fistp   dword ptr [esp + 4]
        mov     ecx, dword ptr [esp + 4]
        cmp     ecx, 255
        jle     not_over
        mov     ecx, 255
        jmp     fog
not_over:
        test    ecx, ecx
        jge     fog
        xor     ecx, ecx
fog:
        fld     dword ptr [esp]
        mov     eax, 255
        fstp    dword ptr [edi + 12]            ; rhw
        sub     eax, ecx
        mov     ecx, dword ptr [esp + 60]       ; indexes
        mov     dword ptr [esp + 4], eax
        shl     eax, 24
        mov     dword ptr [edi + 20], eax       ; specular
        mov     eax, dword ptr [esp + 32]       ; index
        fld     dword ptr [esi + 12]
        fadd    dword ptr [ebp]
        fstp    dword ptr [edi + 24]            ; tu
        fld     dword ptr [ebp + 4]
        fadd    dword ptr [esi + 16]
        fstp    dword ptr [edi + 28]            ; tv
        fld     dword ptr [esi + 20]
        fmul    dword ptr [ebx]
        fmul    dword ptr [esp]
        fadd    dword ptr [esi + 28]
        fstp    dword ptr [edi]                 ; x
        fld     dword ptr [ebx + 4]
        fmul    dword ptr [esi + 24]
        fmul    dword ptr [esp]
        fsubr   dword ptr [esi + 32]
        fstp    dword ptr [edi + 4]             ; y
        fld     dword ptr [esi + 40]
        fmul    dword ptr [esp]
        fmul    dword ptr [esi + 36]
        fsubr   dword ptr [esi + 36]
        fstp    dword ptr [edi + 8]             ; z
        mov     dword ptr [ecx], eax
        inc     eax
        mov     dword ptr [esp + 32], eax
        add     edi, 32
skip:
        mov     eax, dword ptr [esp + 48]
        mov     edx, dword ptr [esp + 36]
        mov     ecx, dword ptr [esp + 60]
        add     eax, 12
        mov     dword ptr [esp + 48], eax
        mov     eax, dword ptr [esp + 28]       ; count
        add     ebx, 12
        add     ebp, 8
        inc     edx
        add     ecx, 4
        dec     eax
        mov     dword ptr [esp + 36], edx
        mov     dword ptr [esp + 60], ecx
        mov     dword ptr [esp + 28], eax
        jne     next
        add     esp, 8
        mov     eax, edi
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        ret
makeScreenVerticesWithFog_x87 ENDP

; --------------------------------------------------------------------------------------------------------------- 3DNow!

; 0x10081b34, as s3dTransform4x3_C 0x1007a530: to = from * m
; (from, to, m, count)
transformVertices_3DNow PROC
        push    esi
        push    edi
        mov     ecx, dword ptr [esp + 24]       ; count
        mov     edi, dword ptr [esp + 16]       ; to
        mov     esi, dword ptr [esp + 12]       ; from
        mov     eax, dword ptr [esp + 20]       ; m
        femms
        ALIGN   32
next:
        movq    mm0, qword ptr [esi]
        movq    mm2, qword ptr [eax]
        movq    mm1, mm0
        movq    mm3, qword ptr [eax + 12]
        punpckldq mm0, mm0                      ; x, x
        punpckhdq mm1, mm1                      ; y, y
        pfmul   mm2, mm0
        movd    mm5, dword ptr [esi + 8]
        pfmul   mm3, mm1
        punpckldq mm5, mm5                      ; z, z
        pfadd   mm2, mm3
        movq    mm6, qword ptr [eax + 24]
        pfmul   mm6, mm5
        add     esi, 12
        pfadd   mm2, mm6
        movq    mm7, mm2
        punpckldq mm7, mm7
        punpckhdq mm2, mm2
        pfadd   mm7, qword ptr [eax + 36]
        pfadd   mm2, qword ptr [eax + 40]
        movd    dword ptr [edi], mm7
        movd    dword ptr [edi + 4], mm2
        movd    mm6, dword ptr [eax + 8]
        movd    mm7, dword ptr [eax + 20]
        pfmul   mm6, mm0
        pfmul   mm7, mm1
        movd    mm3, dword ptr [eax + 32]
        pfadd   mm7, mm6
        pfmul   mm3, mm5
        add     edi, 12
        pfadd   mm7, mm3
        dec     ecx
        pfadd   mm7, qword ptr [eax + 44]
        movd    dword ptr [edi - 4], mm7
        jne     next
        femms
        pop     edi
        pop     esi
        ret
transformVertices_3DNow ENDP

; 0x10081be3, as s3dCulledTransform4x3_C 0x1007a4b0: to = from * m, for the vertices in use
; (from, to, m, count, used)
transformUsedVertices_3DNow PROC
        push    edi
        push    ebx
        mov     eax, dword ptr [esp + 20]       ; m
        mov     ebx, dword ptr [esp + 28]       ; used
        mov     ecx, dword ptr [esp + 24]       ; count
        mov     edx, dword ptr [esp + 12]       ; from
        mov     edi, dword ptr [esp + 16]       ; to
        femms
        movd    mm6, dword ptr [eax + 8]
        movd    mm7, dword ptr [eax + 20]
        psllq   mm7, 32
        por     mm6, mm7                        ; m[0][2], m[1][2]
        movq    mm2, qword ptr [eax]
        movq    mm3, qword ptr [eax + 12]
        prefetch byte ptr [edx]
        ALIGN   32
next:
        cmp     byte ptr [ebx], 0
        je      skip
        movq    mm0, qword ptr [edx]
        movq    mm4, qword ptr [eax + 24]
        movq    mm1, mm0
        movd    mm5, dword ptr [edx + 8]
        punpckldq mm0, mm0
        punpckhdq mm1, mm1
        pfmul   mm0, mm2
        punpckldq mm5, mm5
        pfmul   mm1, mm3
        pfadd   mm0, mm1
        pfmul   mm4, mm5
        movq    mm7, qword ptr [eax + 36]
        pfadd   mm0, mm4
        inc     ebx
        pfadd   mm0, mm7
        movq    mm4, qword ptr [edx]
        movq    qword ptr [edi], mm0
        pfmul   mm4, mm6
        movd    mm1, dword ptr [eax + 32]
        movq    mm7, mm4
        pfmul   mm1, mm5
        pfacc   mm7, mm7
        add     edi, 12
        pfadd   mm7, mm1
        add     edx, 12
        pfadd   mm7, qword ptr [eax + 44]
        dec     ecx
        movd    dword ptr [edi - 4], mm7
        jne     next
        femms
        pop     ebx
        pop     edi
        ret
skip:
        add     edi, 12
        add     edx, 12
        inc     ebx
        dec     ecx
        jne     next
        femms
        pop     ebx
        pop     edi
        ret
transformUsedVertices_3DNow ENDP

; 0x10081c9c, as s3dCulledColorConvert_C 0x1007a5b0: colors from 0..1 to 0..255, in place; the fraction is cut off
; (color, count, used)
convertVertexColors_3DNow PROC
        push    ebx
        push    edi
        mov     eax, dword ptr [esp + 12]       ; color
        mov     ecx, dword ptr [esp + 16]       ; count
        mov     ebx, dword ptr [esp + 20]       ; used
        femms
        movd    mm0, dword ptr g_f255
        mov     edx, dword ptr g_fOne
        ALIGN   32
next:
        cmp     byte ptr [ebx], 0
        je      skip
        mov     edi, dword ptr [eax]
        test    edi, edi
        js      red_0
        cmp     edi, edx
        jl      red
        mov     dword ptr [eax], 255
        jmp     green_test
red_0:
        mov     dword ptr [eax], 0
        jmp     green_test
red:
        movd    mm1, dword ptr [eax]
        pfmul   mm1, mm0
        pf2id   mm2, mm1
        movd    dword ptr [eax], mm2
green_test:
        mov     edi, dword ptr [eax + 4]
        test    edi, edi
        js      green_0
        cmp     edi, edx
        jl      green
        mov     dword ptr [eax + 4], 255
        jmp     blue_test
green_0:
        mov     dword ptr [eax + 4], 0
        jmp     blue_test
green:
        movd    mm1, dword ptr [eax + 4]
        pfmul   mm1, mm0
        pf2id   mm2, mm1
        movd    dword ptr [eax + 4], mm2
blue_test:
        mov     edi, dword ptr [eax + 8]
        test    edi, edi
        js      blue_0
        cmp     edi, edx
        jl      blue
        mov     dword ptr [eax + 8], 255
        jmp     skip
blue_0:
        mov     dword ptr [eax + 8], 0
        jmp     skip
blue:
        movd    mm1, dword ptr [eax + 8]
        pfmul   mm1, mm0
        pf2id   mm2, mm1
        movd    dword ptr [eax + 8], mm2
skip:
        add     eax, 12
        inc     ebx
        dec     ecx
        jne     next
        femms
        pop     edi
        pop     ebx
        ret
convertVertexColors_3DNow ENDP

; 0x10081d5b, as s3dCulledColorConvertWithTint_C 0x1007a6a0 and 0x1008158c, and like that one without 3DNow!; but here scale is red, green,
; blue, and any used[i] but 0 counts
; (color, count, used, scale)
convertVertexColorsScaledRGB_x87 PROC
        push    esi
        push    edi
        push    ebx
        mov     eax, dword ptr [esp + 16]       ; color
        mov     ecx, dword ptr [esp + 20]       ; count
        mov     ebx, dword ptr [esp + 24]       ; used
        mov     esi, dword ptr [esp + 28]       ; scale
        fld     g_f255
        mov     edx, dword ptr g_fOne
        movzx   edi, byte ptr [esi + 2]
        push    edi                             ; [esp + 12]: scale of blue
        movzx   edi, byte ptr [esi + 1]
        push    edi                             ; [esp + 8]: scale of green
        movzx   edi, byte ptr [esi]
        push    edi                             ; [esp + 4]: scale of red
        sub     esp, 4                          ; [esp]: the color, 0..255
        ALIGN   32
next:
        cmp     byte ptr [ebx], 0
        je      skip
        mov     edi, dword ptr [esp + 4]
        cmp     dword ptr [eax], edx
        jg      red_full
        fld     dword ptr [eax]
        fmul    st, st(1)
        fistp   dword ptr [esp]
        imul    edi, dword ptr [esp]
        shr     edi, 8
        mov     dword ptr [eax], edi
        jmp     green
red_full:
        mov     dword ptr [eax], edi
green:
        mov     edi, dword ptr [esp + 8]
        cmp     dword ptr [eax + 4], edx
        jg      green_full
        fld     dword ptr [eax + 4]
        fmul    st, st(1)
        fistp   dword ptr [esp]
        imul    edi, dword ptr [esp]
        shr     edi, 8
        mov     dword ptr [eax + 4], edi
        jmp     blue
green_full:
        mov     dword ptr [eax + 4], edi
blue:
        mov     edi, dword ptr [esp + 12]
        cmp     dword ptr [eax + 8], edx
        jg      blue_full
        fld     dword ptr [eax + 8]
        fmul    st, st(1)
        fistp   dword ptr [esp]
        imul    edi, dword ptr [esp]
        shr     edi, 8
        mov     dword ptr [eax + 8], edi
        jmp     skip
blue_full:
        mov     dword ptr [eax + 8], edi
skip:
        add     eax, 12
        inc     ebx
        dec     ecx
        jne     next
        fstp    g_fNotNeeded
        add     esp, 16
        pop     ebx
        pop     edi
        pop     esi
        ret
convertVertexColorsScaledRGB_x87 ENDP

; 0x10081e15, as s3dCulledDirectionalLightSourceEffect_C 0x1007ae30
; (direction, light, normal, color, count, used)
addDirectionalLight_3DNow PROC
        sub     esp, 24
        push    esi
        push    edi
        push    ebx
        mov     eax, dword ptr [esp + 40]       ; direction
        mov     ecx, dword ptr [esp + 44]       ; light
        femms
        movq    mm0, qword ptr [eax]
        movq    mm1, qword ptr [ecx]
        movq    qword ptr [esp + 24], mm0
        movq    qword ptr [esp + 12], mm1
        movd    mm0, dword ptr [eax + 8]
        movd    mm1, dword ptr [ecx + 8]
        movd    dword ptr [esp + 32], mm0
        movd    dword ptr [esp + 20], mm1
        mov     ecx, dword ptr [esp + 56]       ; count
        mov     ebx, dword ptr [esp + 60]       ; used
        mov     esi, dword ptr [esp + 48]       ; normal
        mov     edi, dword ptr [esp + 52]       ; color
        ALIGN   32
next:
        cmp     byte ptr [ebx], 0
        je      skip
        movq    mm0, qword ptr [esp + 24]
        movq    mm2, qword ptr [esi]
        pfmul   mm2, mm0
        movd    mm1, dword ptr [esp + 32]
        movd    mm3, dword ptr [esi + 8]
        pfmul   mm3, mm1
        pfacc   mm2, mm2
        movd    mm7, g_dwSignOfFloat
        pfadd   mm3, mm2
        movd    mm6, dword ptr g_fZero
        pxor    mm3, mm7
        pfmax   mm3, mm6                        ; not below 0
        punpckldq mm3, mm3
        movq    mm4, qword ptr [esp + 12]
        pfmul   mm4, mm3
        movq    mm5, qword ptr [edi]
        pfadd   mm5, mm4
        movq    qword ptr [edi], mm5
        movd    mm6, dword ptr [edi + 8]
        movd    mm7, dword ptr [esp + 20]
        pfmul   mm7, mm3
        pfadd   mm6, mm7
        movd    dword ptr [edi + 8], mm6
skip:
        add     edi, 12
        add     esi, 12
        inc     ebx
        dec     ecx
        jne     next
        femms
        pop     ebx
        pop     edi
        pop     esi
        add     esp, 24
        ret
addDirectionalLight_3DNow ENDP

; 0x10081ed9, as s3dCulledPointLightSourceEffect_C 0x1007afa0. The code starts on 32 bytes, at 0x10081ee0; whether the ALIGN stood before
; or after the PROC line can't be seen. The DLL's own mistake: z is point - position where x and y are position - point, unlike 0x10081781,
; so the light counts as if the lamp were on the other side in z
; (position, light, point, normal, color, count, used)
addPointLight_3DNow PROC
        ALIGN   32
        mov     eax, dword ptr [esp + 4]        ; position
        mov     ecx, dword ptr [eax + 8]
        push    ecx
        mov     edx, dword ptr [eax + 4]
        push    edx
        mov     ecx, dword ptr [eax]
        push    ecx
        mov     eax, dword ptr [esp + 20]       ; light
        mov     ecx, dword ptr [eax + 8]
        push    ecx
        mov     edx, dword ptr [eax + 4]
        push    edx
        mov     ecx, dword ptr [eax]
        push    ecx
        mov     ecx, dword ptr [esp + 48]       ; count
        mov     edx, dword ptr [esp + 52]       ; used
        push    esi
        push    edi
        push    ebx
        mov     esi, dword ptr [esp + 52]       ; normal
        mov     edi, dword ptr [esp + 48]       ; point
        mov     eax, dword ptr [esp + 56]       ; color
        femms
        ALIGN   32
next:                                           ; position: [esp + 24]; light: [esp + 12]
        cmp     byte ptr [edx], 0
        je      skip
        movq    mm0, qword ptr [esp + 24]
        movq    mm1, qword ptr [edi]
        pfsub   mm0, mm1
        movd    mm2, dword ptr [edi + 8]
        movd    mm3, dword ptr [esp + 32]
        pfsub   mm2, mm3
        movq    mm1, qword ptr [esi]
        movd    mm3, dword ptr [esi + 8]
        pfmul   mm1, mm0
        pfmul   mm3, mm2
        pfacc   mm1, mm1
        pfadd   mm1, mm3
        movd    ebx, mm1
        cmp     ebx, 0
        jle     skip
        movq    mm3, mm0
        pfmul   mm0, mm3
        pfacc   mm0, mm0
        movq    mm4, mm2
        pfmul   mm2, mm4
        pfadd   mm0, mm2
        pfrsqrt mm2, mm0                        ; 1 / distance
        movq    mm5, mm2
        movq    mm6, mm2
        pfmul   mm6, mm5
        pfmul   mm6, mm5
        pfmul   mm6, mm1
        punpckldq mm6, mm6
        movq    mm2, qword ptr [eax]
        movq    mm3, qword ptr [esp + 12]
        pfmul   mm3, mm6
        pfadd   mm2, mm3
        movd    mm5, dword ptr [eax + 8]
        movd    mm4, dword ptr [esp + 20]
        pfmul   mm4, mm6
        pfadd   mm5, mm4
        movq    qword ptr [eax], mm2
        movd    dword ptr [eax + 8], mm5
skip:
        inc     edx
        add     esi, 12
        add     edi, 12
        add     eax, 12
        dec     ecx
        jne     next
        femms
        pop     ebx
        pop     edi
        pop     esi
        add     esp, 24
        ret
addPointLight_3DNow ENDP

; 0x10081fd2, as s3dCulledScaledDirectionalLightSourceEffect_C 0x1007aee0. No femms at the start, unlike the other loops
; (direction, light, normal, scale, color, count, used)
addDirectionalLightScaled_3DNow PROC
        sub     esp, 24
        push    esi
        push    edi
        push    ebx
        push    ebp
        mov     eax, dword ptr [esp + 44]       ; direction
        mov     ecx, dword ptr [esp + 48]       ; light
        mov     edx, dword ptr [eax]
        mov     ebx, dword ptr [ecx]
        mov     dword ptr [esp + 28], edx
        mov     dword ptr [esp + 16], ebx
        mov     edx, dword ptr [eax + 4]
        mov     ebx, dword ptr [ecx + 4]
        mov     dword ptr [esp + 32], edx
        mov     dword ptr [esp + 20], ebx
        mov     edx, dword ptr [eax + 8]
        mov     ebx, dword ptr [ecx + 8]
        mov     dword ptr [esp + 36], edx
        mov     dword ptr [esp + 24], ebx
        mov     eax, dword ptr [esp + 52]       ; normal
        mov     ebp, dword ptr [esp + 68]       ; used
        mov     ecx, dword ptr [esp + 64]       ; count
        mov     edx, dword ptr [esp + 56]       ; scale
        lea     edi, [edx + 3]
        mov     esi, dword ptr [esp + 60]       ; color
        mov     edx, g_pColorToFloat
        ALIGN   32
next:                                           ; direction: [esp + 28]; light: [esp + 16]
        cmp     byte ptr [ebp], 0
        je      skip
        movq    mm0, qword ptr [esp + 28]
        movq    mm1, qword ptr [eax]
        movd    mm2, dword ptr [esp + 36]
        pfmul   mm0, mm1
        movd    mm3, dword ptr [eax + 8]
        pfacc   mm0, mm0
        pfmul   mm2, mm3
        pfadd   mm0, mm2
        movd    mm4, g_dwSignOfFloat
        movd    mm5, dword ptr g_fZero
        pxor    mm0, mm4
        pfmax   mm0, mm5
        mov     ebx, 0
        mov     bl, byte ptr [edi]
        movd    mm4, dword ptr [edx + ebx * 4]
        movq    mm5, qword ptr [esi]
        pfmul   mm0, mm4
        movd    mm3, dword ptr [esi + 8]
        punpckldq mm0, mm0
        movq    mm1, qword ptr [esp + 16]
        movd    mm6, dword ptr [esp + 24]
        pfmul   mm1, mm0
        pfadd   mm5, mm1
        pfmul   mm6, mm0
        movq    qword ptr [esi], mm5
        pfadd   mm6, mm3
        movd    dword ptr [esi + 8], mm6
skip:
        add     eax, 12
        add     esi, 12
        add     edi, 4
        inc     ebp
        dec     ecx
        jne     next
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        add     esp, 24
        femms
        ret
addDirectionalLightScaled_3DNow ENDP

; 0x100820d1, as 0x1008194b: screen vertices with texture and color, no fog. Gives the place after the last one
; (count, used, point, coord, color, view, to, places)
makeScreenVerticesNoFog_3DNow PROC
        push    esi
        push    edi
        push    ebx
        push    ebp
        mov     eax, dword ptr [esp + 28]       ; point
        mov     ebx, dword ptr [esp + 32]       ; coord
        mov     ecx, dword ptr [esp + 20]       ; count
        mov     edx, dword ptr [esp + 36]       ; color
        mov     esi, dword ptr [esp + 40]       ; view
        mov     edi, dword ptr [esp + 44]       ; to
        mov     ebp, dword ptr [esp + 24]       ; used
        femms
        ALIGN   32
next:
        cmp     byte ptr [ebp], 0
        je      skip
        movd    mm0, dword ptr [edx]
        movd    mm1, dword ptr [edx + 4]
        pslld   mm0, 16
        movd    mm2, dword ptr [edx + 8]
        pslld   mm1, 8
        movd    mm3, dword ptr [esi]
        por     mm0, mm1
        pslld   mm3, 24
        por     mm0, mm2
        pfrcp   mm1, qword ptr [eax + 8]        ; 1 / z
        por     mm0, mm3
        movd    dword ptr [edi + 12], mm1       ; rhw
        movd    dword ptr [edi + 16], mm0       ; color
        movd    mm3, dword ptr [esi + 4]
        movd    mm0, dword ptr [ebx]
        pfmul   mm3, mm1
        movd    mm2, dword ptr [esi + 12]
        movd    mm4, dword ptr [esi + 8]
        movd    mm5, dword ptr [ebx + 4]
        pfmul   mm4, mm1
        pfadd   mm0, mm2
        movd    mm6, dword ptr [esi + 16]
        pfmul   mm3, mm0
        pfadd   mm5, mm6
        movd    dword ptr [edi + 24], mm3       ; tu
        pfmul   mm4, mm5
        movd    dword ptr [edi + 28], mm4       ; tv
        movd    mm0, dword ptr [eax]
        movd    mm2, dword ptr [esi + 20]
        pfmul   mm0, mm1
        movd    mm3, dword ptr [esi + 28]
        pfmul   mm0, mm2
        movd    mm4, dword ptr [eax + 4]
        pfadd   mm0, mm3
        movd    mm5, dword ptr [esi + 24]
        movd    dword ptr [edi], mm0            ; x
        pfmul   mm4, mm1
        movd    mm6, dword ptr [esi + 32]
        pfmul   mm4, mm5
        movd    mm7, dword ptr [esi + 36]
        pfsub   mm6, mm4
        movd    mm7, dword ptr [esi + 36]
        movd    dword ptr [edi + 4], mm6        ; y
        movd    mm0, dword ptr [esi + 40]
        push    eax
        pfmul   mm0, mm1
        mov     eax, dword ptr [esp + 52]       ; places
        pfmul   mm0, mm7
        mov     dword ptr [eax], edi
        pfsub   mm7, mm0
        add     eax, 4
        movd    dword ptr [edi + 8], mm7        ; z
        mov     dword ptr [esp + 52], eax
        add     ebx, 8
        pop     eax
        add     edi, 32
        add     eax, 12
        add     edx, 12
        inc     ebp
        dec     ecx
        jne     next
        mov     eax, edi
        femms
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        ret
skip:
        push    eax
        mov     eax, dword ptr [esp + 52]
        add     ebx, 8
        add     eax, 4
        inc     ebp
        mov     dword ptr [esp + 52], eax
        pop     eax
        add     eax, 12
        add     edx, 12
        dec     ecx
        jne     next
        mov     eax, edi
        femms
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        ret
makeScreenVerticesNoFog_3DNow ENDP

; 0x10082216, as s3dTransformDMSpriteToD3DScreenSpaceText1_C 0x1007a950 and 0x10081a1a: screen vertices with texture, color and fog. Gives
; the place after the last one. The DLL's own mistake: a vertex anywhere in the fog gets all of it (see fog below)
; (count, index, used, point, coord, color, view, to, indexes)
makeScreenVerticesWithFog_3DNow PROC
        push    esi
        push    edi
        push    ebx
        push    ebp
        sub     esp, 4                          ; [esp]: count, while ecx is view
        mov     eax, dword ptr [esp + 36]       ; point
        mov     ebx, dword ptr [esp + 40]       ; coord
        mov     ecx, dword ptr [esp + 24]       ; count
        mov     edx, dword ptr [esp + 44]       ; color
        mov     esi, dword ptr [esp + 28]       ; index
        mov     edi, dword ptr [esp + 52]       ; to
        mov     ebp, dword ptr [esp + 32]       ; used
        femms
        ALIGN   32
next:
        cmp     byte ptr [ebp], 0
        je      skip
        mov     dword ptr [esp], ecx
        movd    mm0, dword ptr [edx]
        mov     ecx, dword ptr [esp + 48]       ; view
        movd    mm1, dword ptr [edx + 4]
        pslld   mm0, 16
        movd    mm2, dword ptr [edx + 8]
        pslld   mm1, 8
        movd    mm3, dword ptr [ecx]
        por     mm0, mm1
        pslld   mm3, 24
        por     mm0, mm2
        pfrcp   mm1, qword ptr [eax + 8]        ; 1 / z
        por     mm0, mm3
        movd    dword ptr [edi + 12], mm1       ; rhw
        movd    dword ptr [edi + 16], mm0       ; color
        movd    mm7, dword ptr [eax + 8]
        movd    mm6, dword ptr [ecx + 8]
        movd    mm5, dword ptr [ecx + 4]
        pfsub   mm7, mm6
        pfmul   mm5, mm7
        push    eax
        pf2id   mm6, mm5
        movd    eax, mm6
        cmp     eax, 0
        jge     not_below
        mov     dword ptr [edi + 20], 0ff000000h        ; specular: no fog
        jmp     fog_done
not_below:
        cmp     eax, 255
        jle     fog
        mov     dword ptr [edi + 20], 0
        jmp     fog_done
fog:                                            ; 255.0 as a float, less a whole number: its lowest byte is 0, so this is full fog
        movd    mm5, dword ptr g_f255
        pfsub   mm5, mm6
        pslld   mm5, 24
        movd    dword ptr [edi + 20], mm5
fog_done:
        pop     eax
        movq    mm3, qword ptr [ebx]
        movq    mm4, qword ptr [ecx + 12]
        movd    mm0, dword ptr [eax]
        pfadd   mm4, mm3
        movd    mm2, dword ptr [ecx + 20]
        movq    qword ptr [edi + 24], mm4       ; tu, tv
        pfmul   mm0, mm1
        movd    mm3, dword ptr [ecx + 28]
        pfmul   mm0, mm2
        movd    mm4, dword ptr [eax + 4]
        pfadd   mm0, mm3
        movd    mm5, dword ptr [ecx + 24]
        movd    dword ptr [edi], mm0            ; x
        pfmul   mm4, mm1
        movd    mm6, dword ptr [ecx + 32]
        pfmul   mm4, mm5
        movd    mm7, dword ptr [ecx + 36]
        pfsub   mm6, mm4
        movd    mm0, dword ptr [ecx + 40]
        movd    dword ptr [edi + 4], mm6        ; y
        pfmul   mm0, mm1
        mov     ecx, dword ptr [esp + 56]       ; indexes
        pfmul   mm0, mm7
        mov     dword ptr [ecx], esi
        pfsub   mm7, mm0
        add     ecx, 4
        movd    dword ptr [edi + 8], mm7        ; z
        add     eax, 12
        add     edi, 32
        add     ebx, 8
        mov     dword ptr [esp + 56], ecx
        add     edx, 12
        mov     ecx, dword ptr [esp]
        inc     esi
        inc     ebp
        dec     ecx
        jne     next
        mov     eax, edi
        femms
        add     esp, 4
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        ret
skip:
        push    eax
        mov     eax, dword ptr [esp + 60]
        add     ebx, 8
        add     eax, 4
        add     edx, 12
        mov     dword ptr [esp + 60], eax
        pop     eax
        inc     ebp
        add     eax, 12
        dec     ecx
        jne     next
        mov     eax, edi
        femms
        add     esp, 4
        pop     ebp
        pop     ebx
        pop     edi
        pop     esi
        ret
makeScreenVerticesWithFog_3DNow ENDP

; 0x10082387, as t3dFloatInvSqrt_C 0x1007c2a0: 1 / square root of x
; (x)
t3dFloatInvSqrt_3DNow PROC
        femms
        pfrsqrt mm0, qword ptr [esp + 4]
        movd    dword ptr [esp + 4], mm0
        femms
        fld     dword ptr [esp + 4]
        ret
t3dFloatInvSqrt_3DNow ENDP

; 0x1008239b, as convertFloatToInt 0x1007be00: *to = x as a whole number; the fraction is cut off
; (x, to)
convertFloatToInt_3DNow PROC
        mov     eax, dword ptr [esp + 8]        ; to
        pf2id   mm0, qword ptr [esp + 4]
        movd    dword ptr [eax], mm0
        femms
        ret
convertFloatToInt_3DNow ENDP

_TEXT   ENDS

        END
