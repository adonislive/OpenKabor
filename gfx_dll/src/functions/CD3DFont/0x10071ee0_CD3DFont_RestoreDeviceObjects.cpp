/* 0x10071ee0 CD3DFont::RestoreDeviceObjects: makes the vertex buffer the text is drawn from, for 50 characters of 6 corners; also after the
   device was reset. Gives S_OK or Direct3D's error. */
// COMPILE_FLAGS: /O2
#include "d3dfont.h"

#define MAX_NUM_VERTICES (50 * 6)

HRESULT CD3DFont::RestoreDeviceObjects()
{
    HRESULT hr;

    /* 28: the size of a FONT2DVERTEX, see DrawText 0x10071f80 */
    hr = m_pd3dDevice->CreateVertexBuffer(MAX_NUM_VERTICES * 28, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 0, D3DPOOL_DEFAULT, &m_pVB);
    return FAILED(hr) ? hr : S_OK;
}
