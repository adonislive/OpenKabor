/* 0x1001efb0 compareEdges (our name): the order of two edges for qsort, by the addresses of their first and then their second vertex.
   Gives -1, 0 or 1. Nothing in the DLL names this function. */

int __cdecl compareEdges(const void* first, const void* second)   /* 0x1001efb0 */
{
    char* const* a = (char* const*)first;
    char* const* b = (char* const*)second;

    if (a[0] < b[0])
        return -1;
    if (a[0] > b[0])
        return 1;
    if (a[1] < b[1])
        return -1;
    return a[1] > b[1];
}
