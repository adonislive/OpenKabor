/* 0x1006d820 _t3dRenderBuffer: draws the triangles that the card turns itself, texture by texture: the solid ones, from 1 on also those with
   holes, with 2 also the see-through ones: first the second and finer textures, then the plants, then the rest. None of those waits
   afterwards.
   The DLL's own mistake: iLastRef is the limit this function set last, but t3dRenderTransDeferredPolygons 0x10065180 sets it too. If the last
   texture of one call had flag 0x80 and the first of the next has it as well, that one can be drawn with the others' limit, 0xC0. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void _t3dRenderBuffer(int kinds)
{
    T3D_tagBMINFO* texture;

    _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D_TNL);
    _t3dgGlobals.device.pD3DDevice8->SetIndices(g_pIndexBuffer, 0);
    if (kinds >= 0) {
        enable_fog(1);
        if (g_bOpaqueVertexBufferLocked) {
            g_pOpaqueVertexBuffer->Unlock();
            g_bOpaqueVertexBufferLocked = false;
        }
        _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pOpaqueVertexBuffer, sizeof(T3DTnLVertex));
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->opaquePolys) {
                t3dSelectTexture(texture);
                _t3dRenderDeferredTnLPolys(texture->opaquePolys, 0);
                texture->opaquePolys = NULL;
                g_iNumTnLtrianglesOpaque += g_iNumTnLtriangles;
                g_iNumTnLtriangles = 0;
            }
        }
        g_iNumOpaqueVertices = 0;
        g_iNumDeferredOpaquePolys = 0;
    }
    if (kinds >= 1) {
        enable_fog(1);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAREF, g_iRTDTLAlphaRef);
        if (g_bChromaVertexBufferLocked) {
            g_pChromaVertexBuffer->Unlock();
            g_bChromaVertexBufferLocked = false;
        }
        _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pChromaVertexBuffer, sizeof(T3DTnLVertex));
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->chromaPolys) {
                t3dSelectTexture(texture);
                g_iRTDTLAlphaRef = (texture->flags & 0x80) ? 0x10 : 0xC0;
                if (g_iRTDTLAlphaRef != iLastRef) {
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAREF, g_iRTDTLAlphaRef);
                    iLastRef = g_iRTDTLAlphaRef;
                }
                _t3dRenderDeferredTnLPolys(texture->chromaPolys, 1);
                texture->chromaPolys = NULL;
                g_iNumTnLtrianglesChroma += g_iNumTnLtriangles;
                g_iNumTnLtriangles = 0;
            }
        }
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        g_iNumChromaVertices = 0;
        g_iNumDeferredChromaPolys = 0;
    }
    if (kinds >= 2) {
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        if (_t3dgGlobals.device.bDisableAlphaFog)
            enable_fog(0);
        else
            enable_fog(1);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        if (g_bWorldAlphaVertexBufferLocked) {
            g_pWorldAlphaVertexBuffer->Unlock();
            g_bWorldAlphaVertexBufferLocked = false;
        }
        _t3dgGlobals.device.pD3DDevice8->SetStreamSource(0, g_pWorldAlphaVertexBuffer, sizeof(T3DTnLVertex));
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->alphaPolys && texture->alphaPolys->kind == -1) {
                t3dSelectTexture(texture);
                _t3dRenderDeferredTnLPolys(texture->alphaPolys, 2);
                texture->alphaPolys = NULL;
                g_iNumTnLtrianglesAlpha += g_iNumTnLtriangles;
                g_iNumTnLtriangles = 0;
            }
        }
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ADDRESSV, D3DTADDRESS_CLAMP);
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->alphaPolys && texture->alphaPolys->kind == -2) {
                t3dSelectTexture(texture);
                _t3dRenderDeferredTnLPolys(texture->alphaPolys, 2);
                texture->alphaPolys = NULL;
                g_iNumTnLtrianglesFlora += g_iNumTnLtriangles;
                g_iNumTnLtriangles = 0;
            }
        }
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->alphaPolys) {
                t3dSelectTexture(texture);
                if (texture->alphaPolys->kind > 0) {
                    enable_fog(0);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
                    _t3dRenderDeferredTnLPolys(texture->alphaPolys, 2);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
                    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
                    enable_fog(1);
                } else {
                    _t3dRenderDeferredTnLPolys(texture->alphaPolys, 2);
                }
                texture->alphaPolys = NULL;
                g_iNumTnLtrianglesAlpha += g_iNumTnLtriangles;
                g_iNumTnLtriangles = 0;
            }
        }
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        g_iNumWorldAlphaVertices = 0;
        g_iNumDeferredWorldAlphaPolys = 0;
    }
}
