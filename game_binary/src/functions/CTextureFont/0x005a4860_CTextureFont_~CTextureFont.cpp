#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005a4860 CTextureFont::~CTextureFont (Mac, MMOBUGS; CTextureFont.h has the evidence: was
// stub_0x005a4860::g_0x005a4860 with the hand store of g_0x005e4c40). Its scalar deleting dtor 0x0041953a is the /O1 form;
// this file's, under "t", is not, so compiler_generated.txt takes it from CDisplay::InitNewUI 0x004a5866, an /O1 file that
// constructs CTextureFont.
#include "CTextureFont.h"
// 0x005a4860
CTextureFont::~CTextureFont()
{
}
