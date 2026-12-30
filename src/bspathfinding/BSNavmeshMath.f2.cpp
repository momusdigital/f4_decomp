// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/BSNavmeshMath.h"

// @f4 0x1424c5a50  bspathfinding/BSNavmeshMath.cpp:83
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS


static inline void CopyPoint(NiPoint3 &dest, const NiPoint3 &src) {
  dest.x = src.x;
  dest.y = src.y;
  dest.z = src.z;
}

// src: PC_PDB_2019 0x1424c5a50
bool BSNavmeshMath::TriTriIntersectionLine(const NiPoint3 &aV0, const NiPoint3 &aV1, const NiPoint3 &aV2,
                                           const NiPoint3 &aU0, const NiPoint3 &aU1, const NiPoint3 &aU2,
                                           NiPoint3 &aIsect0a, NiPoint3 &aIsect0b) {
  // The vertex copies go out of scope before the endpoints are sorted.
  NiPoint3 U0;
  NiPoint3 U1;
  NiPoint3 U2;
  float du0;
  float du1;
  float du2;
  float du0du1;
  float du0du2;
  float a;
  float b;
  float c;
  float max;
  int index;
  float sect1[2];
  NiPoint3 intersectionA2;
  NiPoint3 intersectionA1;
  {
    NiPoint3 V0;
    CopyPoint(V0, aV0);
    NiPoint3 V1;
    CopyPoint(V1, aV1);
    NiPoint3 V2;
    CopyPoint(V2, aV2);
    U0.x = aU0.x;
    U0.y = aU0.y;
    U0.z = aU0.z;
    U1.x = aU1.x;
    U1.y = aU1.y;
    U1.z = aU1.z;
    U2.x = aU2.x;
    U2.y = aU2.y;
    U2.z = aU2.z;

    // Project the U vertices onto the normal of triangle V.
    const float v0y = V0.y;
    NiPoint3 E1;
    NiPoint3 E2;
    E1.x = V1.x - V0.x;
    E1.y = V1.y - v0y;
    E1.z = V1.z - V0.z;
    E2.x = V2.x - V0.x;
    E2.y = V2.y - v0y;
    E2.z = V2.z - V0.z;
    NiPoint3 N1;
    N1.x = E1.y * E2.z - E1.z * E2.y;
    N1.y = E1.z * E2.x - E1.x * E2.z;
    N1.z = E1.x * E2.y - E1.y * E2.x;
    float fLength = sqrtf(N1.x * N1.x + N1.y * N1.y + N1.z * N1.z);
    if (fLength == 0.0f)
      return false;
    float fRecip = 1.0f / fLength;
    N1.x *= fRecip;
    N1.y *= fRecip;
    N1.z *= fRecip;
    float d1 = -(N1.x * V0.x + N1.y * V0.y + N1.z * V0.z);

    du0 = N1.x * U0.x + N1.y * U0.y + N1.z * U0.z + d1;
    du1 = N1.x * U1.x + N1.y * U1.y + N1.z * U1.z + d1;
    du2 = N1.x * U2.x + N1.y * U2.y + N1.z * U2.z + d1;
    if (fabsf(du0) < 0.0001f)
      du0 = 0.0f;
    if (fabsf(du1) < 0.0001f)
      du1 = 0.0f;
    if (fabsf(du2) < 0.0001f)
      du2 = 0.0f;
    du0du1 = du0 * du1;
    du0du2 = du0 * du2;
    if (du0du1 > 0.0f && du0du2 > 0.0f)
      return false;

    // Repeat with the triangles exchanged.
    E1.x = U1.x - U0.x;
    E1.y = U1.y - U0.y;
    E1.z = U1.z - U0.z;
    E2.x = U2.x - U0.x;
    E2.y = U2.y - U0.y;
    E2.z = U2.z - U0.z;
    NiPoint3 N2;
    N2.x = E1.y * E2.z - E1.z * E2.y;
    N2.y = E1.z * E2.x - E1.x * E2.z;
    N2.z = E1.x * E2.y - E1.y * E2.x;
    fLength = sqrtf(N2.x * N2.x + N2.y * N2.y + N2.z * N2.z);
    if (fLength == 0.0f)
      return false;
    fRecip = 1.0f / fLength;
    N2.x *= fRecip;
    N2.y *= fRecip;
    N2.z *= fRecip;
    float d2 = -(N2.x * U0.x + N2.y * U0.y + N2.z * U0.z);

    float dv0 = N2.x * V0.x + N2.y * V0.y + N2.z * V0.z + d2;
    float dv1 = N2.x * V1.x + N2.y * V1.y + N2.z * V1.z + d2;
    float dv2 = N2.x * V2.x + N2.y * V2.y + N2.z * V2.z + d2;
    if (fabsf(dv0) < 0.0001f)
      dv0 = 0.0f;
    if (fabsf(dv1) < 0.0001f)
      dv1 = 0.0f;
    if (fabsf(dv2) < 0.0001f)
      dv2 = 0.0f;
    float dv0dv1 = dv0 * dv1;
    float dv0dv2 = dv0 * dv2;
    if (dv0dv1 > 0.0f && dv0dv2 > 0.0f)
      return false;

    // Coplanar triangles have no single intersection line.
    if (du0du1 == 0.0f && du0du2 == 0.0f && dv0dv1 == 0.0f && dv0dv2 == 0.0f)
      return false;

    // Project each interval onto the dominant axis of the intersection line.
    NiPoint3 D;
    D.x = N1.y * N2.z - N1.z * N2.y;
    D.y = N1.z * N2.x - N1.x * N2.z;
    D.z = N1.x * N2.y - N1.y * N2.x;
    a = fabsf(D.x);
    b = fabsf(D.y);
    c = fabsf(D.z);
    max = a;
    index = 0;
    if (b > max) {
      max = b;
      index = 1;
    }
    if (c > max)
      index = 2;

    if (ComputeIntervalIntersectionLine(&V0.x, &V1.x, &V2.x, (&aV0.x)[index], (&aV1.x)[index], (&aV2.x)[index], dv0,
                                        dv1, dv2, dv0dv1, dv0dv2, &sect1[0], &sect1[1], &intersectionA1.x,
                                        &intersectionA2.x))
      return false;
  }
  {
    float sect2[2];
    NiPoint3 intersectionB2;
    NiPoint3 intersectionB1;
    ComputeIntervalIntersectionLine(&U0.x, &U1.x, &U2.x, (&aU0.x)[index], (&aU1.x)[index], (&aU2.x)[index], du0, du1,
                                    du2, du0du1, du0du2, &sect2[0], &sect2[1], &intersectionB1.x, &intersectionB2.x);

    int smallest1;
    if (sect1[0] > sect1[1]) {
      float t = sect1[0];
      sect1[0] = sect1[1];
      sect1[1] = t;
      smallest1 = 1;
    } else {
      smallest1 = 0;
    }
    int smallest2;
    if (sect2[0] > sect2[1]) {
      float t = sect2[0];
      sect2[0] = sect2[1];
      sect2[1] = t;
      smallest2 = 1;
    } else {
      smallest2 = 0;
    }

    if (sect1[1] < sect2[0] || sect2[1] < sect1[0])
      return false;
    if (sect1[0] == sect1[1]) {
      if (intersectionA1.x == intersectionA2.x &&
          intersectionA1.y == intersectionA2.y &&
          intersectionA1.z == intersectionA2.z)
        return false;
    }
    if (sect2[0] == sect2[1]) {
      if (intersectionB1.x == intersectionB2.x &&
          intersectionB1.y == intersectionB2.y &&
          intersectionB1.z == intersectionB2.z)
        return false;
    }

    NiPoint3 AA0;
    NiPoint3 AA1;
    if (smallest1 != 0) {
      CopyPoint(AA0, intersectionA2);
      CopyPoint(AA1, intersectionA1);
    } else {
      CopyPoint(AA0, intersectionA1);
      CopyPoint(AA1, intersectionA2);
    }
    NiPoint3 BB0;
    NiPoint3 BB1;
    if (smallest2 != 0) {
      CopyPoint(BB0, intersectionB2);
      CopyPoint(BB1, intersectionB1);
    } else {
      CopyPoint(BB0, intersectionB1);
      CopyPoint(BB1, intersectionB2);
    }

    if (sect2[0] < sect1[0]) {
      CopyPoint(aIsect0a, AA0);
      if (sect2[1] < sect1[1])
        CopyPoint(aIsect0b, BB1);
      else
        CopyPoint(aIsect0b, AA1);
      return true;
    }
    if (sect2[0] > sect1[0]) {
      CopyPoint(aIsect0a, BB0);
      if (sect1[1] < sect2[1])
        CopyPoint(aIsect0b, AA1);
      else
        CopyPoint(aIsect0b, BB1);
      return true;
    }
    if (sect2[1] < sect1[1]) {
      CopyPoint(aIsect0a, BB0);
      CopyPoint(aIsect0b, BB1);
      return true;
    }
    if (sect2[1] > sect1[1]) {
      CopyPoint(aIsect0a, AA0);
      CopyPoint(aIsect0b, AA1);
      return true;
    }

    // The intervals coincide. Break ties along the other two axes.
    bool bFoundA = false;
    bool bFoundB = false;
    if (AA0 == BB0) {
      aIsect0a = AA0;
      bFoundA = true;
    }
    if (AA1 == BB1) {
      aIsect0b = AA1;
      bFoundB = true;
    }
    if (bFoundA && bFoundB)
      return true;

    int i1;
    int i2 = 0;
    switch (index) {
    case 0:
      if (b < c) {
        i1 = 2;
        i2 = 1;
      } else {
        i1 = 1;
        i2 = 2;
      }
      break;
    case 1:
      if (a < c) {
        i1 = 2;
        i2 = 0;
      } else {
        i1 = 0;
        i2 = 2;
      }
      break;
    case 2:
      if (a < b) {
        i1 = 1;
        i2 = 0;
      } else {
        i1 = 0;
        i2 = 1;
      }
      break;
    default:
      i1 = 0;
      break;
    }

    float fAA0 = (&AA0.x)[i1];
    float fAA1 = (&AA1.x)[i1];
    float fBB0 = (&BB0.x)[i1];
    float fBB1 = (&BB1.x)[i1];
    if (!bFoundA) {
      if (fBB0 < fAA0)
        aIsect0a = AA0;
      else if (fBB0 > fAA0)
        aIsect0a = BB0;
      else if ((&BB0.x)[i2] < (&AA0.x)[i2])
        aIsect0a = AA0;
      else
        aIsect0a = BB0;
    }
    if (!bFoundB) {
      if (fAA1 < fBB1)
        aIsect0b = AA1;
      else if (fAA1 > fBB1)
        aIsect0b = BB1;
      else if ((&AA1.x)[i2] < (&BB1.x)[i2])
        aIsect0b = AA1;
      else
        aIsect0b = BB1;
    }
    return true;
  }
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
