// Functions of gamebryo/corelibs/nicollision/NiTrigon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

class NiTrigon;
// @f4 0x141bfed60  gamebryo/corelibs/nicollision/NiTrigon.cpp:27
struct TrianglePoint
{
    float x;
    float y;
    float z;

    TrianglePoint()
    {}
    TrianglePoint(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}

    TrianglePoint Cross(const TrianglePoint& pt) const
    {
        return TrianglePoint(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    }
    void NiPoint3_Unitize();
};

struct Triangle
{
    int unk00;
    int unk04;
    int unk08;
    TrianglePoint m_kEdgeA;
    TrianglePoint m_kEdgeB;

    TrianglePoint GetNormal() const;
};

// Computes the cross product of m_kEdgeA and m_kEdgeB, normalizes it, and returns the resulting vector.
// src: New Vegas NiTrigon normal calculation twin.
TrianglePoint Triangle::GetNormal() const
{
    TrianglePoint kNormal = m_kEdgeA.Cross(m_kEdgeB);
    kNormal.NiPoint3_Unitize();
    return kNormal;
}

// @f4 0x141bfeee0  gamebryo/corelibs/nicollision/NiTrigon.cpp:45
extern "C" void NiPoint3_LoadBinary(void* self, void* src);

extern "C" void NiTrigon_LoadBinary(void* self, void* kStream)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    NiPoint3_LoadBinary(p, kStream);
    NiPoint3_LoadBinary(p + 0xC, kStream);
    NiPoint3_LoadBinary(p + 0x18, kStream);
}

// @f4 0x141bfef20  gamebryo/corelibs/nicollision/NiTrigon.cpp:52
extern "C" void NiPoint3_SaveBinary(void* self, void* src);

extern "C" void NiTrigon_SaveBinary(void* self, void* kStream)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    NiPoint3_SaveBinary(p, kStream);
    NiPoint3_SaveBinary(p + 0xC, kStream);
    NiPoint3_SaveBinary(p + 0x18, kStream);
}
