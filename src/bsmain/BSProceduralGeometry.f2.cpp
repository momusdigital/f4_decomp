// Functions of bsmain/BSProceduralGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <math.h>
#include <cmath>
#include "types/NiNode.h"

// @f4 0x141cd9200  bsmain/BSProceduralGeometry.cpp:313
namespace ns_BSProceduralGeometry_BendableSpline_CreateInstance {
class BSTextureSet;
extern __declspec(thread) int etMemContextS;

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct GenerationParams
{
    NiPoint3 StartPos;   // +0x0
    NiPoint3 EndPos;     // +0xc
};

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_InitialReserve(void*, void*, int, int);
extern "C" int BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSProceduralGeometry_BendableSpline_GetMidpoint(const GenerationParams&, NiPoint3&);
extern "C" void BSBezierCurve_ctor(void*);
extern "C" void BSBezierCurve_GenerateCurve_BSScrapArray(void*, void*, uint32_t);
extern "C" void BSProceduralGeometry_BendableSpline_CreateInstance_BSBezierCurve(void*, const GenerationParams&, const void*, void*, bool, bool);

struct Functor
{
    void* vtable;      // +0x0
    void* allocator;   // +0x8
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> PointArray;
typedef BSTArray<NiPoint3, BSTArrayHeapAllocator> HeapPointArray;

struct BSBezierCurve
{
    HeapPointArray PointsA;    // +0x0
    HeapPointArray SamplesA;   // +0x18
};

struct TlsGuard
{
    int old;
    TlsGuard(int value) : old(etMemContextS) { etMemContextS = value; }
    ~TlsGuard() { etMemContextS = old; }
};

void BSProceduralGeometry_BendableSpline_CreateInstance(NiNode* apParent, const GenerationParams& arParams, BSTextureSet* apTextureSet,
                   bool aGeneratePositionData, bool aForceAnimatedSpline)
{
    TlsGuard guard(0x2d);

    if (arParams.StartPos.x == arParams.EndPos.x &&
        arParams.StartPos.y == arParams.EndPos.y &&
        arParams.StartPos.z == arParams.EndPos.z)
    {
        return;
    }

    NiPoint3 midpoint;
    BSProceduralGeometry_BendableSpline_GetMidpoint(arParams, midpoint);

    BSBezierCurve curve;
    BSBezierCurve_ctor(&curve);

    PointArray controlPoints;
    controlPoints.heap = 0;
    controlPoints.data = 0;
    controlPoints.capacity = 0;
    BSTArrayBase_ctor(&controlPoints.size);

    Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &controlPoints;
    BSTArrayBase_InitialReserve(&controlPoints.size, &functor, 3, 0xc);

    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &controlPoints;
    uint32_t index = (uint32_t)BSTArrayBase_AddUninitialized(&controlPoints.size, &functor, controlPoints.capacity, 0xc);
    if (index != 0xffffffff)
    {
        NiPoint3* point = (NiPoint3*)controlPoints.data + index;
        if (point != 0)
        {
            *point = arParams.StartPos;
        }
    }

    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &controlPoints;
    index = (uint32_t)BSTArrayBase_AddUninitialized(&controlPoints.size, &functor, controlPoints.capacity, 0xc);
    if (index != 0xffffffff)
    {
        NiPoint3* point = (NiPoint3*)controlPoints.data + index;
        if (point != 0)
        {
            float* __restrict values = &point->x;
            values[0] = midpoint.x;
            values[1] = midpoint.y;
            values[2] = midpoint.z;
        }
    }

    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &controlPoints;
    index = (uint32_t)BSTArrayBase_AddUninitialized(&controlPoints.size, &functor, controlPoints.capacity, 0xc);
    if (index != 0xffffffff)
    {
        NiPoint3* point = (NiPoint3*)controlPoints.data + index;
        if (point != 0)
        {
            *point = arParams.EndPos;
        }
    }

    BSBezierCurve_GenerateCurve_BSScrapArray(&curve, &controlPoints, 0x30);
    BSProceduralGeometry_BendableSpline_CreateInstance_BSBezierCurve(apParent, arParams, &curve, apTextureSet, aGeneratePositionData, aForceAnimatedSpline);

    if (controlPoints.data != 0)
    {
        BSScrapArrayAllocator_Deallocate(&controlPoints);
        controlPoints.size = 0;
    }
    BSTArrayBase_dtor(&controlPoints.size);

    if (curve.SamplesA.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&curve.SamplesA);
        curve.SamplesA.size = 0;
    }
    BSTArrayBase_dtor(&curve.SamplesA.size);
    BSTArrayHeapAllocator_dtor(&curve.SamplesA);

    if (curve.PointsA.data != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&curve.PointsA);
        curve.PointsA.size = 0;
    }
    BSTArrayBase_dtor(&curve.PointsA.size);
    BSTArrayHeapAllocator_dtor(&curve.PointsA);
}
}   // namespace ns_BSProceduralGeometry_BendableSpline_CreateInstance

