// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408c49b0  game/ai/combat/CombatMathUtilities.cpp:64
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class NiMatrix3 {
public:
  float entry[3][4];
  NiPoint3 operator*(const NiPoint3 &p) const {
    NiPoint3 result;
    result.x = entry[0][0] * p.x + entry[0][1] * p.y + entry[0][2] * p.z;
    result.y = entry[1][0] * p.x + entry[1][1] * p.y + entry[1][2] * p.z;
    result.z = entry[2][0] * p.x + entry[2][1] * p.y + entry[2][2] * p.z;
    return result;
  }
};

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  void *vptr;
  unsigned int uiData[2];
};

class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center;
  NiPoint3 HalfExtents;
  float fPad[2];
  void AddPoint(const NiPoint3 &arPoint, float afOffset);
};

// src: PC_PDB_2019 0x1408c49b0
void Box::AddPoint(const NiPoint3 &arPoint, float afOffset) {
  NiPoint3 local = Orientation * (arPoint - Center);
  NiPoint3 boxMin(Min(-HalfExtents.x, local.x - afOffset),
                  Min(-HalfExtents.y, local.y - afOffset),
                  Min(-HalfExtents.z, local.z - afOffset));
  NiPoint3 boxMax(Max(HalfExtents.x, local.x + afOffset),
                  Max(HalfExtents.y, local.y + afOffset),
                  Max(HalfExtents.z, local.z + afOffset));
  Center -= (boxMax + boxMin) * 0.5f;
  HalfExtents = (boxMax - boxMin) * 0.5f;
}
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
