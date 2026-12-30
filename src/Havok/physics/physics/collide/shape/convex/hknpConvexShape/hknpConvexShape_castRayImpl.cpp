#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
// Q14: Use the current vector interface for the inline ray tests.
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConvexShape
#define g_vectorfConstants g_vectorfConstants_2
#define g_intVectorConstants g_intVectorConstants_2
#include "hkcdRay.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/hkGeometry.h"

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream__m_instance;
extern const char str_Et[];
extern const float real_7f7fffee;

class hkMonitorStream {
public:
  // Q14: Retain the inline timer accessors and padded stream pointers.
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    hkUint32 m_time0, m_time1;
    __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
  };
  hkPadSpu<char *> m_start;
  hkPadSpu<char *> m_end;
  hkPadSpu<char *> m_capacity;
  hkPadSpu<char *> m_capacityMinus16;
  hkBool m_isBufferAllocatedOnTheHeap;
  static hkMonitorStream &getInstance() {
    return *hkMonitorStream__m_instance.getData();
  }
  __forceinline char *getEnd() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() {
    return getEnd() < getCapacityMinus16();
  }
  __forceinline void setEnd(char *ptr) { m_end = ptr; }
};

struct hkcdRayQueryFlags {
  enum Enum {
    NO_FLAGS = 0,
    DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
    DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
    ENABLE_INSIDE_HITS = 1 << 2,
    ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 1 << 3
  };
  static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag,
                                      hkVector4fComparison &out) {
    out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) &
                                          hkVector4ComparisonMask::MASK_XYZW));
  }
};

struct hkcdRayCastResult {
  enum Enum {
    NO_HIT = 0,
    BACK_FACE_HIT = 1 << 0,
    FRONT_FACE_HIT = 1 << 1,
    INSIDE_HIT = 1 << 2
  };
  __forceinline hkcdRayCastResult() {}
  __forceinline hkcdRayCastResult(Enum e) { m_value = (hkUint32)e; }
  explicit __forceinline hkcdRayCastResult(int i) { m_value = (hkUint32)i; }
  __forceinline hkBool32 isHit() const { return m_value; }
  hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType {
  HK_CD_RAY_CAPSULE_NONE = 0,
  HK_CD_RAY_CAPSULE_CAP0,
  HK_CD_RAY_CAPSULE_CAP1,
  HK_CD_RAY_CAPSULE_BODY
};

class hkcdVertex : public hkVector4f {};

namespace hkcdGsk {
struct LinearCastInput {
  __forceinline LinearCastInput(hkReal convexRadiusA, hkReal convexRadiusB,
                                hkReal eps = 0.001f) {
    const hkReal radiusAB = convexRadiusA + convexRadiusB;
    const hkReal tol = radiusAB + eps;
    const hkReal tol2 = tol * tol;
    m_data.set(radiusAB, tol2, 0.0f);
  }
  hkVector4f m_from;
  hkVector4f m_direction;
  hkTransformf m_aTb;
  hkVector4f m_data;
};
struct RayCastInput : public LinearCastInput {
  __forceinline RayCastInput(hkReal convexRadiusA, hkReal eps = 0.001f)
      : LinearCastInput(convexRadiusA, 0.0f, eps) {
    m_aTb.setIdentity();
  }
};
struct RayCastOutput {
  hkVector4f m_normalOut;
  hkSimdFloat32 m_fractionInOut;
};
bool rayCast(const hkcdVertex *verts, int numVerts, const RayCastInput &input,
             RayCastOutput &output);
} // namespace hkcdGsk

namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &ray, const hkVector4f &vA, const hkVector4f &vB,
    const hkVector4f &vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags,
    hkSimdFloat32 &fractionInOut, hkVector4f &nonUnitNormalOut);
}

// The shared hkcdRay header declares only fields. These free functions
// implement the SDK accessors.
static __forceinline const hkVector4f &getDirection(const hkcdRay &ray) {
  return ray.m_direction;
}
static __forceinline hkSimdFloat32 getFraction(const hkcdRay &ray) {
  return ray.m_direction.getComponent<3>();
}

