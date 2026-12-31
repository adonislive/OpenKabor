/* 0x1007bb30 _t3dInitArcTanTree (named as in the Mac and PPC clients, initializeNodeArray here before): fills the table with the tangents
   and cotangents of the angles 0..127 (512 to the circle) and links it as a search tree by tangent, from the middle entry 64. Gives 1. */
#include "Fix16.h"
#include "Fix16asm.h"

int _t3dInitArcTanTree(void)
{
    int* cosine = t3dg_pMathVars->cosineFix16;
    int* sine = t3dg_pMathVars->sineFix16;
    float* cosine_float = t3dg_pMathVars->cosine;
    float* sine_float = t3dg_pMathVars->sine;
    ArcTanTreeNode* nodes = t3dg_pMathVars->arcTanTree;
    unsigned int i;
    int result;

    for (i = 0; i < 128; i++) {
        nodes[i].tangentFix16 = fix16Div(sine[i], cosine[i]);
        if (cosine_float[i] == 0.0f)
            nodes[i].tangent = 1e30f;
        else
            nodes[i].tangent = sine_float[i] / cosine_float[i];
        if (i == 0) {
            nodes[0].cotangentFix16 = FIX16_MAX;
            nodes[0].cotangent = 1e30f;
        } else {
            nodes[i].cotangentFix16 = fix16Div(cosine[i], sine[i]);
            nodes[i].cotangent = cosine_float[i] / sine_float[i];
        }
    }
    nodes[64].smaller = &nodes[32];
    result = _t3dInitArcTanTreeNode(nodes, 0, 63);
    if (result < 0)
        return result;
    nodes[64].larger = &nodes[96];
    return _t3dInitArcTanTreeNode(nodes, 65, 127);
}
