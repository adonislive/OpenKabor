/* 0x10040ef0 _t3dRenderDeferred2DPrim: draws one line, outline of a rectangle or filled shape with four corners that waited. */
// COMPILE_FLAGS: /O2
#include "2dpoly.h"

extern "C" void _t3dRenderDeferred2DPrim(int index)
{
    if (!s_pLast2DPrimTex || s_aDeferred2DItem[index].texture != s_pLast2DPrimTex) {
        _t3dgGlobals.device.pD3DDevice8->SetTexture(0, s_aDeferred2DItem[index].texture);
        s_pLast2DPrimTex = s_aDeferred2DItem[index].texture;
    }
    if (s_iLast2DPrimVS == -1 || s_iLast2DPrimVS != D3DFVF_T3D) {
        _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
        s_iLast2DPrimVS = D3DFVF_T3D;
    }
    switch (s_aDeferred2DItem[index].type) {
    case 3:
        _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, &s_aD3DVert[s_aDeferred2DItem[index].firstVertex],
            sizeof(D3DTLVERTEX2));
        break;
    case 2:
        _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_LINESTRIP, 4, &s_aD3DVert[s_aDeferred2DItem[index].firstVertex],
            sizeof(D3DTLVERTEX2));
        break;
    case 1:
        _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_LINELIST, 1, &s_aD3DVert[s_aDeferred2DItem[index].firstVertex],
            sizeof(D3DTLVERTEX2));
        break;
    }
}
