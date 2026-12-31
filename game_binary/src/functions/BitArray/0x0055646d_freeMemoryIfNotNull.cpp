// 0x0055646d freeMemoryIfNotNull

struct FreeIfNotNull_t_v { void* ptr; void DestroyCollection(); };   // 0x0055646d
struct Collection { ~Collection(); };   // the collection class (ctor 0x0055696e); this file defines its dtor
Collection::~Collection()   // 0x0055646d the dtor
{ if (((FreeIfNotNull_t_v*)this)->ptr) { ::operator delete(((FreeIfNotNull_t_v*)this)->ptr); } }  // 0x005c63b3
