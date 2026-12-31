#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005657b0 PackFileSystem_GetPackFileSize
class inner_0x005657b0 {
public:
    char pad[8200];
    int val;
};
class stub_0x005657b0 {
    inner_0x005657b0* ptr;
public:
    int GetPackFileSize();   // 0x005657b0
};
int stub_0x005657b0::GetPackFileSize() { return ptr->val; }   // 0x005657b0
