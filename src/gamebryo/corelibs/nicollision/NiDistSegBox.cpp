// Functions of gamebryo/corelibs/nicollision/NiDistSegBox in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiBox.h"
#include "types/NiSegment.h"

// @f4 0x141bfcb10  gamebryo/corelibs/nicollision/NiDistSegBox.cpp:407
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiSqrDistance_Compute_NiSegment_NiBox {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiBox {
public:
  NiPoint3 m_kCenter;
  NiPoint3 m_akAxis[3];
  float m_afExtent[3];
};

extern void Face_NiDistSegBox(const NiBox &kBox, int i0, int i1, int i2, NiPoint3 &rkPnt, const NiPoint3 &rkDir,
                          const NiPoint3 &rkPmE, float &fLParam, float &rfSqrDistance);
extern void Case0(const NiBox &kBox, int i0, int i1, int i2, NiPoint3 &rkPnt, const NiPoint3 &rkDir,
                          float &fLParam, float &rfSqrDistance);
extern void Case000(const NiBox &kBox, NiPoint3 &rkPnt, float &rfSqrDistance);

static inline float &Coordinate(NiPoint3 &point, int axis) { return reinterpret_cast<float *>(&point)[axis]; }

static inline float Coordinate(const NiPoint3 &point, int axis) { return (&point.x)[axis]; }

class NiSqrDistance {
public:
  static float Compute(const NiPoint3 &kPoint, const NiBox &kBox, float &fBoxParam0, float &fBoxParam1,
                       float &fBoxParam2);
  static float Compute(const NiSegment &kSeg, const NiBox &kBox, float &fSegParam, float &fBoxParam0,
                       float &fBoxParam1, float &fBoxParam2);
};

// src: PC_PDB_2019 0x141bfcb10
float NiSqrDistance::Compute(const NiSegment &kSeg, const NiBox &kBox, float &fSegParam, float &fBoxParam0,
                             float &fBoxParam1, float &fBoxParam2) {
  // Project the segment into box coordinates.
  NiPoint3 kDiff(kSeg.m_kOrigin);
  kDiff.x -= kBox.m_kCenter.x;
  kDiff.y -= kBox.m_kCenter.y;
  kDiff.z -= kBox.m_kCenter.z;
  NiPoint3 kPnt(kDiff.Dot(kBox.m_akAxis[0]), kDiff.Dot(kBox.m_akAxis[1]), kDiff.Dot(kBox.m_akAxis[2]));
  NiPoint3 kDir(kSeg.m_kDirection.Dot(kBox.m_akAxis[0]), kSeg.m_kDirection.Dot(kBox.m_akAxis[1]),
                kSeg.m_kDirection.Dot(kBox.m_akAxis[2]));
  // Reflect the segment into the positive octant.
  bool bReflect[3];
  for (int i = 0; i != 3; ++i) {
    if (Coordinate(kDir, i) < 0.0f) {
      Coordinate(kPnt, i) = -Coordinate(kPnt, i);
      Coordinate(kDir, i) = -Coordinate(kDir, i);
      bReflect[i] = true;
    } else {
      bReflect[i] = false;
    }
  }

  fSegParam = 0.0f;
  float fSqrDistance = 0.0f;
  NiPoint3 scratch;

  if (kDir.x > 0.0f) {
    if (kDir.y > 0.0f) {
      if (kDir.z > 0.0f) {
        // Pick the first face reached by the line.
        scratch = NiPoint3(Coordinate(kPnt, 0) - kBox.m_afExtent[0], Coordinate(kPnt, 1) - kBox.m_afExtent[1],
                           Coordinate(kPnt, 2) - kBox.m_afExtent[2]);
        if (kDir.y * scratch.x >= kDir.x * scratch.y) {
          if (kDir.z * scratch.x >= kDir.x * scratch.z) {
            Face_NiDistSegBox(kBox, 0, 1, 2, kPnt, kDir, scratch, fSegParam, fSqrDistance);
          } else {
            Face_NiDistSegBox(kBox, 2, 0, 1, kPnt, kDir, scratch, fSegParam, fSqrDistance);
          }
        } else {
          if (kDir.z * scratch.y >= kDir.y * scratch.z) {
            Face_NiDistSegBox(kBox, 1, 2, 0, kPnt, kDir, scratch, fSegParam, fSqrDistance);
          } else {
            Face_NiDistSegBox(kBox, 2, 0, 1, kPnt, kDir, scratch, fSegParam, fSqrDistance);
          }
        }
      } else {
        Case0(kBox, 0, 1, 2, kPnt, kDir, fSegParam, fSqrDistance);
      }
    } else {
      if (kDir.z > 0.0f) {
        Case0(kBox, 0, 2, 1, kPnt, kDir, fSegParam, fSqrDistance);
      } else {
        // Motion along the x axis only.
        fSegParam = (kBox.m_afExtent[0] - Coordinate(kPnt, 0)) / kDir.x;
        Coordinate(kPnt, 0) = kBox.m_afExtent[0];
        const float extentY = kBox.m_afExtent[1];
        if (Coordinate(kPnt, 1) < -extentY) {
          float fDelta = Coordinate(kPnt, 1) + extentY;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 1) = -extentY;
        } else if (Coordinate(kPnt, 1) > extentY) {
          float fDelta = Coordinate(kPnt, 1) - extentY;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 1) = extentY;
        }
        const float extentZ = kBox.m_afExtent[2];
        if (Coordinate(kPnt, 2) < -extentZ) {
          float fDelta = Coordinate(kPnt, 2) + extentZ;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 2) = -extentZ;
        } else if (Coordinate(kPnt, 2) > extentZ) {
          float fDelta = Coordinate(kPnt, 2) - extentZ;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 2) = extentZ;
        }
      }
    }
  } else {
    if (kDir.y > 0.0f) {
      if (kDir.z > 0.0f) {
        Case0(kBox, 1, 2, 0, kPnt, kDir, fSegParam, fSqrDistance);
      } else {
        // Motion along the y axis only.
        fSegParam = (kBox.m_afExtent[1] - Coordinate(kPnt, 1)) / kDir.y;
        Coordinate(kPnt, 1) = kBox.m_afExtent[1];
        const float extentX = kBox.m_afExtent[0];
        if (Coordinate(kPnt, 0) < -extentX) {
          float fDelta = Coordinate(kPnt, 0) + extentX;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 0) = -extentX;
        } else if (Coordinate(kPnt, 0) > extentX) {
          float fDelta = Coordinate(kPnt, 0) - extentX;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 0) = extentX;
        }
        const float extentZ = kBox.m_afExtent[2];
        if (Coordinate(kPnt, 2) < -extentZ) {
          float fDelta = Coordinate(kPnt, 2) + extentZ;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 2) = -extentZ;
        } else if (Coordinate(kPnt, 2) > extentZ) {
          float fDelta = Coordinate(kPnt, 2) - extentZ;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 2) = extentZ;
        }
      }
    } else {
      if (kDir.z > 0.0f) {
        // Motion along the z axis only.
        fSegParam = (kBox.m_afExtent[2] - Coordinate(kPnt, 2)) / kDir.z;
        Coordinate(kPnt, 2) = kBox.m_afExtent[2];
        const float extentX = kBox.m_afExtent[0];
        if (Coordinate(kPnt, 0) < -extentX) {
          float fDelta = Coordinate(kPnt, 0) + extentX;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 0) = -extentX;
        } else if (Coordinate(kPnt, 0) > extentX) {
          float fDelta = Coordinate(kPnt, 0) - extentX;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 0) = extentX;
        }
        const float extentY = kBox.m_afExtent[1];
        if (Coordinate(kPnt, 1) < -extentY) {
          float fDelta = Coordinate(kPnt, 1) + extentY;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 1) = -extentY;
        } else if (Coordinate(kPnt, 1) > extentY) {
          float fDelta = Coordinate(kPnt, 1) - extentY;
          fSqrDistance += fDelta * fDelta;
          Coordinate(kPnt, 1) = extentY;
        }
      } else {
        Case000(kBox, kPnt, fSqrDistance);
      }
    }
  }

  const float lineParam = fSegParam;
  if (lineParam >= 0.0f) {
    if (lineParam <= 1.0f) {
      // Restore the signs of the box coordinates.
      if (bReflect[0])
        Coordinate(kPnt, 0) = -Coordinate(kPnt, 0);
      if (bReflect[1])
        Coordinate(kPnt, 1) = -Coordinate(kPnt, 1);
      if (bReflect[2])
        Coordinate(kPnt, 2) = -Coordinate(kPnt, 2);
      fBoxParam0 = Coordinate(kPnt, 0);
      fBoxParam1 = Coordinate(kPnt, 1);
      fBoxParam2 = Coordinate(kPnt, 2);
      return fSqrDistance;
    }
    fSegParam = 1.0f;
    scratch = kSeg.m_kOrigin;
    scratch += kSeg.m_kDirection;
    return Compute(scratch, kBox, fBoxParam0, fBoxParam1, fBoxParam2);
  }
  fSegParam = 0.0f;
  return Compute(kSeg.m_kOrigin, kBox, fBoxParam0, fBoxParam1, fBoxParam2);
}

