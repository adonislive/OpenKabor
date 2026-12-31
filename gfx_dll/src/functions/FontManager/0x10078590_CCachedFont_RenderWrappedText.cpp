/* 0x10078590 CCachedFont::RenderWrappedText: draws what the last text put into the buffers, one call for each texture. Gives 0, also
   without a device, or -1 when Direct3D refuses. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

int CCachedFont::RenderWrappedText() const
{
    int result = -1;
    IDirect3DDevice8* device = fontManager->d3dDevice;

    if (device != NULL) {
        if (FAILED(device->SetStreamSource(0, fontManager->GetVertexBuffer(), sizeof(FONT_D3DTLVERTEX))))
            goto end;
        if (FAILED(device->SetIndices(fontManager->GetIndexBuffer(), 0)))
            goto end;
        if (FAILED(device->SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1)))
            goto end;
        for (int i = 0; i < textures.GetCount(); i++) {
            CD3DTexture8PointerNode* node = textures[i];

            if (node != NULL) {
                STextureVertexBuffer* buffer;

                if (FAILED(device->SetTexture(0, node->GetTexture())))
                    goto end;
                buffer = &textureBuffers[i];
                if (buffer->indexCount > 0) {
                    int triangles = buffer->indexCount / 3;
                    int start = buffer->firstIndex - indicesWritten + fontManager->nextIndex;

                    if (FAILED(device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, start * 2 / 3, triangles * 2, start, triangles)))
                        goto end;
                }
            }
        }
    }
    result = 0;
end:
    return result;
}
