// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"

// @f4 0x142490b90  bspathfinding/BSPathfind.cpp:1893
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
struct PathingMemoryContext {
  unsigned previous;
  PathingMemoryContext() : previous(etMemContextS) { etMemContextS = 0x47; }
  ~PathingMemoryContext() { etMemContextS = previous; }
};
class BSPathingLocation {
public:
  BSPathingLocation() throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
extern const NiPoint3 NiPoint3_UNIT_Z;
static inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
static inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  return NiPoint3(a.x * scale, a.y * scale, a.z * scale);
}
static inline float SqrLength(const NiPoint3 &p) {
  return p.x * p.x + p.y * p.y + p.z * p.z;
}
static inline NiPoint3 UnitCross(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 cross(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                 a.x * b.y - a.y * b.x);
  float length = sqrtf(SqrLength(cross));
  if (length > 1e-6f) {
    float inv = 1.f / length;
    cross.x *= inv;
    cross.y *= inv;
    cross.z *= inv;
  } else {
    cross.x = 0;
    cross.y = 0;
    cross.z = 0;
  }
  return cross;
}
static inline void AssignPoint(NiPoint3 &a, const NiPoint3 &b) {
  a.x = b.x;
  a.y = b.y;
  a.z = b.z;
}
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(
      BSPathingLocation &, const NiPoint3 &, BSPathingLocation *,
      CheckLineOfSightFilter *) throw(); // Q14: nonthrowing path query
  bool CheckLineOfSight(BSPathingLocation &start, const BSPathingLocation &goal,
                        BSPathingLocation *hit) {
    PathingMemoryContext context;
    return CheckLineOfSight(start, goal.Location, hit, 0);
  }
  NiPoint3 ComputeFinalTangentForActor(float, const BSPathingLocation &, float);
};
// src: PC_PDB_2019 0x142490b90
NiPoint3 BSPathing::ComputeFinalTangentForActor(
    float afHeading, const BSPathingLocation &aLocation, float afRadius) {
  PathingMemoryContext context;
  NiPoint3 heading(sinf(afHeading), cosf(afHeading), 0);
  BSPathingLocation startLoc(aLocation);
  NiPoint3 origin(startLoc.Location.x, startLoc.Location.y,
                  startLoc.Location.z);
  NiPoint3 end = origin - heading * 256.0f;
  BSPathingLocation retIntersection;
  if (!CheckLineOfSight(startLoc, end, &retIntersection, 0))
    AssignPoint(end, retIntersection.Location);
  NiPoint3 direction = end - origin;
  NiPoint3 side = UnitCross(direction, NiPoint3_UNIT_Z) * afRadius;
  BSPathingLocation startLeft(origin - side, startLoc);
  BSPathingLocation goalLeft(end - side, startLoc);
  if (!CheckLineOfSight(startLeft, goalLeft, &retIntersection) &&
      SqrLength(retIntersection.Location - startLeft.Location) <
          SqrLength(direction))
    AssignPoint(end, retIntersection.Location);
  BSPathingLocation startRight(origin + side, startLoc);
  BSPathingLocation goalRight(end + side, startLoc);
  if (!CheckLineOfSight(startRight, goalRight, &retIntersection) &&
      SqrLength(retIntersection.Location - startRight.Location) <
          SqrLength(direction))
    AssignPoint(end, retIntersection.Location);
  return origin - end;
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
