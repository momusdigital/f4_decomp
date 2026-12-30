// Q14: the game's Havok library was built with these switches, which leave the math classes without constructors;
// without the first 8167 bytes differ, without the second 8152, without the third 1253 (this function is 9105 bytes)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
// Q14: no byte of this function needs the member comparisons, but without them the capsule cast is not equal to the game's own copy
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
// The comparison mask table, under its address in the game
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpScaledConvexShape
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hkAabb16.h"
#include "types/hkRefCountedProperties.h"

// src: Havok 2014.1.0 SDK, hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        inline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }

        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstancePtr()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return hkMonitorStream__m_instance.getData();
    }

    static hkMonitorStream& getInstance()
    {
        return *getInstancePtr();
    }

    inline char* getEnd()
    {
        return m_end.val();
    }

    inline char* getCapacityMinus16()
    {
        return m_capacityMinus16.val();
    }

    inline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    inline void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, hkcdRay.h
struct hkcdRay
{
    inline const hkVector4f& getDirection() const { return m_direction; }
    inline const hkVector4f& getInverseDirection() const { return m_invDirection; }
    inline hkSimdFloat32 getFraction() const { return m_direction.getComponent<3>(); }
    inline void setFraction(hkSimdFloat32Parameter fractionValue) { m_direction.setComponent<3>(fractionValue); }

    inline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction = hkSimdFloat32::getConstant(HK_QUADREAL_1));

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: Havok 2014.1.0 SDK, hkcdRay.inl 0x140027280
inline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, hkcdRay.inl 0x14042fcf0
inline void hkcdRay::setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = origin;
}

// src: Havok 2014.1.0 SDK, hkcdRay.h
struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
        ENABLE_INSIDE_HITS = 1 << 2,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 1 << 3
    };

    static void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
    {
        out.set(hkVector4fComparison::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
    }
};

// src: Havok 2014.1.0 SDK, hkcdRay.h
struct hkcdRayCastResult
{
    enum Enum
    {
        NO_HIT = 0,
        BACK_FACE_HIT = 1 << 0,
        FRONT_FACE_HIT = 1 << 1,
        INSIDE_HIT = 1 << 2
    };

    inline hkcdRayCastResult() {}
    inline hkcdRayCastResult(Enum e) { m_value = (hkUint32)e; }
    explicit inline hkcdRayCastResult(int i) { m_value = (hkUint32)i; }

    inline hkBool32 isHit() const { return m_value; }
    inline hkBool32 isInsideHit() const { return m_value & INSIDE_HIT; }
    inline hkBool32 isOutsideHit() const { return INSIDE_HIT ^ (m_value & INSIDE_HIT); }
    inline hkBool32 isFrontSideHit() const { return m_value & FRONT_FACE_HIT; }
    inline hkBool32 isBackSideHit() const { return m_value & BACK_FACE_HIT; }

    hkUint32 m_value;
};

// src: PDB 1.10.155 (class, base vector, assign and getId); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
public:
    void assign(const hkVector4f& p) { m_quad = p.m_quad; }
    int getId() const { return getInt16W(); }
};

// src: Havok 2014.1.0 SDK, hkRelArray.h and hkRelArray.inl; a private stand-in until include/ has the class
template <typename T>
struct hkRelArray
{
    const T& operator [](int index) const
    {
        const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
        return ptr[index];
    }

    T& operator [](int index)
    {
        T* ptr = (reinterpret_cast<char*>(this) + m_offset);
        return ptr[index];
    }

