// The same code as eqgame 0x005667a0 (functions/HashMap/0x005667a0_HashMap_findNodeInHashMap.cpp).
// 0x10083cd0 _FileMap::insert: std::map::insert (the VC6 library; findNodeInHashMap here before), for _FileMap, the map of the files
// in a pack.
// Gives back the node of the key and whether the pair is new; a key that is there already keeps its value.
// The library makes `found` in one step and gives the new pair back directly; written so, the code is another one, as far as tried.
#include "FileMap.h"

struct ResultPair {     // std::pair<iterator, bool>
    FileMapNode* first;
    bool second;
    ResultPair() {}
    ResultPair(FileMapNode* const& node, const bool& isNew) : first(node), second(isNew) {}
};

ResultPair _FileMap::insert(const FileMapPair& pair)   // 0x10083cd0
{
    ResultPair found;
    found = insert((unsigned int*)&pair.key);   // 0x100841a0
    ResultPair answer(found.first, found.second);
    return answer;
}