// @f4-second-body 0x141bfd160
void Face_NiDistSegBox(const NiBox &kBox, int i0, int i1, int i2, NiPoint3 &rkPnt, const NiPoint3 &rkDir,
                   const NiPoint3 &rkPmE, float &fLParam, float &rfSqrDistance) {
  NiPoint3 kPpE;
  float fLSqr, fInv, fTmp, fParam, fT, fDelta;

  Coordinate(kPpE, i1) = Coordinate(rkPnt, i1) + kBox.m_afExtent[i1];
  Coordinate(kPpE, i2) = Coordinate(rkPnt, i2) + kBox.m_afExtent[i2];
  const float cross1 = Coordinate(rkDir, i1) * Coordinate(rkPmE, i0);
  const float face1 = Coordinate(rkDir, i0) * Coordinate(kPpE, i1);
  if (face1 >= cross1) {
    if (Coordinate(rkDir, i0) * Coordinate(kPpE, i2) >= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0)) {
      Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
      fInv = 1.0f / Coordinate(rkDir, i0);
      Coordinate(rkPnt, i1) -= Coordinate(rkDir, i1) * Coordinate(rkPmE, i0) * fInv;
      Coordinate(rkPnt, i2) -= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0) * fInv;
      fLParam = -Coordinate(rkPmE, i0) * fInv;
    } else {
      fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
      fTmp = fLSqr * Coordinate(kPpE, i1) -
             Coordinate(rkDir, i1) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                      Coordinate(rkDir, i2) * Coordinate(kPpE, i2));
      if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i1]) {
        fT = fTmp / fLSqr;
        fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
        fTmp = Coordinate(kPpE, i1) - fT;
        fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * fTmp +
                 Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
        fParam = -fDelta / fLSqr;
        rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) + fTmp * fTmp +
                         Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
        fLParam = fParam;
        Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
        Coordinate(rkPnt, i1) = fT - kBox.m_afExtent[i1];
        Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
      } else {
        fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
        fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                 Coordinate(rkDir, i1) * Coordinate(rkPmE, i1) + Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
        fParam = -fDelta / fLSqr;
        rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(rkPmE, i1) * Coordinate(rkPmE, i1) +
                         Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
        fLParam = fParam;
        Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
        Coordinate(rkPnt, i1) = kBox.m_afExtent[i1];
        Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
      }
    }
  } else {
    if (Coordinate(rkDir, i0) * Coordinate(kPpE, i2) >= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0)) {
      fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
      fTmp = fLSqr * Coordinate(kPpE, i2) -
             Coordinate(rkDir, i2) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                      Coordinate(rkDir, i1) * Coordinate(kPpE, i1));
      if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i2]) {
        fT = fTmp / fLSqr;
        fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
        fTmp = Coordinate(kPpE, i2) - fT;
        fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                 Coordinate(rkDir, i1) * Coordinate(kPpE, i1) + Coordinate(rkDir, i2) * fTmp;
        fParam = -fDelta / fLSqr;
        rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(kPpE, i1) * Coordinate(kPpE, i1) + fTmp * fTmp + fDelta * fParam;
        fLParam = fParam;
        Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
        Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
        Coordinate(rkPnt, i2) = fT - kBox.m_afExtent[i2];
      } else {
        fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
        fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                 Coordinate(rkDir, i1) * Coordinate(kPpE, i1) + Coordinate(rkDir, i2) * Coordinate(rkPmE, i2);
        fParam = -fDelta / fLSqr;
        rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                         Coordinate(rkPmE, i2) * Coordinate(rkPmE, i2) + fDelta * fParam;
        fLParam = fParam;
        Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
        Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
        Coordinate(rkPnt, i2) = kBox.m_afExtent[i2];
      }
    } else {
      fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
      fTmp = fLSqr * Coordinate(kPpE, i1) -
             Coordinate(rkDir, i1) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                      Coordinate(rkDir, i2) * Coordinate(kPpE, i2));
      if (fTmp >= 0.0f) {
        if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i1]) {
          fT = fTmp / fLSqr;
          fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
          fTmp = Coordinate(kPpE, i1) - fT;
          fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * fTmp +
                   Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
          fParam = -fDelta / fLSqr;
          rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) + fTmp * fTmp +
                           Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
          fLParam = fParam;
          Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
          Coordinate(rkPnt, i1) = fT - kBox.m_afExtent[i1];
          Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
        } else {
          fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
          fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                   Coordinate(rkDir, i1) * Coordinate(rkPmE, i1) +
                   Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
          fParam = -fDelta / fLSqr;
          rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                           Coordinate(rkPmE, i1) * Coordinate(rkPmE, i1) +
                           Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
          fLParam = fParam;
          Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
          Coordinate(rkPnt, i1) = kBox.m_afExtent[i1];
          Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
        }
        return;
      }
      fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
      const float &direction2 = Coordinate(rkDir, i2);
      const float projection =
          Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * Coordinate(kPpE, i1);
      fTmp = fLSqr * Coordinate(kPpE, i2) - direction2 * projection;
      if (fTmp >= 0.0f) {
        if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i2]) {
          fT = fTmp / fLSqr;
          fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
          fTmp = Coordinate(kPpE, i2) - fT;
          fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                   Coordinate(rkDir, i1) * Coordinate(kPpE, i1) + Coordinate(rkDir, i2) * fTmp;
          fParam = -fDelta / fLSqr;
          rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                           Coordinate(kPpE, i1) * Coordinate(kPpE, i1) + fTmp * fTmp + fDelta * fParam;
          fLParam = fParam;
          Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
          Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
          Coordinate(rkPnt, i2) = fT - kBox.m_afExtent[i2];
        } else {
          fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
          fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                   Coordinate(rkDir, i1) * Coordinate(kPpE, i1) +
                   Coordinate(rkDir, i2) * Coordinate(rkPmE, i2);
          fParam = -fDelta / fLSqr;
          rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                           Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                           Coordinate(rkPmE, i2) * Coordinate(rkPmE, i2) + fDelta * fParam;
          fLParam = fParam;
          Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
          Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
          Coordinate(rkPnt, i2) = kBox.m_afExtent[i2];
        }
      } else {
        fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
        fDelta = projection + Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
        fParam = -fDelta / fLSqr;
        rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                         Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
        fLParam = fParam;
        Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
        Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
        Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
      }
    }
  }
}