    hkUint16 getSize() const { return m_size; }
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
    T* begin() { return (reinterpret_cast<char*>(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2014.1.0 SDK, hkcdRayCastSphere.inl 0x1415e8300
// Q14: forced inline; without it 6899 bytes differ (the function is 7354 bytes)
__forceinline hkcdRayCastResult hkcdRayCastSphere(
    const hkcdRay& ray,
    hkVector4fParameter spherePosAndRadius,
    hkSimdFloat32* __restrict hitFractionInOut,
    hkVector4f* __restrict normalOut,
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
    hkVector4fComparison insideHits;
    hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

    const hkVector4f dir = ray.getDirection();
    hkVector4f rayToSphere;
    rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
    hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

    hkSimdFloat32 a = dir.lengthSquared<3>();
    hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
    hkSimdFloat32 r2;
    r2.setMul(r, r);

    hkSimdFloat32 projFrac;
    projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
    hkVector4f projectedVector;
    projectedVector.setMul(dir, projFrac);

    hkVector4f cr;
    cr.setAdd(projectedVector, rayToSphere);
    hkSimdFloat32 c;
    c.setSub(cr.lengthSquared<3>(), r2);

    hkSimdFloat32 d;
    d.setMul(-a, c);
    if (d.isLessZero())
    {
        return hkcdRayCastResult::NO_HIT;
    }

    hkSimdFloat32 dsqrt = d.sqrt();
    hkSimdFloat32 t0 = -dsqrt + offset;
    hkSimdFloat32 t1 = dsqrt + offset;

    hkVector4fComparison isInside = t0.lessZero();
    hkVector4fComparison isInsideHit;
    isInsideHit.setAnd(isInside, insideHits);

    hkSimdFloat32 t;
    t.setSelect(isInsideHit, t1, t0);

    hkSimdFloat32 hitFraction = *hitFractionInOut;
    if (t.isLessZero() | t.isGreaterEqual(a * hitFraction))
    {
        return hkcdRayCastResult::NO_HIT;
    }

    t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
    hkVector4f hitPoint;
    hitPoint.setAddMul(ray.m_origin, ray.getDirection(), t);
    hkVector4f n;
    n.setSub(hitPoint, spherePosAndRadius);
    n.normalize<3>();

    *hitFractionInOut = t;
    *normalOut = n;
    int isInsideHitMask = isInsideHit.getMask();

    return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

// src: Havok 2014.1.0 SDK, hkcdDistancePointLine.inl
inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* __restrict projectionOut = 0)
{
    hkVector4f delta;
    delta.setSub(lineStart, lineEnd);
    hkVector4f origin;
    origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();

    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(origin, delta, fraction);

    hkSimdFloat32 projLengthSqrd = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f projectionOnLine;
        projectionOnLine.setAdd(point, projection);
        projectionOut->setXYZ_W(projectionOnLine, fraction);
    }
    return projLengthSqrd;
}

// src: Havok 2014.1.0 SDK, hkcdClosestPointLineLine.inl
inline hkBool32 hkcdClosestPointLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u)
{
    hkVector4f d12;
    d12.setSub(B, A);
    hkSimdFloat32 R = dA.dot<3>(dB);

    hkSimdFloat32 S1 = dA.dot<3>(d12);
    hkSimdFloat32 S2 = dB.dot<3>(d12);

    hkSimdFloat32 D1 = dA.dot<3>(dA);
    hkSimdFloat32 D2 = dB.dot<3>(dB);

    hkSimdFloat32 numer = (S1 * D2 - S2 * R);
    hkSimdFloat32 denom = D1 * D2 - R * R;

    hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();

    hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;

    hkVector4fComparison mask = denom.greater(epsilon);
    t.setDiv(numer, denom);
    t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    u = (t * R - S2) / D2;

    return mask.anyIsSet();
}

// src: Havok 2014.1.0 SDK, hkcdRayCastCapsule.h
enum hkcdRayCastCapsuleHitType
{
    HK_CD_RAY_CAPSULE_NONE = 0,
    HK_CD_RAY_CAPSULE_CAP0,
    HK_CD_RAY_CAPSULE_CAP1,
    HK_CD_RAY_CAPSULE_BODY
};

// src: Havok 2014.1.0 SDK, hkcdRayCastCapsule.inl 0x1415e7870
// Q14: forced inline; without it 5544 bytes differ (the function is 5898 bytes)
__forceinline hkcdRayCastResult hkcdRayCastCapsule(
    const hkcdRay& rayIn,
    hkVector4fParameter vertex0,
    hkVector4fParameter vertex1,
    hkSimdFloat32Parameter radius,
    hkSimdFloat32* __restrict fractionInOut,
    hkVector4f* __restrict normalOut,
    hkcdRayCastCapsuleHitType* __restrict hitTypeOut,
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
    hkVector4fComparison insideHits;
    hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

    hkcdRay ray = rayIn;
    const hkVector4f& dA = ray.getDirection();

    if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        return hkcdRayCastResult::NO_HIT;
    }

    hkVector4f dB;
    dB.setSub(vertex1, vertex0);

    hkSimdFloat32 radiusSq = radius * radius;
    hkSimdFloat32 fraction = *fractionInOut;
    hkVector4fComparison isInverseRay;
    isInverseRay.set<hkVector4ComparisonMask::MASK_NONE>();
    hkSimdFloat32 invScale = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkVector4fComparison isInsideComparison;
    hkcdRayCastResult success = hkcdRayCastResult::FRONT_FACE_HIT;
    {
        hkSimdFloat32 sToCylDistSq = hkcdPointSegmentDistanceSquared(ray.m_origin, vertex0, vertex1);
        isInsideComparison = sToCylDistSq.less(radiusSq);

        if (isInsideComparison.allAreSet())
        {
            success = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);

            if (!insideHits.allAreSet())
            {
                return hkcdRayCastResult::NO_HIT;
            }
            else
            {
                hkVector4f endPoint;
                endPoint.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
                hkSimdFloat32 sToCylDistSq2 = hkcdPointSegmentDistanceSquared(endPoint, vertex0, vertex1);

                isInverseRay.set<hkVector4ComparisonMask::MASK_XYZW>();
                hkSimdFloat32 inRaySize = ray.getDirection().length<3>();

                hkSimdFloat32 invRayMaxSize = dB.length<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_4>() * radius;
                hkSimdFloat32 invRaySize;
                invRaySize.setMin(invRayMaxSize, inRaySize * (*fractionInOut));
                invScale.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invRaySize, inRaySize);

                ray.m_direction.setMul(rayIn.m_direction, invScale);
                ray.m_direction.setNeg<3>(ray.m_direction);
                ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);

                fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();

                if (sToCylDistSq2 < radiusSq)
                {
                    return hkcdRayCastResult::NO_HIT;
                }
            }
        }
    }

    hkSimdFloat32 infInfDistSquared;
    hkSimdFloat32 t, u;

    {
        hkcdClosestPointLineLine(ray.m_origin, dA, vertex0, dB, t, u);

        hkVector4f p, q;
        p.setAddMul(ray.m_origin, dA, t);
        q.setAddMul(vertex0, dB, u);
        hkVector4f diff;
        diff.setSub(p, q);
        infInfDistSquared = diff.lengthSquared<3>();

        if (infInfDistSquared > (radius * radius))
        {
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
            hkVector4fComparison mask = axisLengthSqrd.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

            axisLength = axis.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            axisLength.zeroIfFalse(mask);
            axis.zeroIfFalse(mask);
        }

        hkSimdFloat32 component = dA.dot<3>(axis);

        hkVector4f flatDir;
        flatDir.setAddMul(dA, axis, -component);

        hkSimdFloat32 flatDirLengthSquared3 = flatDir.lengthSquared<3>();

        hkVector4fComparison mask = flatDirLengthSquared3.equalZero();
        hkSimdFloat32 d = (radius * radius - infInfDistSquared) / flatDirLengthSquared3;

        ipT.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), t - d.sqrt());
    }

    if (ipT >= fraction)
    {
        return hkcdRayCastResult::NO_HIT;
    }

    hkSimdFloat32 ptHeight;
    hkSimdFloat32 pointAProj = vertex0.dot<3>(axis);

    hkVector4f intersectPt;
    intersectPt.setAddMul(ray.m_origin, ray.getDirection(), ipT);

    hkSimdFloat32 ptProj = intersectPt.dot<3>(axis);
    ptHeight = ptProj - pointAProj;

    if (ipT.isGreaterEqualZero())
    {
        if (ptHeight.isGreaterZero() && ptHeight.isLess(axisLength))
        {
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

        if (ipT.isLessZero() && axisToRayStart.lengthSquared<3>().isGreater(radius * radius))
        {
            return hkcdRayCastResult::NO_HIT;
        }

        hkVector4f capEnd;
        hkVector4fComparison mask = ptHeight.lessEqualZero();
        capEnd.setSelect(mask, vertex0, vertex1);
        capEnd.setW(radius);

        if (hkcdRayCastSphere(ray, capEnd, &fraction, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
        {
            hkSimdFloat32 invFraction;
            invFraction.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction);
            invFraction.setMul(invFraction, invScale);
            fractionInOut->setSelect(isInverseRay, invFraction, fraction);

            *hitTypeOut = mask.anyIsSet() ? HK_CD_RAY_CAPSULE_CAP0 : HK_CD_RAY_CAPSULE_CAP1;
            return success;
        }

        return hkcdRayCastResult::NO_HIT;
    }
}

// src: Havok 2014.1.0 SDK, hkcdRayCastConvex.inl 0x141653830
// Q14: forced inline; without it 5683 bytes differ (the function is 6039 bytes)
__forceinline hkcdRayCastResult hkcdRayCastConvex(
    const hkcdRay& ray,
    const hkVector4f* __restrict planeEquations,
    int numPlaneEquations,
    hkSimdFloat32Parameter shiftPlanes,
    hkSimdFloat32* __restrict fractionInOut,
    hkVector4f* __restrict normalOut,
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
    hkVector4fComparison insideHits;
    hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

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
        vTo.setAddMul(ray.m_origin, ray.getDirection(), *fractionInOut);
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
    while (true)
    {
        hkVector4f dStart, dEnd;
        hkVector4Util::dot4_1vs4(vFrom, planes0, planes1, planes2, planes3, dStart);
        hkVector4Util::dot4_1vs4(vTo, planes0, planes1, planes2, planes3, dEnd);
        hkVector4f shift;
        shift.setAll(shiftPlanes);
        dStart.sub(shift);
        dEnd.sub(shift);

        hkVector4f vLambda;
        vLambda.setSub(dStart, dEnd);
        vLambda.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(dStart, vLambda);

        hkVector4fComparison ds_ge_0 = dStart.greaterEqualZero();
        hkVector4fComparison de_ge_0 = dEnd.greaterEqualZero();

        {
            hkVector4fComparison notColliding;
            notColliding.setAnd(ds_ge_0, de_ge_0);
            if (notColliding.anyIsSet())
            {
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

        if (batchIndex < numPlanesMinus4)
        {
            planes0 = planeEquations[batchIndex + 0];
            planes1 = planeEquations[batchIndex + 1];
            planes2 = planeEquations[batchIndex + 2];
            planes3 = planeEquations[batchIndex + 3];

            hkIntVector four;
            four.splatImmediate32<4>();
            crtIdx = nextIdx;
            nextIdx.setAddU32(nextIdx, four);
            batchIndex += 4;
        }
        else
        {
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
        hkVector4fComparison inter1 = lambda1.notEqual(hkSimdFloat32::getConstant<HK_QUADREAL_2>());

        hkVector4fComparison inter;
        inter.setSelect(isInsideHit, inter1, inter0);

        int isHitMask = inter.getMask();
        int insideHitMask = isInsideHit.getMask();

        return hkcdRayCastResult((isHitMask & hkcdRayCastResult::FRONT_FACE_HIT) | (isHitMask & insideHitMask & hkcdRayCastResult::INSIDE_HIT));
    }
}

// src: Havok 2014.1.0 SDK, hkcdGskData.h
namespace hkcdGsk
{
    struct LinearCastInput
    {
        inline LinearCastInput(hkReal convexRadiusA, hkReal convexRadiusB, hkReal eps)
        {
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

    struct RayCastInput : public LinearCastInput
    {
        inline RayCastInput(hkReal convexRadiusA, hkReal eps = 0.001f)
            : LinearCastInput(convexRadiusA, 0.0f, eps)
        {
            m_aTb.setIdentity();
        }
    };

    struct RayCastOutput
    {
        hkVector4f m_normalOut;
        hkSimdFloat32 m_fractionInOut;
    };

    bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& rayCastInput, RayCastOutput& rayCastOutput);
}

// src: Havok 2014.1.0 SDK, hkcdRayCastTriangle.h
namespace hkcdRayCastTriangle
{
    hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut);
}

class hknpCollisionFilter;
class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (struct, presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset { INVALID = 0xffff, PRESET_DEFAULT = 0 };
    hknpMaterialId() {}
    hknpMaterialId(Preset preset) { m_value = (hkUint16)preset; }
    hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& handle) { m_value = handle.valueUnchecked(); }
};

// src: PDB 1.10.155 (struct, presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset { INVALID = 0x7fffffff, PRESET_WORLD = 0 };
    hknpBodyId() {}
    hknpBodyId(Preset preset) { m_value = (hkUint32)preset; }
    hknpBodyId(const hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>& handle) { m_value = handle.valueUnchecked(); }
};

// src: PDB 1.10.155 (struct, member, the defaults)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct, enum)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1
    };
};

