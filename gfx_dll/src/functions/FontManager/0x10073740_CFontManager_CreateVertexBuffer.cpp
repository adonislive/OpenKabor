/* 0x10073740 CFontManager::CreateVertexBuffer: makes the two buffers the characters are drawn from, with room for 1024 characters: 4096
   corners, and 6144 numbers of corners (two triangles for each character). Gives 0, also without a device, or Direct3D's error. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

#define SAFE_RELEASE(p) { if (p) { (p)->Release(); (p) = NULL; } }

/* the body of ReleaseVertexBuffer 0x100737f0, which the DLL has inline here too */
inline int CFontManager::ReleaseVertexBuffer()
{
    SAFE_RELEASE(indexBuffer);
    SAFE_RELEASE(vertexBuffer);
    return 0;
}

int CFontManager::CreateVertexBuffer()
{
    IDirect3DDevice8* device = d3dDevice;

    if (device != NULL) {
        HRESULT hr = device->CreateVertexBuffer(0x20000, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
            D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, D3DPOOL_DEFAULT, &vertexBuffer);

        if (FAILED(hr)) {
            ReleaseVertexBuffer();
            return hr;
        }
        hr = device->CreateIndexBuffer(0x3000, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &indexBuffer);
        if (FAILED(hr)) {
            ReleaseVertexBuffer();
            return hr;
        }
    }
    return 0;
}
