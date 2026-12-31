/* 0x1006f010 t3dD3DSetDefaultRenderState: sets the card to the state the drawing functions start from: the depth buffer is tested and
   written, no pixel is left out for its alpha value, Direct3D's own lights are off, the texture is multiplied by the vertex color, only
   the first texture stage is on, and textures are smoothed and one step sharper than usual with distance. Then gamma, color key, fog and
   mip maps as they stand in _t3dgGlobals.device. Gives 0. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" {
void t3dResetD3DModes(void);                            /* 0x1006c190 */
int t3dSetGammaLevel(float gamma);                      /* 0x1006c090 */
void t3dSetColorKey(COLORREF color);                    /* 0x1006bd20 */
int t3dSetFog(int bEnable, float start, float end, unsigned char r, unsigned char g, unsigned char b);          /* 0x1006bed0 */
void t3dEnableAutoMipMapping(int bEnable, int unused);  /* 0x1006c6d0 */
}

extern "C" int t3dD3DSetDefaultRenderState(void)
{
    float bias;

    t3dResetD3DModes();
    _t3dgGlobals.device.pD3DDevice8->SetTexture(0, NULL);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAREF, 0xC0);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DITHERENABLE, TRUE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_RANGEFOGENABLE, 0);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_STENCILENABLE, FALSE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_CLIPPING, TRUE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_LIGHTING, FALSE);
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_TEXTUREFACTOR, 0x80808080);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 0);

    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_COLORARG2, D3DTA_CURRENT);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_TEXCOORDINDEX, 0);

    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(3, D3DTSS_COLOROP, D3DTOP_DISABLE);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(3, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

    bias = -1.0f;
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_MIPMAPLODBIAS, *(DWORD*)&bias);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(1, D3DTSS_MIPMAPLODBIAS, *(DWORD*)&bias);
    _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(2, D3DTSS_MIPMAPLODBIAS, *(DWORD*)&bias);

    t3dSetGammaLevel(_t3dgGlobals.device.gamma);
    t3dSetColorKey(_t3dgGlobals.device.colorKey);
    t3dSetFog(_t3dgGlobals.device.bFogEnabled, _t3dgGlobals.device.fogStartDistance, _t3dgGlobals.device.fogEndDistance,
              (unsigned char)(_t3dgGlobals.device.fogColor >> 16), (unsigned char)(_t3dgGlobals.device.fogColor >> 8),
              (unsigned char)_t3dgGlobals.device.fogColor);
    t3dEnableAutoMipMapping(_t3dgGlobals.device.bAutoMipMap, _t3dgGlobals.device.bAutoMipMap);
    return 0;
}