// Q14: Keep the optional projection output of the general segment test.
static __forceinline hkSimdFloat32
hkcdPointSegmentDistanceSquared(const hkVector4f &point,
                                const hkVector4f &lineStart,
                                const hkVector4f &lineEnd,
                                hkVector4f *__restrict projectionOut = 0) {
  hkVector4f delta;
  delta.setSub(lineStart, lineEnd);
  hkVector4f origin;
  origin.setSub(lineStart, point);
  // Q14: Bind the unclamped line parameter by reference before clipping it.
  const hkSimdFloat32 &lineFraction =
      delta.dot<3>(origin) / delta.lengthSquared<3>();
  hkSimdFloat32 fraction;
  fraction.setClampedZeroOne(lineFraction);
  hkVector4f projection;
  projection.setSubMul(origin, delta, fraction);
  if (projectionOut) {
    hkVector4f projectionOnLine;
    projectionOnLine.setAdd(point, projection);
    projectionOut->setXYZ_W(projectionOnLine, fraction);
  }
  // Q14: Return the squared distance directly after the optional output.
  return projection.lengthSquared<3>();
}

static __forceinline hkBool32
hkcdClosestPointLineLine(const hkVector4f &A, const hkVector4f &dA,
                         const hkVector4f &B, const hkVector4f &dB,
                         hkSimdFloat32 &t, hkSimdFloat32 &u) {
  hkVector4f d12;
  d12.setSub(B, A);
  hkSimdFloat32 R = dA.dot<3>(dB);
  hkSimdFloat32 S1 = dA.dot<3>(d12);
  hkSimdFloat32 S2 = dB.dot<3>(d12);
  hkSimdFloat32 D1 = dA.dot<3>(dA);
  hkSimdFloat32 D2 = dB.dot<3>(dB);
  hkSimdFloat32 numer = (S1 * D2 - S2 * R);
  hkSimdFloat32 denom = D1 * D2 - R * R;
  hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() *
                            hkSimdFloat32::getConstant<HK_QUADREAL_8>();
  hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
  hkVector4fComparison mask = denom.greater(epsilon);
  t.setDiv(numer, denom);
  t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  u = (t * R - S2) / D2;
  return mask.anyIsSet();
}