// @f4-second-body 0x141bfd9e0
void Case0(const NiBox &box, int i, int j, int k, NiPoint3 &point, const NiPoint3 &direction,
                   float &parameter, float &distanceSquared) {
  float deltaI = Coordinate(point, i) - box.m_afExtent[i];
  float deltaJ = Coordinate(point, j) - box.m_afExtent[j];
  float crossI = Coordinate(direction, j) * deltaI;
  float crossJ = Coordinate(direction, i) * deltaJ;

  if (crossI >= crossJ) {
    Coordinate(point, i) = box.m_afExtent[i];
    float opposite = Coordinate(point, j) + box.m_afExtent[j];
    float residual = crossI - Coordinate(direction, i) * opposite;
    if (residual >= 0.0f) {
      float lengthSquared = Coordinate(direction, i) * Coordinate(direction, i);
      lengthSquared += Coordinate(direction, j) * Coordinate(direction, j);
      float inverse = 1.0f / lengthSquared;
      distanceSquared += residual * residual * inverse;
      Coordinate(point, j) = -box.m_afExtent[j];
      parameter = -(Coordinate(direction, i) * deltaI + Coordinate(direction, j) * opposite) * inverse;
    } else {
      float inverse = 1.0f / Coordinate(direction, i);
      Coordinate(point, j) -= crossI * inverse;
      parameter = -deltaI * inverse;
    }
  } else {
    Coordinate(point, j) = box.m_afExtent[j];
    float opposite = Coordinate(point, i) + box.m_afExtent[i];
    float residual = crossJ - Coordinate(direction, j) * opposite;
    if (residual >= 0.0f) {
      float lengthSquared = Coordinate(direction, i) * Coordinate(direction, i);
      lengthSquared += Coordinate(direction, j) * Coordinate(direction, j);
      float inverse = 1.0f / lengthSquared;
      distanceSquared += residual * residual * inverse;
      Coordinate(point, i) = -box.m_afExtent[i];
      parameter = -(Coordinate(direction, j) * deltaJ + Coordinate(direction, i) * opposite) * inverse;
    } else {
      float inverse = 1.0f / Coordinate(direction, j);
      Coordinate(point, i) -= crossJ * inverse;
      parameter = -deltaJ * inverse;
    }
  }
  if (Coordinate(point, k) < -box.m_afExtent[k]) {
    float delta = Coordinate(point, k) + box.m_afExtent[k];
    distanceSquared += delta * delta;
    Coordinate(point, k) = -box.m_afExtent[k];
  } else if (Coordinate(point, k) > box.m_afExtent[k]) {
    float delta = Coordinate(point, k) - box.m_afExtent[k];
    distanceSquared += delta * delta;
    Coordinate(point, k) = box.m_afExtent[k];
  }
}

