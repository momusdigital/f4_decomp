// Functions of shared/regions/TESRegion in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14028b890  shared/regions/TESRegion.cpp:317
namespace ns_TESRegion_GetRegionMinX {
extern float real_7f7fffff;

float TESRegionPointList_GetMinX(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct TESRegion
{
    uint8_t unknown000[0x28];
    Node* pPointLists;
    float GetRegionMinX();
};

float TESRegion::GetRegionMinX()
{
    float result = real_7f7fffff;
    Node* node = pPointLists;
    while (node && node->unknown000) {
        float value = TESRegionPointList_GetMinX(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace ns_TESRegion_GetRegionMinX

// @f4 0x14028b950  shared/regions/TESRegion.cpp:357
namespace ns_TESRegion_GetRegionMinY {
extern float real_7f7fffff;

float TESRegionPointList_GetMinY(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct TESRegion
{
    uint8_t unknown000[0x28];
    Node* pPointLists;
    float GetRegionMinY();
};

float TESRegion::GetRegionMinY()
{
    float result = real_7f7fffff;
    Node* node = pPointLists;
    while (node && node->unknown000) {
        float value = TESRegionPointList_GetMinY(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace ns_TESRegion_GetRegionMinY