#define HK_FLOAT_MAX 3.40282e+38f

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    // Q14: forced inline; without it 7890 bytes differ (the function is 8904 bytes)
    __forceinline hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = HK_FLOAT_MAX;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (struct, members)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (struct, members)
struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
// src: PDB 1.10.155 (struct)
struct hknpBodyQualityId : public hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
// src: PDB 1.10.155 (struct)
struct hknpCollisionFlags : public hkFlags<void, int> {};

// src: PDB 1.10.155 (class and members)
class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: PDB 1.10.155 (struct, members); a private stand-in until include/ has the class
struct hknpShapeQueryInfo
{
    explicit hknpShapeQueryInfo(const hknpShapeQueryInfo* info) { setFromInfo(*info); }

    void setFromInfo(const hknpShapeQueryInfo& info)
    {
        m_body = info.m_body;
        m_rootShape = info.m_rootShape;
        m_parentShape = info.m_parentShape;
        m_shapeKeyPath = info.m_shapeKeyPath;
        m_shapeToWorld = info.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = info.m_shapeIsScaled;
        m_shapeScaleMode = info.m_shapeScaleMode;
        m_shapeScale = info.m_shapeScale;
        m_shapeScaleOffset = info.m_shapeScaleOffset;
        m_shapeConvexRadius = info.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (struct, base, member)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

struct hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;

// src: PDB 1.10.155 (struct, members); a private stand-in until include/ has the class
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct, enum)
struct hknpShapeType
{
    enum Enum
    {
        CONVEX = 0,
        CONVEX_POLYTOPE = 1,
        SPHERE = 2,
        CAPSULE = 3,
        TRIANGLE = 4,
        COMPRESSED_MESH = 5,
        EXTERN_MESH = 6,
        STATIC_COMPOUND = 7,
        DYNAMIC_COMPOUND = 8,
        HEIGHT_FIELD = 9,
        COMPRESSED_HEIGHT_FIELD = 10,
        SCALED_CONVEX = 11,
        MASKED = 12,
        MASKED_COMPOUND = 13,
        LOD = 14,
        DUMMY = 15,
        USER_0 = 16,
        USER_1 = 17,
        USER_2 = 18,
        USER_3 = 19,
        NUM_SHAPE_TYPES = 20,
        INVALID = 21
    };
};

struct hknpCollisionDispatchType { enum Enum {}; };

// src: PDB 1.10.155 (class, base, nested enumeration, members m_flags to m_properties, the layout); a private
// stand-in until include/ has the class
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1,
        IS_CONVEX_POLYTOPE_SHAPE = 2,
        IS_COMPOSITE_SHAPE = 4,
        IS_HEIGHT_FIELD_SHAPE = 8,
        USE_SINGLE_POINT_MANIFOLD = 0x10,
        IS_INTERIOR_TRIANGLE = 0x20,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
        USE_SMALL_FACE_INDICES = 0x100,
        NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
        SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
        IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
        IS_QUAD_SHAPE = 0x1000
    };

    virtual ~hknpShape();

    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, base, member m_vertices, the layout); a private stand-in until include/ has the class