// @f4-second-body 0x141bfdd70
void Case000(const NiBox &kBox, NiPoint3 &kPnt, float &fSqrDistance) {
  if (kPnt.x < -kBox.m_afExtent[0]) {
    float fDelta = kPnt.x + kBox.m_afExtent[0];
    fSqrDistance += fDelta * fDelta;
    kPnt.x = -kBox.m_afExtent[0];
  } else if (kPnt.x > kBox.m_afExtent[0]) {
    float fDelta = kPnt.x - kBox.m_afExtent[0];
    fSqrDistance += fDelta * fDelta;
    kPnt.x = kBox.m_afExtent[0];
  }
  if (kPnt.y < -kBox.m_afExtent[1]) {
    float fDelta = kPnt.y + kBox.m_afExtent[1];
    fSqrDistance += fDelta * fDelta;
    kPnt.y = -kBox.m_afExtent[1];
  } else if (kPnt.y > kBox.m_afExtent[1]) {
    float fDelta = kPnt.y - kBox.m_afExtent[1];
    fSqrDistance += fDelta * fDelta;
    kPnt.y = kBox.m_afExtent[1];
  }
  if (kPnt.z < -kBox.m_afExtent[2]) {
    float fDelta = kPnt.z + kBox.m_afExtent[2];
    fSqrDistance += fDelta * fDelta;
    kPnt.z = -kBox.m_afExtent[2];
  } else if (kPnt.z > kBox.m_afExtent[2]) {
    float fDelta = kPnt.z - kBox.m_afExtent[2];
    fSqrDistance += fDelta * fDelta;
    kPnt.z = kBox.m_afExtent[2];
  }
}
}   // namespace ns_NiSqrDistance_Compute_NiSegment_NiBox
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bfd160  gamebryo/corelibs/nicollision/NiDistSegBox.cpp:22
namespace ns_Face {
static inline float &Coordinate(NiPoint3 &point, int axis) { return reinterpret_cast<float *>(&point)[axis]; }

static inline float Coordinate(const NiPoint3 &point, int axis) { return (&point.x)[axis]; }


// src: PC_PDB_2019 0x141bfd160
void Face(const NiBox &kBox, int i0, int i1, int i2, NiPoint3 &rkPnt, const NiPoint3 &rkDir,
          const NiPoint3 &rkPmE, float &fLParam, float &rfSqrDistance) {
    NiPoint3 kPpE;
    float fLSqr, fInv, fTmp, fParam, fT, fDelta;

    Coordinate(kPpE, i1) = Coordinate(rkPnt, i1) + kBox.m_afExtent[i1];
    Coordinate(kPpE, i2) = Coordinate(rkPnt, i2) + kBox.m_afExtent[i2];
    const float cross1 = Coordinate(rkDir, i1) * Coordinate(rkPmE, i0);
    const float face1 = Coordinate(rkDir, i0) * Coordinate(kPpE, i1);
    if (face1 >= cross1) {
        if (Coordinate(rkDir, i0) * Coordinate(kPpE, i2) >= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0)) {
            Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
            fInv = 1.0f / Coordinate(rkDir, i0);
            Coordinate(rkPnt, i1) -= Coordinate(rkDir, i1) * Coordinate(rkPmE, i0) * fInv;
            Coordinate(rkPnt, i2) -= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0) * fInv;
            fLParam = -Coordinate(rkPmE, i0) * fInv;
        } else {
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
            fTmp = fLSqr * Coordinate(kPpE, i1) -
                   Coordinate(rkDir, i1) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                            Coordinate(rkDir, i2) * Coordinate(kPpE, i2));
            if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i1]) {
                fT = fTmp / fLSqr;
                fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                fTmp = Coordinate(kPpE, i1) - fT;
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * fTmp +
                         Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) + fTmp * fTmp +
                                 Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = fT - kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
            } else {
                fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(rkDir, i1) * Coordinate(rkPmE, i1) +
                         Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(rkPmE, i1) * Coordinate(rkPmE, i1) +
                                 Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
            }
        }
    } else {
        if (Coordinate(rkDir, i0) * Coordinate(kPpE, i2) >= Coordinate(rkDir, i2) * Coordinate(rkPmE, i0)) {
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
            fTmp = fLSqr * Coordinate(kPpE, i2) -
                   Coordinate(rkDir, i2) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                            Coordinate(rkDir, i1) * Coordinate(kPpE, i1));
            if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i2]) {
                fT = fTmp / fLSqr;
                fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                fTmp = Coordinate(kPpE, i2) - fT;
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(rkDir, i1) * Coordinate(kPpE, i1) + Coordinate(rkDir, i2) * fTmp;
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(kPpE, i1) * Coordinate(kPpE, i1) + fTmp * fTmp + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = fT - kBox.m_afExtent[i2];
            } else {
                fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                         Coordinate(rkDir, i1) * Coordinate(kPpE, i1) +
                         Coordinate(rkDir, i2) * Coordinate(rkPmE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                                 Coordinate(rkPmE, i2) * Coordinate(rkPmE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = kBox.m_afExtent[i2];
            }
        } else {
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
            fTmp = fLSqr * Coordinate(kPpE, i1) -
                   Coordinate(rkDir, i1) * (Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                                            Coordinate(rkDir, i2) * Coordinate(kPpE, i2));
            if (fTmp >= 0.0f) {
                if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i1]) {
                    fT = fTmp / fLSqr;
                    fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                    fTmp = Coordinate(kPpE, i1) - fT;
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * fTmp +
                             Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) + fTmp * fTmp +
                                     Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = fT - kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
                } else {
                    fLSqr += Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                             Coordinate(rkDir, i1) * Coordinate(rkPmE, i1) +
                             Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                     Coordinate(rkPmE, i1) * Coordinate(rkPmE, i1) +
                                     Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
                }
                return;
            }
            fLSqr = Coordinate(rkDir, i0) * Coordinate(rkDir, i0) + Coordinate(rkDir, i1) * Coordinate(rkDir, i1);
            const float &direction2 = Coordinate(rkDir, i2);
            const float projection =
                Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) + Coordinate(rkDir, i1) * Coordinate(kPpE, i1);
            fTmp = fLSqr * Coordinate(kPpE, i2) - direction2 * projection;
            if (fTmp >= 0.0f) {
                if (fTmp <= 2.0f * fLSqr * kBox.m_afExtent[i2]) {
                    fT = fTmp / fLSqr;
                    fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                    fTmp = Coordinate(kPpE, i2) - fT;
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                             Coordinate(rkDir, i1) * Coordinate(kPpE, i1) + Coordinate(rkDir, i2) * fTmp;
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                     Coordinate(kPpE, i1) * Coordinate(kPpE, i1) + fTmp * fTmp + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = fT - kBox.m_afExtent[i2];
                } else {
                    fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                    fDelta = Coordinate(rkDir, i0) * Coordinate(rkPmE, i0) +
                             Coordinate(rkDir, i1) * Coordinate(kPpE, i1) +
                             Coordinate(rkDir, i2) * Coordinate(rkPmE, i2);
                    fParam = -fDelta / fLSqr;
                    rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                     Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                                     Coordinate(rkPmE, i2) * Coordinate(rkPmE, i2) + fDelta * fParam;
                    fLParam = fParam;
                    Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                    Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                    Coordinate(rkPnt, i2) = kBox.m_afExtent[i2];
                }
            } else {
                fLSqr += Coordinate(rkDir, i2) * Coordinate(rkDir, i2);
                fDelta = projection + Coordinate(rkDir, i2) * Coordinate(kPpE, i2);
                fParam = -fDelta / fLSqr;
                rfSqrDistance += Coordinate(rkPmE, i0) * Coordinate(rkPmE, i0) +
                                 Coordinate(kPpE, i1) * Coordinate(kPpE, i1) +
                                 Coordinate(kPpE, i2) * Coordinate(kPpE, i2) + fDelta * fParam;
                fLParam = fParam;
                Coordinate(rkPnt, i0) = kBox.m_afExtent[i0];
                Coordinate(rkPnt, i1) = -kBox.m_afExtent[i1];
                Coordinate(rkPnt, i2) = -kBox.m_afExtent[i2];
            }
        }
    }
}
}   // namespace ns_Face

