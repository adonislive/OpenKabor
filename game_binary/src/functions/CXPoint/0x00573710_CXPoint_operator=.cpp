
// 0x00573710 stub_cr::CopyFrom: sets its two ints and copies itself to the first argument, like a two-int value built and returned
#pragma optimize("gty", on)
struct stub_cr {
    int a;
    int b;
    void CopyFrom(stub_cr* dest, int newA, int newB);   // 0x00573710
};
void stub_cr::CopyFrom(stub_cr* dest, int newA, int newB) {   // 0x00573710
    a = newA;
    b = newB;
    *dest = *this;
}
#pragma optimize("", on)
