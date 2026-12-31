/* 0x100584b0 CParticleSystem::Render: draws the particles of each emitter definition that has some, with its texture (loaded from
   SpellEffects\ the first time, and kept in the list at textures), without fog. A definition whose texture can't be loaded is not drawn any
   more and makes no new emitters, until t3dParticleSystemReleaseTexture 0x1005a2a0 is called for it, which eqgame never does. Gives 0, -1
   when the device fails; its settings then stay as they were made for the particles. */
// COMPILE_FLAGS: /O2
#include <stdlib.h>
#include <string.h>
#include "ParticleSystem.h"
#include "T3ddev.h"
#include "d3dx8tex.h"

int CParticleSystem::Render()
{
    int result = -1;
    DWORD fog;
    int i;
    CEmitterDef* def;
    ParticleTexture* texture;
    ParticleTexture* next;
    D3DFORMAT format;
    char path[45];
    WCHAR wpath[45];

    device->GetRenderState(D3DRS_FOGENABLE, &fog);
    device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    device->SetRenderState(D3DRS_ALPHAREF, 8);
    device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    device->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_POINT);
    if (device->SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1) < 0) {
        stfdebug("IDirect3DDevice8::SetVertexShader() failed to set particle system vertex shader.\n");
        goto done;
    }
    if (device->SetStreamSource(0, vertexBuffer, 0x20) < 0) {
        stfdebug("IDirect3DDevice8::SetStreamSource() failed to set particle system stream source.\n");
        goto done;
    }
    for (i = 0; i < emitterDefCount; i++) {
        def = emitterDefs[i];
        if (!def->usable || def->triangleCount <= 0)
            continue;
        if (def->texture == NULL) {
            texture = textures;
            while (texture != NULL) {
                next = texture->next;
                if (_strcmpi(def->data->textureFile, texture->fileName) == 0) {
                    def->texture = texture->texture;
                    break;
                }
                texture = next;
            }
            if (def->texture == NULL) {
                if (_strnicmp(def->data->textureFile + strlen(def->data->textureFile) - 4, ".dds", 4) == 0)
                    format = D3DFMT_UNKNOWN;
                else
                    format = _t3dgGlobals.device.depth == 32 ? D3DFMT_A8R8G8B8 : D3DFMT_A4R4G4B4;
                strcpy(path, "SpellEffects\\");
                strcat(path, def->data->textureFile);
                mbstowcs(wpath, path, 45);
                if (D3DXCreateTextureFromFileExW(device, wpath, D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT, 0, format, D3DPOOL_MANAGED,
                                                 D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &def->texture) < 0) {
                    stfdebug("D3DXCreateTextureFromFileEx() failed to create texture %s for particle system.\n", def->data->textureFile);
                    def->usable = false;
                    continue;
                }
                texture = (ParticleTexture*)malloc(sizeof(ParticleTexture));
                strcpy(texture->fileName, def->data->textureFile);
                texture->texture = def->texture;
                texture->next = textures;
                textures = texture;
            }
        }
        if (device->SetTexture(0, def->texture) < 0) {
            stfdebug("IDirect3DDevice8::SetTexture() failed to set texture for particle system.\n");
            result = -1;
            goto done;
        }
        if (def->data->noDepthWrite == 1)
            device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        if (def->data->additive == 1)
            device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
        if (device->DrawPrimitive(D3DPT_TRIANGLELIST, def->firstVertex, def->triangleCount) < 0) {
            stfdebug("IDirect3DDevice8::DrawIndexedPrimitive() failed to render vertex buffer for particle system.\n");
            result = -1;
            goto done;
        }
        g_nParticlesRendered += def->triangleCount / 2;
        if (def->data->additive == 1)
            device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        if (def->data->noDepthWrite == 1)
            device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
    device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    device->SetRenderState(D3DRS_FOGENABLE, fog);
    device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    device->SetTextureStageState(0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
    result = 0;
done:
    return result;
}
