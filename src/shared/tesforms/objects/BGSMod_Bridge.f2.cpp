// Functions of shared/tesforms/objects/BGSMod_Bridge in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1402f08e0  shared/tesforms/objects/BGSMod_Bridge.cpp:33
namespace ns_BGSMod_Property_CompareEQ_float {
struct Value
{
    int eOP;
    int unk04;
    float uValue_f;
};

bool BGSMod_Property_CompareEQ_float(Value* aValue, Value* apTest)
{
    return apTest->uValue_f == aValue->uValue_f;
}
}   // namespace ns_BGSMod_Property_CompareEQ_float

// @f4 0x1402f0900  shared/tesforms/objects/BGSMod_Bridge.cpp:40
namespace ns_BGSMod_Property_CompareNE_float {
struct Value
{
    int eOP;
    int unk04;
    float uValue_f;
};

bool BGSMod_Property_CompareNE_float(Value* aValue, Value* apTest)
{
    return apTest->uValue_f != aValue->uValue_f;
}
}   // namespace ns_BGSMod_Property_CompareNE_float

// @f4 0x1402f0960  shared/tesforms/objects/BGSMod_Bridge.cpp:75
// src: reasoned — tests the point's third coordinate against an inclusive
// interval.
bool IsPointHeightInRange(const float *point, const void *bounds) {
  const uint8_t *data = static_cast<const uint8_t *>(bounds);
  return point[2] >= *reinterpret_cast<const float *>(data + 8) &&
         point[2] <= *reinterpret_cast<const float *>(data + 0x28);
}
