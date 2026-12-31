// AltAdvManager_data.cpp -- AltAdvManager's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// 0x007f7b60 (SkillDict[29], read by CalculateHideTimeReduce) is now inside SkillDict g_0x007f7aec (EQ_Main_data.cpp)
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const double g_0x005e8608 = 1.5;   // 0x005e8608 .rdata (bytes 000000000000f83f); ?g_0x005e8608@@3NB; from 0x004b7bfc
__declspec(selectany) extern const double g_0x005e8610 = 1.25;   // 0x005e8610 .rdata (bytes 000000000000f43f); ?g_0x005e8610@@3NB; from 0x004b7bfc
__declspec(selectany) extern const double g_0x005e8620 = 5.0;   // 0x005e8620 .rdata (bytes 0000000000001440); ?g_0x005e8620@@3NB; from 0x004b7bfc
// 0x005e8628 2.0: the literal __real@8@40008000000000000000 (order map), shared with the C runtime's powhlp as in eqgame
__declspec(selectany) extern const double g_0x005e8618 = 10.0;   // 0x005e8618 .rdata (bytes 0000000000002440); ?g_0x005e8618@@3NB; shared by 0x004b7bfc, 0x004b961b, 0x00530fd3, 0x0054e6ac (callers were extern double)
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