// @f4 0x141cda910  bsmain/BSProceduralGeometry.cpp:291
namespace ns_BSProceduralGeometry_BendableSpline_GetMidpoint {
extern const float fBendableSplineSagPct_uValue_str;

namespace BSProceduralGeometry
{
namespace BendableSpline
{
struct GenerationParams
{
    NiPoint3 StartPos;
    NiPoint3 EndPos;
    float fThickness;
    float fSegmentLength;
    float fSegmentLengthMult;
    float fSlack;
    float fFlexibility;
    float fWindSensibility;
    bool bEndDetached;
    float fNumTiles;
    float Color[3];
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;
};

static inline NiPoint3 Add(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline NiPoint3 Sub(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline NiPoint3 Scale(const NiPoint3& a, float s)
{
    NiPoint3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline float Len(const NiPoint3& a)
{
    float s = a.x * a.x;
    s = a.y * a.y + s;
    return sqrtf(s + a.z * a.z);
}

// src: PC_PDB_2019 0x141cda910
void GetMidpoint(const GenerationParams& arParams, NiPoint3& arMidpoint)
{
    NiPoint3 delta = Sub(arParams.EndPos, arParams.StartPos);
    float drop = Len(delta) * fBendableSplineSagPct_uValue_str * arParams.fSlack;
    NiPoint3 mid = Scale(Add(arParams.StartPos, arParams.EndPos), 0.5f);
    arMidpoint = mid;
    if (arParams.StartPos.x != arParams.EndPos.x || arParams.StartPos.y != arParams.EndPos.y)
        arMidpoint.z = mid.z - drop;
}
}
}
}   // namespace ns_BSProceduralGeometry_BendableSpline_GetMidpoint

// @f4 0x141cdae20  bsmain/BSProceduralGeometry.cpp:1078
struct Params
{
    float v0;                           // 0x00
    float v1;                           // 0x04
    float v2;                           // 0x08
    float v3;                           // 0x0c
    float v4;                           // 0x10
    char pad14[4];
    uint8_t flag0;                      // 0x18
    uint8_t flag1;                      // 0x19

    bool BSProceduralGeometry_Lightning_operator_eq_ProcessParams(const Params& o) const;
};

bool Params::BSProceduralGeometry_Lightning_operator_eq_ProcessParams(const Params& o) const
{
    return v0 == o.v0 && v1 == o.v1 && v2 == o.v2 && v3 == o.v3 && v4 == o.v4
        && flag0 == o.flag0 && flag1 == o.flag1;
}

// @f4 0x141cdc830  bsmain/BSProceduralGeometry.cpp:849
namespace ns_BSProceduralGeometry_Lightning_OffsetHelper {
class NiPoint2 {
public:
    float x;
    float y;

    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    NiPoint2& operator*=(float afScale) {
        x *= afScale;
        y *= afScale;
        return *this;
    }

    NiPoint2& operator+=(const NiPoint2& akOther) {
        x += akOther.x;
        y += akOther.y;
        return *this;
    }
};

namespace BSRandom {
float FloatTwoPi();
}

namespace BSProceduralGeometry {
namespace Lightning {

// src: PC_PDB_2019 0x141cdc830
void OffsetHelper(
    NiPoint2* apOffsets,
    unsigned short ausLeftIndex,
    unsigned short ausRightIndex,
    float afMagnitude) {
    float fAngle = BSRandom::FloatTwoPi();
    NiPoint2 offset;
    offset.x = cosf(fAngle) * afMagnitude;
    offset.y = sinf(fAngle) * afMagnitude;

    unsigned short usSpan = static_cast<unsigned short>(ausRightIndex - ausLeftIndex);
    NiPoint2* pBase = apOffsets + ausLeftIndex;
    float fInvSpan = 1.0f / static_cast<float>(usSpan);
    for (unsigned short i = 1; i < usSpan; ++i) {
        NiPoint2 kScaled = offset;
        float fWeight = 1.0f - fabsf(static_cast<float>(i) * fInvSpan - 0.5f) * 2.0f;
        kScaled *= fWeight;
        pBase[i] += kScaled;
    }

    unsigned short usMidIndex = static_cast<unsigned short>(ausLeftIndex + (usSpan >> 1));
    if (usMidIndex + 1 < ausRightIndex) {
        float fNextMagnitude = afMagnitude * 0.5f;
        OffsetHelper(apOffsets, ausLeftIndex, usMidIndex, fNextMagnitude);
        OffsetHelper(apOffsets, usMidIndex, ausRightIndex, fNextMagnitude);
    }
}

} // namespace Lightning
} // namespace BSProceduralGeometry
}   // namespace ns_BSProceduralGeometry_Lightning_OffsetHelper