// @f4 0x141bfd9e0  gamebryo/corelibs/nicollision/NiDistSegBox.cpp:259
namespace ns_Case0 {
struct NiBox {
    float center[3];
    float axis[3][3];
    float extent[3];
};

void Case0(const NiBox &kBox, int i0, int i1, int i2, float rkPnt[3], const float rkDir[3],
                   float &fLParam, float &rfSqrDistance) {
    float deltaI = rkPnt[i0] - kBox.extent[i0];
    float deltaJ = rkPnt[i1] - kBox.extent[i1];
    float crossI = rkDir[i1] * deltaI;
    float crossJ = rkDir[i0] * deltaJ;

    if (crossI >= crossJ) {
        rkPnt[i0] = kBox.extent[i0];
        float opposite = rkPnt[i1] + kBox.extent[i1];
        float residual = crossI - rkDir[i0] * opposite;
        if (residual >= 0.0f) {
            float lengthSquared = rkDir[i0] * rkDir[i0];
            lengthSquared += rkDir[i1] * rkDir[i1];
            float inverse = 1.0f / lengthSquared;
            rfSqrDistance += residual * residual * inverse;
            rkPnt[i1] = -kBox.extent[i1];
            fLParam = -(rkDir[i0] * deltaI + rkDir[i1] * opposite) * inverse;
        } else {
            float inverse = 1.0f / rkDir[i0];
            rkPnt[i1] -= crossI * inverse;
            fLParam = -deltaI * inverse;
        }
    } else {
        rkPnt[i1] = kBox.extent[i1];
        float opposite = rkPnt[i0] + kBox.extent[i0];
        float residual = crossJ - rkDir[i1] * opposite;
        if (residual >= 0.0f) {
            float lengthSquared = rkDir[i0] * rkDir[i0];
            lengthSquared += rkDir[i1] * rkDir[i1];
            float inverse = 1.0f / lengthSquared;
            rfSqrDistance += residual * residual * inverse;
            rkPnt[i0] = -kBox.extent[i0];
            fLParam = -(rkDir[i1] * deltaJ + rkDir[i0] * opposite) * inverse;
        } else {
            float inverse = 1.0f / rkDir[i1];
            rkPnt[i0] -= crossJ * inverse;
            fLParam = -deltaJ * inverse;
        }
    }
    if (rkPnt[i2] < -kBox.extent[i2]) {
        float delta = rkPnt[i2] + kBox.extent[i2];
        rfSqrDistance += delta * delta;
        rkPnt[i2] = -kBox.extent[i2];
    } else if (rkPnt[i2] > kBox.extent[i2]) {
        float delta = rkPnt[i2] - kBox.extent[i2];
        rfSqrDistance += delta * delta;
        rkPnt[i2] = kBox.extent[i2];
    }
}
}   // namespace ns_Case0

