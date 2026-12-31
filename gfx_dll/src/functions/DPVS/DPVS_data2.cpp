// COMPILE_FLAGS: /O2
/* The rest of the visibility module's data: these follow the statics of t3dDPVSRenderRegions 0x1007eaf0. The names are the Mac client's. */
#include "DPVS.h"

extern "C" {
/* the heads of the lists of face groups */
MeshSubset s_pOpaqueMeshSubsetList = { 0, 0, 0, -1 };       /* 0x100f9268: the solid ones */
MeshSubset s_pChromaMeshSubsetList = { 0, 0, 0, -1 };       /* 0x100f9278: those with holes */
MeshSubset s_pAlphaMeshSubsetList = { 0, 0, 0, -1 };        /* 0x100f9288: the see-through ones */
}