static __forceinline hkcdRayCastResult
hkcdRayCastSphere(const hkcdRay &ray, const hkVector4f &spherePosAndRadius,
                  hkSimdFloat32 *__restrict hitFractionInOut,
                  hkVector4f *__restrict normalOut,
                  hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags) {
  hkVector4fComparison insideHits;
  hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS,
                               insideHits);
  const hkVector4f dir = getDirection(ray);
  hkVector4f rayToSphere;
  rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
  hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);
  // Q14: Bind the squared direction length by reference for the sphere test.
  const hkSimdFloat32 &a = dir.lengthSquared<3>();
  hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
  hkSimdFloat32 r2;
  r2.setMul(r, r);
  hkSimdFloat32 projFrac;
  projFrac.setDiv<HK_ACC_MID, HK_DIV_SET_MAX>(offset, a);
  hkVector4f projectedVector;
  projectedVector.setMul(dir, projFrac);
  hkVector4f cr;
  cr.setAdd(projectedVector, rayToSphere);
  hkSimdFloat32 c;
  c.setSub(cr.lengthSquared<3>(), r2);
  // Q14: Bind the discriminant by reference for the two inlined sphere tests.
  const hkSimdFloat32 &d = -a * c;
  if (d.isLessZero()) {
    return hkcdRayCastResult::NO_HIT;
  }
  // Q14: Expand the SDK square root using its reciprocal estimate and
  // Newton refinement, then mask nonpositive inputs.
  const hkSingleFloat32 e = _mm_rsqrt_ps(d.m_real);
  const hkSimdFloat32 he = hkSimdFloat32::convert(
      _mm_mul_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf), e));
  const hkSimdFloat32 ree =
      hkSimdFloat32::convert(_mm_mul_ps(_mm_mul_ps(d.m_real, e), e));
  const hkSimdFloat32 three = hkSimdFloat32::convert(
      *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatThree));
  const hkSimdFloat32 inv = he * (three - ree);
  hkSimdFloat32 dsqrt = d * inv;
  dsqrt.zeroIfTrue(d.lessEqualZero());
  hkSimdFloat32 t0 = -dsqrt + offset;
  hkSimdFloat32 t1 = dsqrt + offset;
  hkVector4fComparison isInside = t0.lessZero();
  hkVector4fComparison isInsideHit;
  isInsideHit.setAnd(isInside, insideHits);
  hkSimdFloat32 t;
  t.setSelect(isInsideHit, t1, t0);
  hkSimdFloat32 hitFraction = *hitFractionInOut;
  if (t.isLessZero() | t.isGreaterEqual(a * hitFraction)) {
    return hkcdRayCastResult::NO_HIT;
  }
  t.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(t, a);
  hkVector4f hitPoint;
  hitPoint.setAddMul(ray.m_origin, getDirection(ray), t);
  hkVector4f n;
  n.setSub(hitPoint, spherePosAndRadius);
  n.normalize<3>();
  *hitFractionInOut = t;
  *normalOut = n;
  int isInsideHitMask = isInsideHit.getMask();
  return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT |
                           (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkcdRayCastResult
hkcdRayCastCapsule(const hkcdRay &rayIn, const hkVector4f &vertex0,
                   const hkVector4f &vertex1, const hkSimdFloat32 &radius,
                   hkSimdFloat32 *__restrict fractionInOut,
                   hkVector4f *__restrict normalOut,
                   hkcdRayCastCapsuleHitType *__restrict hitTypeOut,
                   hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags) {
  hkVector4fComparison insideHits;
  hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS,
                               insideHits);
  hkcdRay ray = rayIn;
  const hkVector4f &dA = getDirection(ray);
  if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    return hkcdRayCastResult::NO_HIT;
  }
  hkVector4f dB;
  dB.setSub(vertex1, vertex0);
  hkSimdFloat32 radiusSq = radius * radius;
  hkSimdFloat32 fraction;
  // Q14: Copy the SIMD field directly so the cap test loads the limit first.
  fraction.m_real = fractionInOut->m_real;
  hkVector4fComparison isInverseRay;
  isInverseRay.set<hkVector4ComparisonMask::MASK_NONE>();
  hkSimdFloat32 invScale = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  hkVector4fComparison isInsideComparison;
  hkcdRayCastResult success = hkcdRayCastResult::FRONT_FACE_HIT;
  {
    hkSimdFloat32 sToCylDistSq =
        hkcdPointSegmentDistanceSquared(ray.m_origin, vertex0, vertex1);
    isInsideComparison = sToCylDistSq.less(radiusSq);
    if (isInsideComparison.allAreSet()) {
      success = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT |
                                  hkcdRayCastResult::INSIDE_HIT);
      if (!insideHits.allAreSet()) {
        return hkcdRayCastResult::NO_HIT;
      } else {
        hkVector4f endPoint;
        endPoint.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
        hkSimdFloat32 sToCylDistSq2 =
            hkcdPointSegmentDistanceSquared(endPoint, vertex0, vertex1);
        isInverseRay.set<hkVector4ComparisonMask::MASK_XYZW>();
        hkSimdFloat32 inRaySize = getDirection(ray).length<3>();
        hkSimdFloat32 invRayMaxSize =
            dB.length<3>() +
            hkSimdFloat32::getConstant<HK_QUADREAL_4>() * radius;
        hkSimdFloat32 invRaySize;
        invRaySize.setMin(invRayMaxSize, inRaySize * (*fractionInOut));
        invScale.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(invRaySize, inRaySize);
        ray.m_direction.setMul(rayIn.m_direction, invScale);
        ray.m_direction.setNeg<3>(ray.m_direction);
        ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
        fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        if (sToCylDistSq2 < radiusSq) {
          return hkcdRayCastResult::NO_HIT;
        }
      }
    }
  }
  hkSimdFloat32 infInfDistSquared;
  hkSimdFloat32 t, u;
  {
    // The SDK also returns a validity mask. This test uses its two parameters.
    hkcdClosestPointLineLine(ray.m_origin, dA, vertex0, dB, t, u);
    hkVector4f p, q;
    p.setAddMul(ray.m_origin, dA, t);
    q.setAddMul(vertex0, dB, u);
    hkVector4f diff;
    diff.setSub(p, q);
    infInfDistSquared = diff.lengthSquared<3>();
    if (infInfDistSquared > (radius * radius)) {
      return hkcdRayCastResult::NO_HIT;
    }
  }
  hkSimdFloat32 axisLength;
  hkVector4f axis;
  hkSimdFloat32 ipT;
  {
    axis = dB;
    {
      hkSimdFloat32 axisLengthSqrd = axis.lengthSquared<3>();
      hkVector4fComparison mask = axisLengthSqrd.greater(
          hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
      axisLength = axis.normalizeWithLength<3, HK_ACC_MID, HK_SQRT_IGNORE>();
      axisLength.zeroIfFalse(mask);
      axis.zeroIfFalse(mask);
    }
    hkSimdFloat32 component = dA.dot<3>(axis);
    hkVector4f flatDir;
    flatDir.setAddMul(dA, axis, -component);
    hkSimdFloat32 flatDirLengthSquared3 = flatDir.lengthSquared<3>();
    hkVector4fComparison mask = flatDirLengthSquared3.equalZero();
    hkSimdFloat32 d =
        (radius * radius - infInfDistSquared) / flatDirLengthSquared3;
    ipT.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(),
                  t - d.sqrt());
  }
  if (ipT >= fraction) {
    return hkcdRayCastResult::NO_HIT;
  }
  hkSimdFloat32 ptHeight;
  hkSimdFloat32 pointAProj = vertex0.dot<3>(axis);
  hkVector4f intersectPt;
  intersectPt.setAddMul(ray.m_origin, getDirection(ray), ipT);
  hkSimdFloat32 ptProj = intersectPt.dot<3>(axis);
  ptHeight = ptProj - pointAProj;
  if (ipT.isGreaterEqualZero()) {
    if (ptHeight.isGreaterZero() && ptHeight.isLess(axisLength)) {
      hkVector4f projPtOnAxis;
      projPtOnAxis.setInterpolate(vertex0, vertex1, ptHeight / axisLength);
      hkVector4f normal;
      normal.setSub(intersectPt, projPtOnAxis);
      normal.normalize<3>();
      *normalOut = normal;
      hkSimdFloat32 invIpT;
      invIpT.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), ipT);
      invIpT.setMul(invIpT, invScale);
      fractionInOut->setSelect(isInverseRay, invIpT, ipT);
      *hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
      return success;
    }
  }
  {
    hkSimdFloat32 fromLocalProj = ray.m_origin.dot<3>(axis);
    hkSimdFloat32 projParam = fromLocalProj - pointAProj;
    hkVector4f fromPtProjAxis;
    fromPtProjAxis.setInterpolate(vertex0, vertex1, projParam / axisLength);
    hkVector4f axisToRayStart;
    axisToRayStart.setSub(ray.m_origin, fromPtProjAxis);
    if (ipT.isLessZero() &&
        axisToRayStart.lengthSquared<3>().isGreater(radius * radius)) {
      return hkcdRayCastResult::NO_HIT;
    }
    hkVector4f capEnd;
    hkVector4fComparison mask = ptHeight.lessEqualZero();
    capEnd.setSelect(mask, vertex0, vertex1);
    capEnd.setW(radius);
    if (hkcdRayCastSphere(ray, capEnd, &fraction, normalOut,
                          hkcdRayQueryFlags::NO_FLAGS)
            .isHit()) {
      hkSimdFloat32 invFraction;
      invFraction.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction);
      invFraction.setMul(invFraction, invScale);
      fractionInOut->setSelect(isInverseRay, invFraction, fraction);
      *hitTypeOut =
          mask.anyIsSet() ? HK_CD_RAY_CAPSULE_CAP0 : HK_CD_RAY_CAPSULE_CAP1;
      return success;
    }
    return hkcdRayCastResult::NO_HIT;
  }
}

