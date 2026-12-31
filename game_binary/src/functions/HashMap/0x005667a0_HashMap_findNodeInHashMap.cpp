
// 0x005667a0 HashMap_findNodeInHashMap
struct Node;
struct ResultPair { Node* first; bool second; };   // definer's return type (0x00566c70 returns it by value)
struct HMData {   // definer's declaration (?findNodeInHashMapTree@HMData@@QAE?AUResultPair@@PAI@Z)
    ResultPair findNodeInHashMapTree(unsigned int* keyPtr);   // 0x00566c70
};
struct HashMap {
    void findNodeInHashMap(int* outputNode, int* keyPtr);   // 0x005667a0
};
#pragma optimize("t", on)
void HashMap::findNodeInHashMap(int* outputNode, int* keyPtr)   // 0x005667a0
{
    int localBuf[2];
    int* found = (((HMData*)this)->*(int* (HMData::*)(int*, int*))&HMData::findNodeInHashMapTree)(localBuf, keyPtr);   // 0x00566c70 (by-value return, called in its out-pointer form)
    int field0 = *found;
    int field1 = *(volatile int*)(found + 1);
    *(char*)(&localBuf[1]) = (char)field1;
    *outputNode = field0;
    outputNode[1] = localBuf[1];
}
#pragma optimize("", on)
