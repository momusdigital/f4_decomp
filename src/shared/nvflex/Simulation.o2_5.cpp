// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1402704e0  shared/nvflex/utility.h:209
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiQuaternion;

namespace NVFlex
{
    // src: PDB 1.10.155 (struct NVFlex::Quaternion: x, y, z, w at 0x00 to 0x0c, the size 0x10 and the four constructors with their parameters, all checked against the PDB's record)
    struct Quaternion
    {
        Quaternion(const NiQuaternion& q);
        Quaternion(const NVFlex::Quaternion& q);
        Quaternion(float _x, float _y, float _z, float _w);
        Quaternion();

        float x;
        float y;
        float z;
        float w;
    };
}

// src: PC_PDB_2019 0x1402704e0 (function and parameter names)
namespace NVFlex
{
    NiPoint3 Rotate(const Quaternion& q, const NiPoint3& x)
    {
        NiPoint3 qVec(q.x, q.y, q.z); // Q14: the quaternion xyz as a point, kept for the bytes (the PDB lists no such local); 380 B with it, 381 B written at each use, 388 B in the expanded scalar form
        return x * (2.0f * q.w * q.w - 1.0f) + qVec.Cross(x) * q.w * 2.0f + qVec * qVec.Dot(x) * 2.0f;
    }
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