// @f4 0x141bfdc60  gamebryo/corelibs/nicollision/NiDistSegBox.cpp:326
// Case00: projects a point onto face `axis` of an axis-aligned box (half extents at +0x30), returning the ray
// parameter for that axis, then clamps the two other axes into the box and adds the squared clamp distance.

struct BoxShape {
    uint8_t pad00[0x30];
    float halfExtents[3];

    void Case00(int axis, int axisB, int axisC, float* point, const float* direction, float* t,
                       float* distSq);
};

// Clamps one coordinate into [-extent, extent], accumulating the squared distance moved.
static inline void ClampAxis(const BoxShape* box, int axis, float* point, float* distSq)
{
    float extent = box->halfExtents[axis];
    float value = point[axis];
    if (value < -extent) {
        float d = value + extent;
        *distSq += d * d;
        point[axis] = -box->halfExtents[axis];
    } else if (value > extent) {
        float d = value - extent;
        *distSq += d * d;
        point[axis] = box->halfExtents[axis];
    }
}

void BoxShape::Case00(int axis, int axisB, int axisC, float* point, const float* direction, float* t,
                             float* distSq)
{
    *t = (halfExtents[axis] - point[axis]) / direction[axis];
    point[axis] = halfExtents[axis];
    ClampAxis(this, axisB, point, distSq);
    ClampAxis(this, axisC, point, distSq);
}
