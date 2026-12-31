// 0x10080370 _RenderD3DXMeshes: draws the face groups of the regions' meshes that wait in one of the three lists, and empties the list.
// kind: 0 the solid ones, 1 those with holes, 2 the see-through ones. Nothing is ever in the lists, because no mesh
// is made (t3dDPVSAddRegion 0x1007edf0). The name is as in the Mac symbols.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" void _RenderD3DXMeshes(int kind)
{
    MeshSubset* subset;
    MeshSubset* next;
    void* bitmap;
    int faces, vertices;

    subset = NULL;
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    switch (kind) {
    case 0:
        subset = s_pOpaqueMeshSubsetList.next;
        break;
    case 1:
        subset = s_pChromaMeshSubsetList.next;
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAREF, g_iRTDTLAlphaRef);
        break;
    case 2:
        subset = s_pAlphaMeshSubsetList.next;
        if (_t3dgGlobals.device.bDisableAlphaFog)
            t3dD3DEnableFog(FALSE);
        else
            t3dD3DEnableFog(TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        break;
    }
    faces = 0;
    vertices = 0;
    bitmap = NULL;
    for (; subset; subset = subset->next) {
        if (bitmap != subset->bitmap) {
            t3dSelectTexture((T3D_tagBMINFO*)subset->bitmap);
            bitmap = subset->bitmap;
        }
        subset->mesh->DrawSubset(subset->number);
        faces += subset->mesh->GetNumFaces();
        vertices += subset->mesh->GetNumVertices();
    }
    switch (kind) {
    case 1:
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        break;
    case 2:
        _t3dgGlobals.device.pD3DDevice8->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        break;
    }
    _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
    subset = NULL;
    switch (kind) {
    case 0:
        subset = s_pOpaqueMeshSubsetList.next;
        break;
    case 1:
        subset = s_pChromaMeshSubsetList.next;
        break;
    case 2:
        subset = s_pAlphaMeshSubsetList.next;
        break;
    }
    while (subset) {
        next = subset->next;
        delete subset;
        subset = next;
    }
    switch (kind) {
    case 0:
        s_pOpaqueMeshSubsetList.next = NULL;
        break;
    case 1:
        s_pChromaMeshSubsetList.next = NULL;
        break;
    case 2:
        s_pAlphaMeshSubsetList.next = NULL;
        break;
    }
}
