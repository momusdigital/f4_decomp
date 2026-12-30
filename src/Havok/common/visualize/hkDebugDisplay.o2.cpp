// Functions of Havok/common/visualize/hkDebugDisplay in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkDebugDisplay
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" const __declspec(align(16)) int hkVector4fComparison_maskToComparison_hkDebugDisplay[64];

// @f4 0x1418e87f0  Havok/common/visualize/hkDebugDisplay.cpp:442
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkDebugDisplay
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2

class hkDebugDisplay {
public:
    void displayPlane(const hkVector4f& plane, const hkVector4f& offset, float scale, unsigned color, int id, int tag);
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
    void displayArrow(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};

// src: PC_PDB_2019 0x1418e87f0
void hkDebugDisplay::displayPlane(const hkVector4f& plane, const hkVector4f& offset,
                                  float scale, unsigned color, int id, int tag) {
    hkVector4f pt1, pt2;
    hkVector4f pos;
    pos.setMul(-plane.getComponent<3>(), plane);
    pos.add(offset);
    pt2.setZero();
    pt2((plane.getMajorAxis3() + 1) % 3) = 1.0f;
    hkVector4f tangent, binorm;
    tangent.setCross(plane, pt2);
    tangent.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 size; size.setFromFloat(scale);
    tangent.mul(size);
    binorm.setCross(tangent, plane);
    binorm.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    binorm.mul(size);
    for (int i = 0; i < 4; ++i) {
        pt1 = pos;
        pt2 = pos;
        if ((i % 4) / 2) pt1.sub(binorm); else pt1.add(binorm);
        if (((i + 1) % 4) / 2) pt1.sub(tangent); else pt1.add(tangent);
        if (((i + 1) % 4) / 2) pt2.sub(binorm); else pt2.add(binorm);
        if (((i + 2) % 4) / 2) pt2.sub(tangent); else pt2.add(tangent);
        displayLine(pt1, pt2, color, id, tag);
    }
    pt1.setMul(size, plane);
    displayArrow(pos, pt1, color, id, tag);
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
