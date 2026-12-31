#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005967a0 CXRect::operator=(const CXRect&) (MMOBUGS EQClasses.h:5046), out of line: copies the four sides, returns this; on
// the stand-in TexProps (the measured note below)

// Left on purpose (measured; replaces a note): TexProps is CXRect (left, top, right, bottom) and this
// function is its assignment, called by ArrayClass<STextureAnimationFrame>::Assure 0x005965d0 for each frame's Piece.Rect under this link name
// (name_va.txt). Defined as CXRect::operator= it has to be declared in CXRect.h, and declared there out of line the files that
// assign a CXRect inline as eqgame does call it instead: CXWnd::GetClientClipRect 0x00574c10, for one, then compiles to 0x110
// bytes, not 0x120. So it keeps the stand-in.
struct TexProps {
    int left, top, right, bottom;
    TexProps* copyTextureProperties(TexProps* src);   // 0x005967a0
};

TexProps* TexProps::copyTextureProperties(TexProps* src)   // 0x005967a0
{
    left = src->left;
    top = src->top;
    right = src->right;
    bottom = src->bottom;
    return this;
}
