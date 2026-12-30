// Functions of gamebryo/corelibs/nicollision/NiDistSegBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include "types/NiBox.h"

// @f4 0x141bfd8f0  gamebryo/corelibs/nicollision/NiDistSegBox.cpp:215
struct Vec3
{
    float x, y, z;
};

struct Shape
{
    char pad00[0x30];
    Vec3 origin;          // 0x30

    void CaseNoZeros(const Vec3* point, const Vec3* dir, void* a, void* b);
};

void Face_NiDistSegBox(Shape* self, uint32_t i, uint32_t j, uint32_t k,
                   const Vec3* point, const Vec3* dir, Vec3* rel,
                   void* a, void* b);

void Shape::CaseNoZeros(const Vec3* rkPnt, const Vec3* rkDir, void* fLParam, void* rfSqrDistance)
{
    Vec3 kPmE;
    kPmE.x = rkPnt->x - origin.x;
    kPmE.y = rkPnt->y - origin.y;
    kPmE.z = rkPnt->z - origin.z;
    if (rkDir->y * kPmE.x >= rkDir->x * kPmE.y)
    {
        if (kPmE.x * rkDir->z >= rkDir->x * kPmE.z)
            Face_NiDistSegBox(this, 0, 1, 2, rkPnt, rkDir, &kPmE, fLParam, rfSqrDistance);
        else
            Face_NiDistSegBox(this, 2, 0, 1, rkPnt, rkDir, &kPmE, fLParam, rfSqrDistance);
    }
    else
    {
        if (kPmE.y * rkDir->z >= rkDir->y * kPmE.z)
            Face_NiDistSegBox(this, 1, 2, 0, rkPnt, rkDir, &kPmE, fLParam, rfSqrDistance);
        else
            Face_NiDistSegBox(this, 2, 0, 1, rkPnt, rkDir, &kPmE, fLParam, rfSqrDistance);
    }
}

// @f4 0x141bfdd70  gamebryo/corelibs/nicollision/NiDistSegBox.cpp:361

// Clamps a point given in box coordinates to the box, adding the squared distance it moved to rfSqrDistance.
// src: PC_PDB_2019 0x141bfdd70
void Case000(const NiBox& kBox, NiPoint3& rkPnt, float& rfSqrDistance)
{
    float fDelta;

    if (!(-kBox.m_afExtent[0] <= rkPnt.x)) {
        fDelta = rkPnt.x + kBox.m_afExtent[0];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.x = -kBox.m_afExtent[0];
    } else if (rkPnt.x > kBox.m_afExtent[0]) {
        fDelta = rkPnt.x - kBox.m_afExtent[0];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.x = kBox.m_afExtent[0];
    }

    if (!(-kBox.m_afExtent[1] <= rkPnt.y)) {
        fDelta = rkPnt.y + kBox.m_afExtent[1];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.y = -kBox.m_afExtent[1];
    } else if (rkPnt.y > kBox.m_afExtent[1]) {
        fDelta = rkPnt.y - kBox.m_afExtent[1];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.y = kBox.m_afExtent[1];
    }

    if (!(-kBox.m_afExtent[2] <= rkPnt.z)) {
        fDelta = rkPnt.z + kBox.m_afExtent[2];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.z = -kBox.m_afExtent[2];
    } else if (rkPnt.z > kBox.m_afExtent[2]) {
        fDelta = rkPnt.z - kBox.m_afExtent[2];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.z = kBox.m_afExtent[2];
    }
}