class hknpConvexShape : public hknpShape
{
public:
    virtual ~hknpConvexShape();
    virtual hknpShapeType::Enum getType() const;

    const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char unknown034[12];
};

// src: PDB 1.10.155 (class, base, members planes, faces and indices, the layout); a private stand-in until
// include/ has the class
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    const hkVector4f* getPlanes() const { return m_planes.begin(); }
    int getNumPlanes() const { return m_faces.getSize(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class, base)
class hknpSphereShape : public hknpConvexShape
{
};

// src: PDB 1.10.155 (class, base, members)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
    hkVector4f m_a;
    hkVector4f m_b;
};

// src: PDB 1.10.155 (class, base)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    bool isQuad() const { return getVertices()[3].getId() == 3; }
};

// src: PDB 1.10.155 (class, base, members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (class, castRay)
class hknpConvexShapeUtil
{
public:
    static void castRay(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpConvexShape* targetShape, const hkSimdFloat32& convexRadius, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector);
};

// src: PDB 1.10.155 0x141652220
// Q14: forced inline; without it 3033 bytes differ (the function is 3336 bytes)
__forceinline void hknpConvexShapeUtil::castRay(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpConvexShape* targetShape, const hkSimdFloat32& convexRadius, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector)
    {
        hkSimdFloat32 fraction = collector->getEarlyOutThreshold();
        hkVector4f normal;
        normal.setZero();
        hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;

        switch (targetShape->getType())
        {
        case hknpShapeType::SPHERE:
        {
            hkVector4f spherePosAndRadius;
            spherePosAndRadius.setXYZ_W(*targetShape->getVertices().begin(), convexRadius);
            hitResult = hkcdRayCastSphere(query.m_ray, spherePosAndRadius, &fraction, &normal, query.m_flags);
            break;
        }
        case hknpShapeType::CAPSULE:
        {
            const hknpCapsuleShape* capsuleShape = static_cast<const hknpCapsuleShape*>(targetShape);
            hkcdRayCastCapsuleHitType hitType;
            hitResult = hkcdRayCastCapsule(query.m_ray, capsuleShape->m_a, capsuleShape->m_b, convexRadius, &fraction, &normal, &hitType, query.m_flags);
            break;
        }
        case hknpShapeType::TRIANGLE:
        {
            const hkSimdFloat32 maxFraction = fraction;
            const hknpTriangleShape* triangleShape = static_cast<const hknpTriangleShape*>(targetShape);
            const hkcdVertex* vertices = &triangleShape->getVertices()[0];
            hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(query.m_ray, vertices[0], vertices[1], vertices[2], query.m_flags, fraction, normal);
            if (!hitResult.isHit() && triangleShape->isQuad())
            {
                fraction = maxFraction;
                hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(query.m_ray, vertices[0], vertices[2], vertices[3], query.m_flags, fraction, normal);
            }
            break;
        }
        case hknpShapeType::CONVEX_POLYTOPE:
        {
            const hknpConvexPolytopeShape* polytopeShape = static_cast<const hknpConvexPolytopeShape*>(targetShape);
            hitResult = hkcdRayCastConvex(query.m_ray, polytopeShape->getPlanes(), polytopeShape->getNumPlanes(), convexRadius, &fraction, &normal, query.m_flags);
            break;
        }
        default:
        {
            {
                hkMonitorStream& mStream = hkMonitorStream::getInstance();
                if (mStream.memoryAvailable())
                {
                    // Q14: __restrict on the timer pointers, as the library declares it; without it 1145 bytes differ
                    hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                    h->m_commandAndMonitor = "TtConvexShapeCastRay(GSK)";
                    h->setTime();
                    mStream.setEnd(reinterpret_cast<char*>(h + 1));
                }
            }

            hkcdGsk::RayCastInput gskInput(convexRadius.getReal());
            gskInput.m_from = query.m_ray.m_origin;
            gskInput.m_direction = query.m_ray.getDirection();
            gskInput.m_direction.mul(query.m_ray.getFraction());
            hkcdGsk::RayCastOutput gskOutput;
            gskOutput.m_fractionInOut = hkSimdFloat32::getConstant<HK_QUADREAL_1>();

            const hkRelArray<hkcdVertex>& vertices = targetShape->getVertices();
            if (hkcdGsk::rayCast(vertices.begin(), vertices.getSize(), gskInput, gskOutput))
            {
                hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
                normal = gskOutput.m_normalOut;
                fraction = gskOutput.m_fractionInOut * query.m_ray.getFraction();
            }

            {
                hkMonitorStream& mStream = hkMonitorStream::getInstance();
                if (mStream.memoryAvailable())
                {
                    // Q14: __restrict on the timer pointers, as the library declares it; without it 1145 bytes differ
                    hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                    h->m_commandAndMonitor = "Et";
                    h->setTime();
                    mStream.setEnd(reinterpret_cast<char*>(h + 1));
                }
            }
            break;
        }
        }

        if (hitResult.isHit())
        {
            hkVector4f hitPoint;
            hitPoint.setAddMul(query.m_ray.m_origin, query.m_ray.getDirection(), fraction);

            hknpCollisionResult result;

            result.m_queryType = hknpCollisionQueryType::RAY_CAST;
            result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
            result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, hitPoint);
            fraction.store<1>(&result.m_fraction.ref());

            result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
            result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
            result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

            result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
            result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
            result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
            result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
            result.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
            result.m_hitResult = hitResult.m_value;

            collector->addHit(result);
        }
    }

