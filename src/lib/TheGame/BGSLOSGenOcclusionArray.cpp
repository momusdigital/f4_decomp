// Functions of lib/TheGame/BGSLOSGenOcclusionArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142a6b930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray

// @f4 0x142a6b940  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenOcclusionArray {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenOcclusionArray;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenOcclusionArray(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenOcclusionArray);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenOcclusionArray

// @f4 0x142a6b950  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSLOSGenOcclusionArray;
extern float fBS2HkScaleSC_BGSLOSGenOcclusionArray;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSLOSGenOcclusionArray()
{
    fBS2HkScaleSC_BGSLOSGenOcclusionArray = 1.0f / fHk2BSScaleSC_BGSLOSGenOcclusionArray;
}

// @f4 0x142a6b970  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenOcclusionArray {
extern float fBS2HkScaleSC_BGSLOSGenOcclusionArray;
extern float vBS2HkScaleSC_BGSLOSGenOcclusionArray;
extern float vBS2HkScaleSC_m128_f32_1_BGSLOSGenOcclusionArray;
extern float vBS2HkScaleSC_m128_f32_2_BGSLOSGenOcclusionArray;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSLOSGenOcclusionArray()
{
    vBS2HkScaleSC_BGSLOSGenOcclusionArray = fBS2HkScaleSC_BGSLOSGenOcclusionArray;
    vBS2HkScaleSC_m128_f32_1_BGSLOSGenOcclusionArray = fBS2HkScaleSC_BGSLOSGenOcclusionArray;
    vBS2HkScaleSC_m128_f32_2_BGSLOSGenOcclusionArray = fBS2HkScaleSC_BGSLOSGenOcclusionArray;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLOSGenOcclusionArray

// @f4 0x142a6b9a0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSLOSGenOcclusionArray;
extern float vHk2BSScaleSC_BGSLOSGenOcclusionArray;
extern float vHk2BSScaleSC_m128_f32_1_BGSLOSGenOcclusionArray;
extern float vHk2BSScaleSC_m128_f32_2_BGSLOSGenOcclusionArray;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSLOSGenOcclusionArray()
{
    vHk2BSScaleSC_BGSLOSGenOcclusionArray = fHk2BSScaleSC_BGSLOSGenOcclusionArray;
    vHk2BSScaleSC_m128_f32_1_BGSLOSGenOcclusionArray = fHk2BSScaleSC_BGSLOSGenOcclusionArray;
    vHk2BSScaleSC_m128_f32_2_BGSLOSGenOcclusionArray = fHk2BSScaleSC_BGSLOSGenOcclusionArray;
}

// @f4 0x142bc2380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSLOSGenOcclusionArray

// @f4 0x142bc2390
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSLOSGenOcclusionArray()
{
}
