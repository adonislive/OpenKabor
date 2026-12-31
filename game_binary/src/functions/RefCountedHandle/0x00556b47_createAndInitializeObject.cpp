
struct InitObjParams_t { void initializeObjectWithParams(int flag, int param); };   // definer's declaration (?initializeObjectWithParams@InitObjParams_t@@QAEXHH@Z)
// 0x00556b47 createAndInitializeObject


inline void* operator new(unsigned int, void* where) { return where; }   // placement form (no throw spec: no null test)
struct Collection {   // the collection class (ctor 0x0055696e ??0Collection@@QAE@XZ)
    char pad[0xc]; int field_c;
    Collection();
};

struct Creator {
    Collection* pObj;
    int field4;
    Creator(int initFlag, int initParam);   // 0x00556b47 the ctor
};

// 0x00556b47
Creator::Creator(int initFlag, int initParam)
{
    Collection* p = (Collection*)::operator new(0x10);  // 0x005c675d
    if (p)
        p = (Collection*) new ((void*)p) Collection;   // ctor 0x0055696e (placement new into p)
    else
        p = 0;
    this->field4 = 0;
    this->pObj = p;
    ((InitObjParams_t*)(p))->initializeObjectWithParams(initFlag, initParam); // 0x00556919
    return;
}