// src: PDB 1.10.155 (class, base, members m_coreShape and m_coreShapeSize)
class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape;
    int m_coreShapeSize;
};

// src: PDB 1.10.155 (class, base, members m_scale and m_translation)
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;

    hkVector4f m_scale;
    hkVector4f m_translation;
};

namespace
{
    // src: PDB 1.10.155 (class, base and members)
    class hknpScaledConvexShapeScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hknpScaledConvexShapeScaleAndTransformCollector(const hkTransformf* transform, const hkVector4f& translation, const hkVector4f& scale, const hkVector4f& invScale, hknpCollisionQueryCollector* childCollector)
        {
            m_transform = transform;
            m_translation = translation;
            m_scale = scale;
            m_invScale = invScale;
            m_childCollector = childCollector;
            m_hints = m_childCollector->m_hints;
            m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
        }

        virtual void reset() { m_childCollector->reset(); }

        virtual bool hasHit() const { return m_childCollector->hasHit(); }
        virtual int getNumHits() const { return m_childCollector->getNumHits(); }
        virtual const hknpCollisionResult* getHits() const { return m_childCollector->getHits(); }

        virtual void addHit(const hknpCollisionResult& hit)
        {
            hknpCollisionResult transformedHit = hit;
            transformedHit.m_position.mul(m_scale);
            transformedHit.m_position.add(m_translation);
            transformedHit.m_position._setTransformedPos(*m_transform, transformedHit.m_position);
            transformedHit.m_normal.mul(m_invScale);
            transformedHit.m_normal._setRotatedDir(m_transform->getRotation(), transformedHit.m_normal);
            transformedHit.m_normal.normalize<3>();
            m_childCollector->addHit(transformedHit);
        }

