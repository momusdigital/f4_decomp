// Functions of bspathfinding/MovementUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424e9be0  bspathfinding/MovementUtils.cpp:96
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPoint4: four floats, one padded matrix row)
class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 (NiMatrix3, 48 bytes: three padded rows)
class NiMatrix3
{
public:
    // Sets a row from a vector (the padding cleared).
    void SetRow(int aiRow, const NiPoint3& arRow)
    {
        NiPoint4& rRow = m_pEntry[aiRow];
        rRow.x = arRow.x;
        rRow.y = arRow.y;
        rRow.z = arRow.z;
        rRow.w = 0.0f;
    }

    NiPoint4 m_pEntry[3];
};

extern const NiPoint3 NiPoint3_UNIT_Z;   // the up axis

namespace MovementUtils
{
    // The cross product of two vectors.
    inline NiPoint3 Cross(const NiPoint3& arLeft, const NiPoint3& arRight)
    {
        return NiPoint3(arLeft.y * arRight.z - arLeft.z * arRight.y, arLeft.z * arRight.x - arLeft.x * arRight.z,
                        arLeft.x * arRight.y - arLeft.y * arRight.x);
    }

    // The unit cross product of two vectors (zero when they are parallel).
    inline NiPoint3 UnitCross(const NiPoint3& arLeft, const NiPoint3& arRight)
    {
        const NiPoint3 kCross = Cross(arLeft, arRight);
        const float fLength = kCross.Length();
        if (fLength > 1e-06f)
        {
            const float fRecip = 1.0f / fLength;
            return NiPoint3(kCross.x * fRecip, kCross.y * fRecip, kCross.z * fRecip);
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }

    // The rotation that looks along the direction, kept upright.
    // src: PC_PDB_2019 0x1424e9be0
    void ComputeRotationFromDirection(const NiPoint3& arDirection, NiMatrix3& arOutRotation)
    {
        NiPoint3 kForward = arDirection;
        kForward.Unitize();
        const NiPoint3 kRight = UnitCross(kForward, NiPoint3_UNIT_Z);
        const NiPoint3 kUp = Cross(kRight, kForward);
        arOutRotation.SetRow(0, kRight);
        arOutRotation.SetRow(1, kForward);
        arOutRotation.SetRow(2, kUp);
    }
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
