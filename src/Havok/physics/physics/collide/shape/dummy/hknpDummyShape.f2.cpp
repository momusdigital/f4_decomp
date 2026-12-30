// Functions of Havok/physics/physics/collide/shape/dummy/hknpDummyShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hknpShapeSignals.h"

// @f4 0x141e25170  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.cpp:41
extern void hkSignal1_unsigned_char_fire(void* signal, unsigned char value);


// hknpShape base fields occupy the first 0x30 bytes; the convex radius lives
// at 0x14, the axis-aligned box at 0x30 and the signals at 0x50.
struct hknpDummyShape
{
    unsigned char basePrefix[0x14];
    float m_convexRadius;
    unsigned char baseSuffix[0x18];
    hkAabb m_aabb;
    hknpShapeSignals m_signals;

    void setAabb(const hkAabb& aabb);
};

// src: PC_PDB_2019 0x141e25170
void hknpDummyShape::setAabb(const hkAabb& aabb)
{
    if (!m_aabb.equals(aabb) || m_convexRadius != 0.0f)
    {
        m_aabb = aabb;
        m_convexRadius = 0.0f;
        hkSignal1_unsigned_char_fire(&m_signals, 1);
    }
}