        hkVector4f m_translation;
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf* m_transform;
        hknpCollisionQueryCollector* m_childCollector;
    };
}

// src: PC_PDB_2019 0x1416e0120
void hknpScaledConvexShapeBase::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const
{
    const hknpConvexShape* childShape = static_cast<const hknpConvexShape*>(m_coreShape);

    // Without a convex radius, or with an approximated one, the ray can be cast in the unscaled space of the child.
    if (m_convexRadius == 0.0f || m_scale.getInt24W())
    {
        hkVector4f invScale;
        invScale.setReciprocal(m_scale);
        hknpRayCastQuery childQuery(query);
        {
            hkVector4f origin, direction;
            origin = query.m_ray.m_origin;
            direction = query.m_ray.m_direction;
            // Q14: a local for the threshold; read in the call instead, 6 bytes differ
            const hkSimdFloat32 earlyOut = collector->getEarlyOutThreshold();
            origin.sub(m_translation);
            origin.mul(invScale);
            direction.mul(invScale);
            childQuery.m_ray.setOriginDirection(origin, direction, earlyOut);
        }

        hknpShapeQueryInfo targetChildShapeInfo(&targetShapeInfo);
        targetChildShapeInfo.m_shapeToWorld = &hkTransformf::getIdentity();

        hknpScaledConvexShapeScaleAndTransformCollector scaleAndTransformCollector(targetShapeInfo.m_shapeToWorld, m_translation, m_scale, invScale, collector);
        hkSimdFloat32 convexRadius = hkSimdFloat32::fromFloat(m_convexRadius) * invScale.getComponent<0>();

        hknpConvexShapeUtil::castRay(queryContext, childQuery, childShape, convexRadius, targetShapeFilterData, targetChildShapeInfo, &scaleAndTransformCollector);
    }
    else
    {
        // Cast the ray against the scaled child, expanded by the unscaled radius.
        // Q14: the plane test, the start point and the hit point read the ray through this reference; without it 5473 bytes differ
        const hkcdRay& ray = query.m_ray;
        hkSimdFloat32 fraction = collector->getEarlyOutThreshold();
        hkVector4f normal;
        normal.setZero();
        hkcdRayCastResult hitResult;

        if (childShape->m_flags.get(hknpShape::IS_CONVEX_POLYTOPE_SHAPE))
        {
            const hknpConvexPolytopeShape* polytopeShape = static_cast<const hknpConvexPolytopeShape*>(childShape);
            const hkVector4f* planes = polytopeShape->getPlanes();
            const int numPlanes = polytopeShape->getNumPlanes();
            hkInplaceArray<hkVector4f, 64> shiftedPlanes;
            shiftedPlanes.setSize(numPlanes);
            hkVector4f radiusOffset;
            radiusOffset.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(m_convexRadius));
            for (int i = 0; i < numPlanes; ++i)
            {
                shiftedPlanes[i] = planes[i];
                hkVector4Util::scalePlane(m_scale, shiftedPlanes[i]);
                hkVector4Util::translatePlane(m_translation, shiftedPlanes[i]);
                shiftedPlanes[i].sub(radiusOffset);
            }

            hitResult = hkcdRayCastConvex(ray, shiftedPlanes.begin(), numPlanes, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), &fraction, &normal, query.m_flags);
        }
        else
        {
            const hkRelArray<hkcdVertex>& childVertices = childShape->getVertices();
            const int numVertices = childVertices.getSize();
            hkcdVertex* vertices = hkAllocateStack<hkcdVertex>(numVertices);
            for (int i = 0; i < numVertices; ++i)
            {
                vertices[i].setAddMul(m_translation, childVertices[i], m_scale);
                vertices[i].setW(childVertices[i].getW());
            }

            {
                hkMonitorStream& mStream = hkMonitorStream::getInstance();
                if (mStream.memoryAvailable())
                {
                    // Q14: __restrict on the timer pointers, as the library declares it; without it 1145 bytes differ
                    hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                    h->m_commandAndMonitor = "TtConvexShapeCastRay(GSK)";
                    h->setTime();
                    mStream.setEnd(reinterpret_cast<char*>(h + 1));
                }
            }

            hkcdGsk::RayCastInput gskInput(m_convexRadius);
            // Q14: the direction by reference; without it 6 bytes differ
            const hkVector4f& direction = query.m_ray.getDirection();
            gskInput.m_from = ray.m_origin;
            gskInput.m_direction = direction;
            gskInput.m_direction.mul(direction.getW());
            hkcdGsk::RayCastOutput gskOutput;
            gskOutput.m_fractionInOut = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
            hitResult.m_value = hkcdGsk::rayCast(vertices, numVertices, gskInput, gskOutput);
            if (hitResult.isHit())
            {
                normal = gskOutput.m_normalOut;
                fraction = gskOutput.m_fractionInOut * query.m_ray.getFraction();
                // Q14: the value set directly; through the converting constructor 2386 bytes differ
                hitResult.m_value = hkcdRayCastResult::FRONT_FACE_HIT;
            }

            {
                hkMonitorStream& mStream = hkMonitorStream::getInstance();
                if (mStream.memoryAvailable())
                {
                    // Q14: __restrict on the timer pointers, as the library declares it; without it 1145 bytes differ
                    hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                    h->m_commandAndMonitor = "Et";
                    h->setTime();
                    mStream.setEnd(reinterpret_cast<char*>(h + 1));
                }
            }

            hkDeallocateStack<hkcdVertex>(vertices, numVertices);
        }

        if (hitResult.isHit())
        {
            hknpCollisionResult result;
            result.m_queryType = hknpCollisionQueryType::RAY_CAST;
            result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
            hkVector4f hitPoint;
            hitPoint.setAddMul(ray.m_origin, query.m_ray.getDirection(), fraction);
            result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, hitPoint);
            result.m_fraction = fraction.getReal();
            result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
            result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
            result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
            result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
            result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
            result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
            result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
            result.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
            result.m_hitResult = hitResult.m_value;
            collector->addHit(result);
        }
    }
}
