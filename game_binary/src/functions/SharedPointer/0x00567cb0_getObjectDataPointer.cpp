#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00567cb0 getObjectDataPointer
class inner_0x00567cb0 {
public:
    char pad[8];
    int val;
};
class stub_0x00567cb0 {
    inner_0x00567cb0* ptr;
public:
    int getObjectDataPointer();   // 0x00567cb0
};
int stub_0x00567cb0::getObjectDataPointer() { return ptr->val; }   // 0x00567cb0
