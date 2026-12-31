// CCompassWnd_data.cpp -- CCompassWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const double g_0x005e4800 = 145.0;   // 0x005e4800 .rdata (bytes 0000000000206240); ?g_0x005e4800@@3NB; from 0x0041564d
__declspec(selectany) extern const double g_0x005e4808 = 0.3515625;   // 0x005e4808 .rdata (bytes 000000000080d63f); ?g_0x005e4808@@3NB; from 0x0041564d
__declspec(selectany) extern const double g_0x005e46e8 = 160.0;   // 0x005e46e8 .rdata (bytes 0000000000006440); ?g_0x005e46e8@@3NB; from 0x0041584e
__declspec(selectany) extern const double g_0x005e46f0 = 80.0;   // 0x005e46f0 .rdata (bytes 0000000000005440); ?g_0x005e46f0@@3NB; from 0x0041584e
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
__declspec(selectany) extern const unsigned char g_0x005e47fc[4] = {0x00,0x00,0x00,0x00};   // 0x005e47fc .rdata, 4 B no definition of ours covered (after ??_7CCompassWnd@@6B@)
