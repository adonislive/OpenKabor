
// 0x0055747e cleanupObjectReferences

struct Creator {   // the ref-counted value class (dtor 0x00556bf1 ??1Creator@@QAE@XZ)
    int data[2];  // 8 bytes per member
    ~Creator();  // destructor = decrementReferenceCount @ 0x00556bf1
};

struct Container_CORR : Creator {
    Creator m1;
    Creator m2;
    Creator m3;
    Creator m4;
    Creator m5;
    ~Container_CORR();
};

Container_CORR::~Container_CORR()
{
}
