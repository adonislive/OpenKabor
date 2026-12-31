extern const float g_0x005e8d08;   // 0x005e8d08 .rdata 0.0027777778f (const: the binary holds it in .rdata; defined in EQMisc_data.cpp)
extern const float g_0x005e8d0c;   // 0x005e8d0c .rdata 511.5f (const; defined in EQMisc_data.cpp)

// 0x004f3887 DegreesToHeading
// Our name: it scales degrees by 511.5/360 into heading units, for get_bearing 0x004f3777. PPC's symbol in this slot is
// convert_to_t3d(float), which says less, kept as a note; Mac has neither. The file name and label said get_bearing2.
float __cdecl DegreesToHeading(float degrees) {   // 0x004f3887
    float r = degrees;
    r *= g_0x005e8d0c;
    r *= g_0x005e8d08;
    return r;
}