static __forceinline hkcdRayCastResult
hkcdRayCastConvex(const hkcdRay &ray, const hkVector4f *__restrict planeEquations,
                  int numPlaneEquations, const hkSimdFloat32 &shiftPlanes,
                  hkSimdFloat32 *__restrict fractionInOut,
                  hkVector4f *__restrict normalOut,
                  hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags) {
  hkVector4fComparison insideHits;
  hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS,
                               insideHits);
  hkIntVector bestNrm0;
  bestNrm0.setZero();
  hkIntVector bestNrm1;
  bestNrm1.setZero();
  hkVector4f vLambda0;
  vLambda0.setConstant<HK_QUADREAL_MINUS1>();
  hkVector4f vLambda1;
  vLambda1.setConstant<HK_QUADREAL_2>();
  hkVector4f vFrom, vTo;
  {
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    vFrom.setXYZ_W(ray.m_origin, one);
    vTo.setAddMul(ray.m_origin, getDirection(ray), *fractionInOut);
    vTo.setXYZ_W(vTo, one);
  }
  hkIntVector crtIdx;
  hkVector4f planes0, planes1, planes2, planes3;
  {
    int n = numPlaneEquations - 4;
    crtIdx.set(n, n + 1, n + 2, n + 3);
    planes0 = planeEquations[n + 0];
    planes1 = planeEquations[n + 1];
    planes2 = planeEquations[n + 2];
    planes3 = planeEquations[n + 3];
  }
  hkIntVector nextIdx = hkIntVector::getConstant<HK_QUADINT_0123>();
  const int numPlanesMinus4 = numPlaneEquations - 4;
  int batchIndex = 0;
  while (true) {
    hkVector4f dStart, dEnd;
    hkVector4Util::dot4_1vs4(vFrom, planes0, planes1, planes2, planes3, dStart);
    hkVector4Util::dot4_1vs4(vTo, planes0, planes1, planes2, planes3, dEnd);
    hkVector4f shift;
    shift.setAll(shiftPlanes);
    dStart.sub(shift);
    dEnd.sub(shift);
    hkVector4f vLambda;
    vLambda.setSub(dStart, dEnd);
    vLambda.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(dStart, vLambda);
    hkVector4fComparison ds_ge_0 = dStart.greaterEqualZero();
    hkVector4fComparison de_ge_0 = dEnd.greaterEqualZero();
    {
      hkVector4fComparison notColliding;
      notColliding.setAnd(ds_ge_0, de_ge_0);
      if (notColliding.anyIsSet()) {
        return hkcdRayCastResult::NO_HIT;
      }
    }
    {
      hkVector4fComparison cmp;
      cmp.setAnd(ds_ge_0, vLambda0.less(vLambda));
      cmp.setAndNot(cmp, de_ge_0);
      vLambda0.setSelect(cmp, vLambda, vLambda0);
      bestNrm0.setSelect(cmp, crtIdx, bestNrm0);
    }
    {
      hkVector4fComparison cmp;
      cmp.setAnd(de_ge_0, vLambda1.greater(vLambda));
      cmp.setAndNot(cmp, ds_ge_0);
      vLambda1.setSelect(cmp, vLambda, vLambda1);
      bestNrm1.setSelect(cmp, crtIdx, bestNrm1);
    }
    if (batchIndex < numPlanesMinus4) {
      planes0 = planeEquations[batchIndex + 0];
      planes1 = planeEquations[batchIndex + 1];
      planes2 = planeEquations[batchIndex + 2];
      planes3 = planeEquations[batchIndex + 3];
      hkIntVector four;
      four.splatImmediate32<4>();
      crtIdx = nextIdx;
      nextIdx.setAddU32(nextIdx, four);
      batchIndex += 4;
    } else {
      break;
    }
  }
  {
    hkSimdFloat32 lambda0 = vLambda0.horizontalMax<4>();
    hkSimdFloat32 lambda1 = vLambda1.horizontalMin<4>();
    hkVector4fComparison isInside = lambda0.lessZero();
    hkVector4fComparison isInsideHit;
    isInsideHit.setAnd(isInside, insideHits);
    hkSimdFloat32 lambda;
    lambda.setSelect(isInsideHit, lambda1, lambda0);
    hkIntVector bestNrm;
    bestNrm.setSelect(isInsideHit, bestNrm1, bestNrm0);
    fractionInOut->mul(lambda);
    {
      hkVector4f nvLambda1;
      nvLambda1.setNeg<4>(vLambda1);
      hkVector4f vLambda;
      vLambda.setSelect(isInsideHit, nvLambda1, vLambda0);
      int bestNrmIndex = bestNrm.getComponentAtVectorMax(vLambda);
      *normalOut = planeEquations[bestNrmIndex];
    }
    hkVector4fComparison inter0;
    inter0.setAnd(lambda1.greaterEqual(lambda0), lambda0.greaterEqualZero());
    hkVector4fComparison inter1 =
        lambda1.notEqual(hkSimdFloat32::getConstant<HK_QUADREAL_2>());
    hkVector4fComparison inter;
    inter.setSelect(isInsideHit, inter1, inter0);
    int isHitMask = inter.getMask();
    int insideHitMask = isInsideHit.getMask();
    return hkcdRayCastResult(
        (isHitMask & hkcdRayCastResult::FRONT_FACE_HIT) |
        (isHitMask & insideHitMask & hkcdRayCastResult::INSIDE_HIT));
  }
}

