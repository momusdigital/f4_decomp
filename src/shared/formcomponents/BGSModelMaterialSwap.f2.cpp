// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "types/BGSMaterialSwap.h"

// @f4 0x140052fc0  shared/formcomponents/BGSModelMaterialSwap.cpp:498
extern float real_7f7fffff;
extern void BGSModelMaterialSwap_Apply(void*, void*, float, float, uint64_t);

struct BGSModelMaterialSwap {
    char pad[0x30];
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
    void SwapMaterials(NiAVObject* p);
};

void BGSModelMaterialSwap::SwapMaterials(NiAVObject* p)
{
    if (!p)
        return;
    float f = real_7f7fffff;
    if (!pSwapForm && f <= fColorRemappingIndex)
        return;
    BGSModelMaterialSwap_Apply(p, pSwapForm, fColorRemappingIndex, f, 0);
}

// @f4 0x1400531b0  shared/formcomponents/BGSModelMaterialSwap.cpp:344
namespace ns_BGSModelMaterialSwap_Apply {
class BGSMaterialSwap;
class NiAVObject;
struct Caps { float* d; void** b; void** e; void** a; float* c; };
extern float real_7f7fffff;
void BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(void*, const Caps&);
void BGSModelMaterialSwap_Apply(void* ap3D, void* apSwap, float afBaseColorRemappingIndex, float afColorRemappingIndexOverride, void* apRequestOnlyTask) {
    if (ap3D) {
        if (apSwap || afBaseColorRemappingIndex != real_7f7fffff || afColorRemappingIndexOverride != real_7f7fffff) {
            Caps caps = { &afColorRemappingIndexOverride, &apSwap, &apRequestOnlyTask, &ap3D, &afBaseColorRemappingIndex };
            BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(ap3D, caps);
        }
    }
}
}   // namespace ns_BGSModelMaterialSwap_Apply
