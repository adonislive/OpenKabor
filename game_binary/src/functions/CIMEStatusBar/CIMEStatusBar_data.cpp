// CIMEStatusBar_data.cpp -- CIMEStatusBar's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Special data names: typed globals / a class static / C names the callers spell, defined once each.
__declspec(selectany) unsigned short str_fmt_lc[4] = {0x25,0x6c,0x63,0x0};   // 0x0062c38c .data; ?str_fmt_lc@@3PAGA; from CIMEStatusBar's handlers 0x005c3960, 0x005c39d0, 0x005c3a60
