/* 0x1002e980 _t3dParseBinaryWorldTree: fragment type 0x21: puts the world's BSP tree in memory, in place of the one it has, from
   a multiple of 32 bytes on: the room for one node more is for that. Gives its first node, or NULL when it needs more than
   100 MB (t3dAllocateMemory 0x10081140). */
#include "WorldFile.h"

typedef struct BinaryWorldTree {
    int tag;
    unsigned int numNodes;              /* 0x04 */
    int nodes[1];                       /* 0x08: 7 values each */
} BinaryWorldTree;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */

WorldNode* __cdecl _t3dParseBinaryWorldTree(T3D_BINARYLOADCONTEXT* file)   /* 0x1002e980 */
{
    BinaryWorldTree* fragment = (BinaryWorldTree*)file->fragment;
    int* data = fragment->nodes;
    WorldNode* nodes = (WorldNode*)t3dAllocateMemory((fragment->numNodes + 1) * sizeof(WorldNode));
    WorldNode* node;
    WorldNode* end;
    int number;

    if (nodes) {
        if (file->world->nodes)
            t3dFreeMemory((char*)file->world->nodes - file->world->nodesOffset);
        file->world->nodesOffset = 32 - ((int)nodes & 31);
        nodes = (WorldNode*)((char*)nodes + file->world->nodesOffset);
        file->world->nodes = nodes;
        end = nodes + fragment->numNodes;
        for (node = nodes; node < end; node++) {
            *(T3D_XYZ*)node->normal = *(T3D_XYZ*)data;
            data += 3;
            node->distance = *(float*)data++;
            node->regionNumber = *data++;
            number = *data++;
            if (number)
                node->front = nodes + number - 1;
            else
                node->front = 0;
            number = *data++;
            if (number)
                node->back = nodes + number - 1;
            else
                node->back = 0;
        }
    }
    return nodes;
}
