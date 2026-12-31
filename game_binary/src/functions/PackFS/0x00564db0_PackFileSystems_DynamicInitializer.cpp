// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
struct FCData { FCData* initializeFlagContainer(char* p1, char* p2); };   // 0x00565e30; definer's declaration (?initializeFlagContainer@FCData@@QAEPAU1@PAD0@Z)

#pragma optimize("t", on)
class FlagContainer_0x00565e30 { public: void initializeFlagContainer(char*, char*); };   // 0x00565e30
extern "C" void PackFileSystems_DynamicInitializer()   // 0x00564db0
{
    char flag1, flag2;
    ((FCData*)(((FlagContainer_0x00565e30*)0x00809948)))->initializeFlagContainer(&flag2, &flag1);   // 0x00565e30
}
#pragma optimize("", on)