struct hknpMaterialIdBaseDiscriminant;
// Q14: Keep distinct handle constructors for material and body IDs.
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int value) : hkHandle(static_cast<hkUint16>(value)) {}
};
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<hkUint32> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  hknpBodyId() {}
  explicit hknpBodyId(int value) : hkHandle(value) {}
};
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {}
    // Q14: Reset each body from the typed result constructor. Both inline here.
    void reset() {
      m_bodyId = hknpBodyId(0x7fffffff);
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId(0xffff);
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    // Q14: Our setFilterData helper reads both padded fields by value.
    void setFilterData(const hknpQueryFilterData &filterData) {
      m_shapeMaterialId = filterData.m_materialId;
      m_shapeCollisionFilterInfo = filterData.m_collisionFilterInfo.val();
      m_shapeUserData = filterData.m_userData.val();
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<hkUint32> m_shapeKey;
    hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<hkReal> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  hknpCollisionQueryType::Enum m_queryType;
  hkPadSpu<hkUint32> m_hitResult;
  explicit hknpCollisionResult(hknpCollisionQueryType::Enum type) {
    m_position.setZero();
    m_normal.setZero();
    m_fraction = real_7f7fffee;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
    m_queryType = type;
    m_hitResult = 0;
  }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  const hkSimdFloat32 &getEarlyOutThreshold() const { return m_earlyOutThreshold; }
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpShape;
struct hknpBody {
  hkTransformf m_transform;
  hkUint32 m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
struct hknpShapeKeyPath {
  hkUint32 m_key;
  int m_size;
};
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionFilter;
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpCdBody;
class hknpSolverInfo;
class hknpShapeSignals;
struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum {
  CONVEX = 0,
  CONVEX_POLYTOPE = 1,
  SPHERE = 2,
  CAPSULE = 3,
  TRIANGLE = 4
};
}
template <class T> class hkBlockStream {
public:
  class Writer;
};
template <class T> struct hkRelArray {
  hkUint16 m_size, m_offset;
  const T &operator[](int index) const { return begin()[index]; }
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) +
                                       m_offset);
  }
  int getSize() const { return m_size; }
};

