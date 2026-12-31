
// 0x005656d0 initializeStringIfEmpty
class CRC32Generator {   // definer's declaration (?generateCRC32@CRC32Generator@@QBEHPBEI@Z, 0x00568620)
public:
    int generateCRC32(const unsigned char* data, unsigned int len) const;   // 0x00568620
};

struct stub_005656d0 {
    int* field_0;
    int field_4;
    void initializeStringIfEmpty();   // 0x005656d0
};

#pragma optimize("t", on)
void stub_005656d0::initializeStringIfEmpty()   // 0x005656d0
{
    int val = field_4;
    if (val != 0) return;
    int* p = field_0;
    if (p == 0) return;
    int b = p[3];
    int a = p[2];
    CRC32Generator local;
    field_4 = local.generateCRC32((const unsigned char*)a, b);   // 0x00568620
}
#pragma optimize("", on)
