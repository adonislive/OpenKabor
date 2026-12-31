// EQ_TextO_data.cpp -- EQ_TextO's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// C names stored in .rdata: extern const inside extern "C" so each lands in .rdata like the binary
// (a C name carries no type or const); type = the one most referencing files declare (tie -> the lowest-address file).
extern "C" {
}
