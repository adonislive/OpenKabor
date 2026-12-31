struct CXStrRep_gsl {
    char pad[0xc];
    int length;
};
class PackFSData {   // 0x004d6b1c's class (this folder's name); it was declared in CXStr.h line 47, but it is not a CXStr function
public:
    int rep;
    int getStringLength();   // 0x004d6b1c
};
// 0x004d6b1c PackFSData_getStringLength
int PackFSData::getStringLength() {   // 0x004d6b1c
    if (rep) return ((CXStrRep_gsl*)rep)->length;
    return 0;
}