struct __declspec(align(16)) hknpShape : hkReferencedObject {
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  struct GskCache;
  virtual hknpShapeType::Enum getType() const;
  virtual int calcSize() const;
  virtual void calcAabb(const hkTransformf &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals();
  virtual int getNumberOfSupportVertices() const;
  virtual const hkcdVertex *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(const hkVector4f &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(const hkUint8 *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces() const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(const hkVector4f &, const hkVector4f &,
                                const GskCache *, bool, hkUint32, hkVector4f &,
                                int &) const;
  virtual hkReal calcMinAngleBetweenFaces() const;
  virtual void getSignedDistances(const SdfQuery &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(const hknpCdBody &, hkReal, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual hknpShapeKeyMask *createShapeKeyMask() const;
  virtual int getShapeKeys(hkUint32 *, int, hkUint32,
                           const GetShapeKeysConfig &) const;
  virtual int getLeafShapes(const hkUint32 *, int, hknpShapeCollector *) const;
  virtual void castRayImpl(hknpCollisionQueryContext *,
                           const hknpRayCastQuery &,
                           const hknpQueryFilterData &,
                           const hknpShapeQueryInfo &,
                           hknpCollisionQueryCollector *) const;
};

class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
  // Q14: Return the relative array and take its data pointer at each call site.
  const hkRelArray<hkcdVertex> &getVertices() const { return m_vertices; }
  virtual void castRayImpl(hknpCollisionQueryContext *queryContext,
                           const hknpRayCastQuery &query,
                           const hknpQueryFilterData &targetShapeFilterData,
                           const hknpShapeQueryInfo &targetShapeInfo,
                           hknpCollisionQueryCollector *collector) const;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
  struct Face;
  hkRelArray<hkVector4f> m_planes;
  hkRelArray<Face> m_faces;
  hkRelArray<hkUint8> m_indices;
  const hkVector4f *getPlanes() const { return m_planes.begin(); }
  // We use getNumFaces for the nonvirtual face count.
  int getNumFaces() const { return m_faces.getSize(); }
};
class hknpCapsuleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f m_a;
  hkVector4f m_b;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  // We use isQuad for the fourth vertex ID test.
  bool isQuad() const { return getVertices()[3].getInt16W() == 3; }
};

// src: PC_PDB_2019 0x14164f9a0
void hknpConvexShape::castRayImpl(
    hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    hknpCollisionQueryCollector *collector) const {
  hkSimdFloat32 fraction = collector->getEarlyOutThreshold();
  const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(m_convexRadius);
  hkVector4f normal;
  normal.setZero();
  hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;

  // Q14: List the sphere before the capsule to preserve their inline expansion order.
  switch (getType()) {
  case hknpShapeType::TRIANGLE: {
    const hknpTriangleShape *triangle =
        static_cast<const hknpTriangleShape *>(this);
    const hkcdVertex *vertices = triangle->getVertices().begin();
    const hkSimdFloat32 startFraction = fraction;
    hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
        query.m_ray, vertices[0], vertices[1], vertices[2], query.m_flags,
        fraction, normal);
    if (!hitResult.isHit() && triangle->isQuad()) {
      fraction = startFraction;
      hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
          query.m_ray, vertices[0], vertices[2], vertices[3], query.m_flags,
          fraction, normal);
    }
    break;
  }
  case hknpShapeType::SPHERE: {
    hkVector4f posAndRadius;
    posAndRadius.setXYZ_W(getVertices()[0], radius);
    hitResult = hkcdRayCastSphere(query.m_ray, posAndRadius, &fraction, &normal,
                                  query.m_flags);
    break;
  }
  case hknpShapeType::CAPSULE: {
    const hknpCapsuleShape *capsule =
        static_cast<const hknpCapsuleShape *>(this);
    // The SDK also reports which part of the capsule the ray hit.
    hkcdRayCastCapsuleHitType hitType;
    hitResult = hkcdRayCastCapsule(query.m_ray, capsule->m_a, capsule->m_b,
                                   radius, &fraction, &normal, &hitType,
                                   query.m_flags);
    break;
  }
  case hknpShapeType::CONVEX_POLYTOPE: {
    const hknpConvexPolytopeShape *polytope =
        static_cast<const hknpConvexPolytopeShape *>(this);
    hitResult = hkcdRayCastConvex(query.m_ray, polytope->getPlanes(),
                                  polytope->getNumFaces(), radius, &fraction,
                                  &normal, query.m_flags);
    break;
  }
  // Q14: Expand both timer blocks at the call sites.
  default: {
    {
      hkMonitorStream &stream = hkMonitorStream::getInstance();
      if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand *__restrict command =
            reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
        command->m_commandAndMonitor = "TtConvexShapeCastRay(GSK)";
        command->setTime();
        stream.setEnd(reinterpret_cast<char *>(command + 1));
      }
    }
    hkcdGsk::RayCastInput input(radius.getReal());
    input.m_from = query.m_ray.m_origin;
    // Q14: Copy the direction before scaling it by the ray fraction.
    input.m_direction = getDirection(query.m_ray);
    input.m_direction.mul(getFraction(query.m_ray));
    hkcdGsk::RayCastOutput output;
    output.m_fractionInOut = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    if (hkcdGsk::rayCast(getVertices().begin(), getVertices().getSize(),
                         input, output)) {
      normal = output.m_normalOut;
      fraction = getFraction(query.m_ray) * output.m_fractionInOut;
      hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
    }
    {
      hkMonitorStream &stream = hkMonitorStream::getInstance();
      if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand *__restrict command =
            reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
        command->m_commandAndMonitor = str_Et;
        command->setTime();
        stream.setEnd(reinterpret_cast<char *>(command + 1));
      }
    }
    break;
  }
  }

  if (hitResult.isHit()) {
    hknpCollisionResult result(hknpCollisionQueryType::RAY_CAST);
    hkVector4f hitPosition;
    hitPosition.setAddMul(query.m_ray.m_origin, query.m_ray.m_direction,
                          fraction);
    result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(),
                                   normal);
    result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld,
                                         hitPosition);
    result.m_fraction = fraction.getReal();
    result.m_queryBodyInfo.setFilterData(query.m_filterData);
    result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    result.m_hitBodyInfo.setFilterData(targetShapeFilterData);
    result.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body
                                        ? targetShapeInfo.m_body->m_id
                                        : hknpBodyId(0x7fffffff);
    result.m_hitResult = hitResult.m_value;
    collector->addHit(result);
  }
}
