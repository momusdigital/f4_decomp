// Functions of Havok/common/visualize/shape/hkDisplaySemiCircle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141aaa450  Havok/common/visualize/shape/hkDisplaySemiCircle.cpp:42
namespace ns_hkDisplaySemiCircle_generatePoints {
// src: PC_PDB_2019 0x141aaa450

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];







extern "C" void hkRotationf_setAxisAngle_float(hkMatrix3f* mat, const hkVector4f& axis, float angle);

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDisplaySemiCircle {
protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& pointsOut);

    unsigned char m_f00[0x70];
    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSteps;
};

void hkDisplaySemiCircle::generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& points) {
    float step = (m_thetaMax - m_thetaMin) / (float)m_numSteps;
    hkMatrix3f rot;
    hkRotationf_setAxisAngle_float(&rot, m_normal, m_thetaMin);

    hkVector4f startPos;
    __m128 rad = _mm_set1_ps(m_radius);
    startPos.m_quad = _mm_mul_ps(rad, m_perp.m_quad);
    startPos.setRotatedDir(rot, startPos);
    startPos.m_quad = _mm_add_ps(startPos.m_quad, m_center.m_quad);

    hkRotationf_setAxisAngle_float(&rot, m_normal, step);

    int n = m_numSteps + 2;
    int cap = points.m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int newCap = n;
        if (n < cap * 2) {
            newCap = cap * 2;
        }
        hkArrayUtil::_reserve(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, &points, newCap, 0x10);
    }
    points.m_size = n;
    points.m_data[0].m_quad = startPos.m_quad;

    for (int i = 0; i <= m_numSteps; ++i) {
        hkVector4f next;
        next.m_quad = _mm_sub_ps(startPos.m_quad, m_center.m_quad);
        next.setRotatedDir(rot, next);
        next.m_quad = _mm_add_ps(next.m_quad, m_center.m_quad);
        points.m_data[i + 1].m_quad = next.m_quad;
        startPos.m_quad = next.m_quad;
    }
}
}   // namespace ns_hkDisplaySemiCircle_generatePoints
