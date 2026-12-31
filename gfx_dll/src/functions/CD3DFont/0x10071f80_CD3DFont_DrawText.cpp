/* 0x10071f80 CD3DFont::DrawText: draws a text on the screen, two triangles for each character. sx, sy: its upper left corner in pixels; dwColor:
   0xAARRGGBB; a line break starts the next line below sx. Without D3DFONT_FILTERED in dwFlags the characters are drawn point by point, and
   the device's filters stand on linear afterwards. Gives S_OK, or E_FAIL before InitDeviceObjects 0x10071b50.
   The DLL's own mistake: it does not check for characters above 127. Nothing was noted down for them, so they come out as anything; from 4032 on it
   reads behind the table m_fTexCoords and can crash. */
// COMPILE_FLAGS: /O2
#include "d3dfont.h"

#define MAX_NUM_VERTICES (50 * 6)
#define D3DFVF_FONT2DVERTEX (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)

struct VECTOR4 {                        /* D3DXVECTOR4 in the sample */
    FLOAT x, y, z, w;

    VECTOR4() {}
    VECTOR4(FLOAT x, FLOAT y, FLOAT z, FLOAT w)
    {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
    }
};

struct FONT2DVERTEX {
    VECTOR4 p;
    DWORD color;
    FLOAT tu, tv;
};

inline FONT2DVERTEX InitFont2DVertex(const VECTOR4& p, D3DCOLOR color, FLOAT tu, FLOAT tv)
{
    FONT2DVERTEX v;

    v.p = p;
    v.color = color;
    v.tu = tu;
    v.tv = tv;
    return v;
}

HRESULT CD3DFont::DrawText(FLOAT sx, FLOAT sy, DWORD dwColor, WCHAR* strText, DWORD dwFlags)
{
    if (m_pd3dDevice == NULL)
        return E_FAIL;

    m_pd3dDevice->SetTexture(0, m_pTexture);
    m_pd3dDevice->SetVertexShader(D3DFVF_FONT2DVERTEX);
    m_pd3dDevice->SetStreamSource(0, m_pVB, sizeof(FONT2DVERTEX));
    if (!(dwFlags & D3DFONT_FILTERED)) {
        m_pd3dDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_POINT);
        m_pd3dDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_POINT);
    }

    FLOAT fStartX = sx;
    FONT2DVERTEX* pVertices = NULL;
    DWORD dwNumTriangles = 0L;
    m_pVB->Lock(0, 0, (BYTE**)&pVertices, D3DLOCK_DISCARD);

    while (*strText) {
        WCHAR c = *strText++;

        if (c == L'\n') {
            sx = fStartX;
            sy += (m_fTexCoords[0][3] - m_fTexCoords[0][1]) * m_dwTexHeight;
        }
        if (c < L' ')
            continue;

        FLOAT tx1 = m_fTexCoords[c - 32][0];
        FLOAT ty1 = m_fTexCoords[c - 32][1];
        FLOAT tx2 = m_fTexCoords[c - 32][2];
        FLOAT ty2 = m_fTexCoords[c - 32][3];

        FLOAT w = (tx2 - tx1) * m_dwTexWidth / m_fTextScale;
        FLOAT h = (ty2 - ty1) * m_dwTexHeight / m_fTextScale;

        if (c != L' ') {
            *pVertices++ = InitFont2DVertex(VECTOR4(sx + 0 - 0.5f, sy + h - 0.5f, 0.9f, 1.0f), dwColor, tx1, ty2);
            *pVertices++ = InitFont2DVertex(VECTOR4(sx + 0 - 0.5f, sy + 0 - 0.5f, 0.9f, 1.0f), dwColor, tx1, ty1);
            *pVertices++ = InitFont2DVertex(VECTOR4(sx + w - 0.5f, sy + h - 0.5f, 0.9f, 1.0f), dwColor, tx2, ty2);
            *pVertices++ = InitFont2DVertex(VECTOR4(sx + w - 0.5f, sy + 0 - 0.5f, 0.9f, 1.0f), dwColor, tx2, ty1);
            *pVertices++ = InitFont2DVertex(VECTOR4(sx + w - 0.5f, sy + h - 0.5f, 0.9f, 1.0f), dwColor, tx2, ty2);
            *pVertices++ = InitFont2DVertex(VECTOR4(sx + 0 - 0.5f, sy + 0 - 0.5f, 0.9f, 1.0f), dwColor, tx1, ty1);
            dwNumTriangles += 2;

            if (dwNumTriangles * 3 > (MAX_NUM_VERTICES - 6)) {
                m_pVB->Unlock();
                m_pd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, dwNumTriangles);
                pVertices = NULL;
                m_pVB->Lock(0, 0, (BYTE**)&pVertices, D3DLOCK_DISCARD);
                dwNumTriangles = 0L;
            }
        }
        sx += w;
    }

    m_pVB->Unlock();
    if (dwNumTriangles > 0)
        m_pd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, dwNumTriangles);

    if (!(dwFlags & D3DFONT_FILTERED)) {
        m_pd3dDevice->SetTextureStageState(0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
        m_pd3dDevice->SetTextureStageState(0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    }
    return S_OK;
}
