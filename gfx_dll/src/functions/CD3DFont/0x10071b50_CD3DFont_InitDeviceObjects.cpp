/* 0x10071b50 CD3DFont::InitDeviceObjects: draws the characters 32 to 127 in Arial, white on black, into a bitmap and copies that into a texture
   of 256 x 256 points with the brightness as alpha; notes down where in it each character is. Gives S_OK, or the error of Direct3D or
   E_FAIL without the font.
   With a large font, the last characters do not fit into it any more; the places noted down for them lie below its lower edge.
   The DLL's own mistakes: after a failure the drawing context and what else was made by then stays in memory; and the rows are written into the
   texture one right behind the other, whatever its pitch is. */
// COMPILE_FLAGS: /O2
#include "d3dfont.h"

HRESULT CD3DFont::InitDeviceObjects(LPDIRECT3DDEVICE8 pd3dDevice)
{
    HRESULT hr;

    m_pd3dDevice = pd3dDevice;
    m_fTextScale = 1.0f;
    m_dwTexWidth = m_dwTexHeight = 256;

    D3DCAPS8 d3dCaps;
    m_pd3dDevice->GetDeviceCaps(&d3dCaps);

    HDC hDC = CreateCompatibleDC(NULL);
    INT nHeight = m_dwFontHeight;
    DWORD dwBold = (m_dwFontFlags & D3DFONT_BOLD) ? FW_BOLD : FW_NORMAL;
    DWORD dwItalic = (m_dwFontFlags & D3DFONT_ITALIC) ? TRUE : FALSE;
    HFONT hFont = CreateFont(nHeight, 0, 0, 0, dwBold, dwItalic, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, VARIABLE_PITCH, "Arial");
    if (NULL == hFont)
        return E_FAIL;

    DWORD* pBitmapBits;
    BITMAPINFO bmi;
    ZeroMemory(&bmi.bmiHeader, sizeof(BITMAPINFOHEADER));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = (int)m_dwTexWidth;
    bmi.bmiHeader.biHeight = -(int)m_dwTexHeight;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biCompression = BI_RGB;
    bmi.bmiHeader.biBitCount = 32;

    HBITMAP hbmBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, (VOID**)&pBitmapBits, NULL, 0);
    SetMapMode(hDC, MM_TEXT);

    SelectObject(hDC, hbmBitmap);
    SelectObject(hDC, hFont);

    SetTextColor(hDC, RGB(255, 255, 255));
    SetBkColor(hDC, 0x00000000);
    SetTextAlign(hDC, TA_TOP);

    hr = m_pd3dDevice->CreateTexture(m_dwTexWidth, m_dwTexHeight, 1, 0, D3DFMT_A4R4G4B4, D3DPOOL_MANAGED, &m_pTexture);
    if (FAILED(hr))
        return hr;

    /* write every character into the bitmap, and note down where it is */
    int first = 32;
    int last = 128;
    DWORD x = 0;
    DWORD y = 0;
    WCHAR str[2] = L"x";
    SIZE size;

    for (WCHAR c = first; c < last; c++) {
        str[0] = c;
        GetTextExtentPoint32W(hDC, str, 1, &size);

        if ((DWORD)(x + size.cx + 1) > m_dwTexWidth) {
            x = 0;
            y += size.cy + 1;
        }

        ExtTextOutW(hDC, x + 0, y + 0, ETO_OPAQUE, NULL, str, 1, NULL);

        m_fTexCoords[c - first][0] = ((FLOAT)(x + 0)) / m_dwTexWidth;
        m_fTexCoords[c - first][1] = ((FLOAT)(y + 0)) / m_dwTexHeight;
        m_fTexCoords[c - first][2] = ((FLOAT)(x + 0 + size.cx)) / m_dwTexWidth;
        m_fTexCoords[c - first][3] = ((FLOAT)(y + 0 + size.cy)) / m_dwTexHeight;

        x += size.cx + 1;
    }

    /* copy the bitmap into the texture, its brightness as the alpha value */
    D3DLOCKED_RECT d3dlr;
    m_pTexture->LockRect(0, &d3dlr, 0, 0);
    WORD* pDst16 = (WORD*)d3dlr.pBits;
    BYTE bAlpha;

    for (y = 0; y < m_dwTexHeight; y++) {
        for (x = 0; x < m_dwTexWidth; x++) {
            bAlpha = (BYTE)((pBitmapBits[m_dwTexWidth * y + x] & 0xff) >> 4);
            if (bAlpha > 0)
                *pDst16++ = 0x0fff | (bAlpha << 12);
            else
                *pDst16++ = 0x0000;
            pBitmapBits[m_dwTexWidth * y + x] = 0;
        }
    }

    m_pTexture->UnlockRect(0);
    DeleteObject(hbmBitmap);
    DeleteDC(hDC);
    DeleteObject(hFont);
    return S_OK;
}
