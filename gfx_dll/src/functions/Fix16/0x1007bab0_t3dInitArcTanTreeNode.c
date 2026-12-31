/* 0x1007bab0 _t3dInitArcTanTreeNode (named as in the Mac and PPC clients, buildBinaryTree here before): links the table's entries
   first..last into a search tree; an entry with nothing on one side points to itself there. Gives 1, or -10293 for an entry outside the
   table, which can't happen with the two calls in _t3dInitArcTanTree 0x1007bb30. */
#include "Fix16.h"

int _t3dInitArcTanTreeNode(ArcTanTreeNode* nodes, int first, int last)
{
    int middle;
    int result = 1;

    if (first <= last) {
        middle = (first + last + 1) >> 1;
        if (middle < 0 || middle >= 128) {
            result = -10293;
            goto done;
        }
        nodes[middle].smaller = &nodes[(first + middle) >> 1];
        result = _t3dInitArcTanTreeNode(nodes, first, middle - 1);
        if (result < 0)
            goto done;
        nodes[middle].larger = &nodes[(middle + last + 1) >> 1];
        result = _t3dInitArcTanTreeNode(nodes, middle + 1, last);
        if (result < 0)
            goto done;
    }
done:
    return result;
}
