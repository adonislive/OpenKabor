// 0x100802d0 _DeferD3DXMesh (named as in the PPC client, registerEntityAttachments here before): puts the face groups of a region's mesh into
// the lists that _RenderD3DXMeshes 0x10080370 draws, each behind one with the same bitmap if there is one. The entry never has a mesh
// (t3dDPVSAddRegion 0x1007edf0), so nothing is put there.
#include "DPVS.h"

extern "C" void __cdecl _DeferD3DXMesh(DPVSEntry* entry)
{
    int i;
    MeshSubset* list;
    MeshSubset* at;
    MeshSubset* added;

    if (!entry->mesh)
        return;
    for (i = 0; i < entry->numMaterials; i++) {
        if (!entry->materials[i].bitmap)
            continue;
        at = NULL;
        switch (entry->materials[i].kind) {
        case 0:
            at = &s_pOpaqueMeshSubsetList;
            break;
        case 1:
            at = &s_pChromaMeshSubsetList;
            break;
        case 2:
            at = &s_pAlphaMeshSubsetList;
            break;
        }
        list = at;
        while (at && at->bitmap != entry->materials[i].bitmap)
            at = at->next;
        if (!at)
            at = list;
        added = new MeshSubset;
        if (!added)
            return;
        added->next = at->next;
        at->next = added;
        added->mesh = entry->mesh;
        added->bitmap = entry->materials[i].bitmap;
        added->number = i;
    }
}
