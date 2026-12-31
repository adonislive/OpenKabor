// SoundManager_data.cpp -- SoundManager's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const double g_0x005e8df0 = 0.0005;   // 0x005e8df0 .rdata (bytes fca9f1d24d62403f); ?g_0x005e8df0@@3NB; from 0x0054e6ac MillibelsToPercent (exponent multiplier; caller was extern double)
// Tables the callers once spelled as their first element: callers now spell extern T g[]; the
// table runs to the next spelled address with the binary's bytes.
__declspec(selectany) char strings_MilesFast2DPositionalAudio[60] = "Miles Fast 2D Positional Audio\0" "\0" "#EXTINF:%d,%s\n\0" "\0" "#EXTM3U\n\0" "\0" "\0";   // 0x00622ec0 .data, 60 bytes to the next named address; ?strings_MilesFast2DPositionalAudio (0x00622ec0)@@3PADA; from 0x0054e6ee; typed (text)
