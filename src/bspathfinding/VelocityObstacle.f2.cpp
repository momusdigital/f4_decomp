// Functions of bspathfinding/VelocityObstacle in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include "BSScrapArray.h"
#include <new>
#include "types/BSNavmeshMath.h"
#include "BSPathingLocation.h"
#include "types/ScrapHeap.h"

// @f4 0x142563480  bspathfinding/VelocityObstacle.cpp:125
namespace ns_VelocityObstacle_Polygon_AddVertex {
template <unsigned N>
class BSTSmallArrayHeapAllocator { char storage[N]; };

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t Add(const T& item);
    char data[0x98 - 0x18];
};

namespace VelocityObstacle {

class Polygon
{
public:
    void AddVertex(const NiPoint3& arVertex);

    NiPoint3 BoundsMin;                                             // 0x00
    NiPoint3 BoundsMax;                                             // 0x0c
    BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120> > Vertices;  // 0x18
};

// src: PC_PDB_2019 0x142563480
void Polygon::AddVertex(const NiPoint3& arVertex)
{
    float minX = BoundsMin.x;
    BoundsMin.x = (arVertex.x < minX) ? arVertex.x : minX;
    float maxX = BoundsMax.x;
    BoundsMax.x = (arVertex.x > maxX) ? arVertex.x : maxX;
    BoundsMin.y = (arVertex.y < BoundsMin.y) ? arVertex.y : BoundsMin.y;
    BoundsMax.y = (arVertex.y > BoundsMax.y) ? arVertex.y : BoundsMax.y;
    BoundsMin.z = (arVertex.z < BoundsMin.z) ? arVertex.z : BoundsMin.z;
    BoundsMax.z = (arVertex.z > BoundsMax.z) ? arVertex.z : BoundsMax.z;
    Vertices.Add(arVertex);
}

}
}   // namespace ns_VelocityObstacle_Polygon_AddVertex

// @f4 0x142563520  bspathfinding/VelocityObstacle.cpp:143
// Closest polygon edge to a point, then which side of that edge the point lies on.
// src: PDB 1.10.155


// The polygon's point array: the count keeps the top bit of the size as the inline-storage mark,
// and the block below it holds either the heap pointer or the first inline point.
class PolygonPoints
{
public:
    NiPoint3* data() const
    {
        if ((m_base.size >> 31) != 0)
            return reinterpret_cast<NiPoint3*>(const_cast<BSTArrayHeapAllocator*>(&m_alloc));
        return static_cast<NiPoint3*>(m_alloc.data);
    }

    NiPoint3& operator[](uint32_t index) const { return data()[index]; }

    BSTArrayBase m_base;
    BSTArrayHeapAllocator m_alloc;
};

class Polygon
{
public:
    uint64_t m_unknown00;
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    PolygonPoints m_points;
    uint64_t m_unknown30;
    uint64_t m_unknown38;
    uint64_t m_unknown40;
    uint64_t m_unknown48;
    uint64_t m_unknown50;
    uint64_t m_unknown58;
    uint64_t m_unknown60;
    uint64_t m_unknown68;
    uint64_t m_unknown70;
    uint64_t m_unknown78;
    uint64_t m_unknown80;
    uint64_t m_unknown88;
    uint64_t m_unknown90;
    uint32_t m_numSides;
};

bool VelocityObstacle_Polygon_GetSide(Polygon* self, const NiPoint3& point)
{
    float bestDist = FLT_MAX;
    int best = -1;
    for (uint32_t i = 0; i < self->m_numSides - 1; ++i)
    {
        float dist = BSNavmeshMath::DistanceFromSegment(point, self->m_points[i], self->m_points[i + 1], 0, 0);
        if (dist < bestDist)
        {
            bestDist = dist;
            best = i;
        }
    }
    return BSNavmeshMath::IsPointLeft(self->m_points[best], self->m_points[best + 1], point);
}

// @f4 0x142563670  bspathfinding/VelocityObstacle.cpp:189
namespace ns_VelocityObstacle_Polygon_CheckRay_bool {
static const float s_kfDenomEpsilon = 0.001f;

// Private: the shared headers do not define the engine's small-array allocator or its 120-byte size yet.
class BSTSmallArrayHeapAllocatorCore
{
public:
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[BUFFER_SIZE + 8];
    } ExtendedBuffer;
};

template <class T, unsigned int COUNT>
class BSTSmallArray : protected BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>::QBuffer())[index];
    }
};

namespace VelocityObstacle
{
    class Polygon
    {
    public:
        struct CheckRayResult
        {
            float fRetFirstIntersection;
            float fRetLastIntersection;
            unsigned int uiRetFirstIntersectionEdge;
            unsigned int uiRetLastIntersectionEdge;
            bool bRetFirstIntersectionSign;
            bool bRetLastIntersectionSign;
        };

        unsigned int CheckRay(const NiPoint3& arRayStart, const NiPoint3& arRayEnd, bool abPositiveOnly,
                              CheckRayResult& arResult) const;

    private:
        NiPoint3 BoundsMin;
        NiPoint3 BoundsMax;
        BSTSmallArray<NiPoint3, 10> Vertices;
    };

    // src: PC_PDB_2019 0x142563670
    unsigned int Polygon::CheckRay(const NiPoint3& arRayStart, const NiPoint3& arRayEnd, bool abPositiveOnly,
                                   CheckRayResult& arResult) const
    {
        unsigned int uiCrossings = 0;
        arResult.fRetFirstIntersection = FLT_MAX;
        arResult.bRetFirstIntersectionSign = true;
        arResult.bRetLastIntersectionSign = false;
        arResult.fRetLastIntersection = -FLT_MAX;

        for (unsigned int i = 0; i < Vertices.QSize() - 1; ++i)
        {
            const NiPoint3& arV0 = Vertices[i];
            const NiPoint3& arV1 = Vertices[i + 1];

            float fSide1 = (arRayStart.x - arV1.x) * (arRayEnd.y - arV1.y)
                         - (arRayEnd.x - arV1.x) * (arRayStart.y - arV1.y);
            float fSide0 = (arRayStart.x - arV0.x) * (arRayEnd.y - arV0.y)
                         - (arRayEnd.x - arV0.x) * (arRayStart.y - arV0.y);
            if (fSide0 * fSide1 <= 0.0f)
            {
                float fCross = (arV0.x - arRayStart.x) * (arV1.y - arRayStart.y)
                             - (arV1.x - arRayStart.x) * (arV0.y - arRayStart.y);
                if (fabsf(fCross - (fCross + fSide0 - fSide1)) > s_kfDenomEpsilon)
                {
                    float fT = fCross / (fCross - (fCross + fSide0 - fSide1));
                    if (!abPositiveOnly || fT >= 0.0f)
                    {
                        if (fT < arResult.fRetFirstIntersection)
                        {
                            arResult.fRetFirstIntersection = fT;
                            arResult.uiRetFirstIntersectionEdge = i;
                            arResult.bRetFirstIntersectionSign = fCross >= 0.0f;
                        }
                        if (fT > arResult.fRetLastIntersection)
                        {
                            arResult.fRetLastIntersection = fT;
                            arResult.uiRetLastIntersectionEdge = i;
                            arResult.bRetLastIntersectionSign = fCross >= 0.0f;
                        }
                        ++uiCrossings;
                    }
                }
            }
        }
        return uiCrossings;
    }
}
}   // namespace ns_VelocityObstacle_Polygon_CheckRay_bool

// @f4 0x142563bc0  bspathfinding/VelocityObstacle.cpp:315
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// The least squared length of a vector worth testing against the sphere (0.01; read-only data with no name in the
// symbol map).
extern const float real_3c23d70b;

namespace VelocityObstacle
{
    // src: PC_PDB_2019 (MovingSphere, 0x1C bytes: a sphere (centre and radius) moving at a velocity)
    struct MovingSphere
    {
        NiPoint3 kCenter;    // 0x00
        float fRadius;       // 0x0C
        NiPoint3 kVelocity;  // 0x10
    };

    // src: PC_PDB_2019 (ObstacleMovingSphere: the moving sphere to keep clear of)
    class ObstacleMovingSphere
    {
    public:
        bool CheckVelocity(const NiPoint3& arActorPos, const NiPoint3& arVector, float& arfRetFirstIntersection, float& arfRetLastIntersection) const;

        MovingSphere SphereData;   // 0x00
    };
}

// Whether moving from the actor's position along the vector (relative to the sphere's velocity) stays clear of the
// sphere; otherwise the first and last intersection times are returned (the first clamped to 0..last). For a vector
// too short to test, the times say only whether the actor overlaps the sphere now (in the plane) and false is returned.
// src: PC_PDB_2019 0x142563bc0
bool VelocityObstacle::ObstacleMovingSphere::CheckVelocity(const NiPoint3& arActorPos, const NiPoint3& arVector, float& arfRetFirstIntersection, float& arfRetLastIntersection) const
{
    bool bClear = false;
    if (arVector.x * arVector.x + arVector.y * arVector.y + arVector.z * arVector.z > real_3c23d70b)
    {
        const NiPoint3 kRelative = arActorPos + arVector - SphereData.kVelocity - arActorPos;
        bClear = BSNavmeshMath::RaySphereIntersection(arActorPos, kRelative, SphereData.kCenter, SphereData.fRadius, arfRetFirstIntersection, arfRetLastIntersection) == 0;
        if (!bClear)
        {
            bClear = arfRetLastIntersection < 0.0f;
            if (!bClear)
            {
                if (arfRetFirstIntersection > arfRetLastIntersection)
                    arfRetFirstIntersection = arfRetLastIntersection;
                else if (arfRetFirstIntersection < 0.0f)
                    arfRetFirstIntersection = 0.0f;
            }
        }
    }
    else
    {
        const float fDeltaX = arActorPos.x - SphereData.kCenter.x;
        const float fDeltaY = arActorPos.y - SphereData.kCenter.y;
        if (fDeltaX * fDeltaX + fDeltaY * fDeltaY > SphereData.fRadius * SphereData.fRadius)
            arfRetFirstIntersection = FLT_MAX;
        else
            arfRetFirstIntersection = 0.0f;
        arfRetLastIntersection = FLT_MAX;
    }
    return bClear;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1425643b0  bspathfinding/VelocityObstacle.cpp:774
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VelocityObstacle_Utilities_AddVerticesForCorner {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned (adds one item at the end, as the inlined adds show)
    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (index != (uint32_t)-1)
            new (static_cast<T*>(Allocator::data) + index) T(arItem);
        return index;
    }
    // src: reasoned (adds one item at the end without the failure check, as the first three inlined adds show)
    void PushBack(const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        new (static_cast<T*>(Allocator::data) + index) T(arItem);
    }
};

// src: PC_PDB_2019 BSScrapArray<T> (decorated name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// src: PC_PDB_2019 AngleSinCos (bspathfinding/anglesincos.h)
struct AngleSinCos {
    AngleSinCos() {}   // src: reasoned
    AngleSinCos(float afAngle) { fCos = cosf(afAngle); fSin = sinf(afAngle); }   // src: reasoned (cosf then sinf, as the calls show)
    AngleSinCos(float afCos, float afSin) { fCos = afCos; fSin = afSin; }        // src: reasoned
    // src: reasoned (angle sum)
    AngleSinCos operator+(const AngleSinCos& arOther) const {
        AngleSinCos result;   // src: reasoned
        result.fSin = fSin * arOther.fCos + fCos * arOther.fSin;
        result.fCos = fCos * arOther.fCos - fSin * arOther.fSin;
        return result;
    }
    // src: reasoned (angle difference)
    AngleSinCos operator-(const AngleSinCos& arOther) const {
        AngleSinCos result;   // src: reasoned
        result.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        result.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return result;
    }
    // src: reasoned (quadrant 0..3 counter-clockwise)
    int GetQuadrant() const {
        int q = 0;
        if (!(fSin >= 0.0f))
            q = 3;
        if (fCos >= 0.0f)
            return q;
        return q ^ 1;
    }
    // src: reasoned (compares by quadrant, then by sine)
    bool operator>(const AngleSinCos& arOther) const {
        int q = GetQuadrant();
        int qOther = arOther.GetQuadrant();
        if (q < qOther)
            return false;
        if (q == qOther) {
            if ((q == 0 || q == 3) && !(fSin > arOther.fSin))
                return false;
            if ((q == 1 || q == 2) && fSin >= arOther.fSin)
                return false;
        }
        return true;
    }
    void DivideBy2();   // src: PC_PDB_2019 (map 0x1424d52a0)

    float fCos;
    float fSin;
};

extern float DEG_45_VelocityObstacle;   // src: reasoned placeholder (45 degrees in radians, set by a startup initializer)

extern float AngleSinCos_fAngleSinCosDefaultToleranceC;   // src: reasoned placeholder (the smallest length the halving accepts, squared at use)

// src: reasoned (fast inverse square root, one Newton step)
inline float InvSqrtFast(float afValue)
{
    float fHalf = afValue * 0.5f;   // src: reasoned
    int iBits = *(int*)&afValue;    // src: reasoned
    iBits = 0x5f3759df - (iBits >> 1);
    afValue = *(float*)&iBits;
    afValue = afValue * (1.5f - fHalf * afValue * afValue);
    return afValue;
}

// src: PC_PDB_2019 AngleSinCos::DivideBy2 (map name of 0x1424d52a0), body from its disassembly
// @f4-second-body 0x1424d52a0
void AngleSinCos::DivideBy2()
{
    float fHalfCos = fCos + 1.0f;   // src: reasoned (cosine plus one: the half angle's unscaled cosine)
    float fHalfSin = fSin;          // src: reasoned (the half angle's unscaled sine)
    float fLenSq = fHalfSin * fHalfSin + fHalfCos * fHalfCos;   // src: reasoned (squared length to normalize)
    float fInv = InvSqrtFast(fLenSq);   // src: reasoned
    if (fInv >= AngleSinCos_fAngleSinCosDefaultToleranceC * AngleSinCos_fAngleSinCosDefaultToleranceC) {
        fCos = fInv * fHalfCos;
        fSin = fInv * fHalfSin;
    } else {
        fCos = 0.0f;
        fSin = 1.0f;
    }
}

namespace VelocityObstacle {
namespace Utilities {

// src: PC_PDB_2019 VelocityObstacle::Utilities::EdgeData
struct EdgeData {
    NiPoint3 Edge;
    float fLength;
    float finvLength;
    bool bZeroLength;
};

// src: PC_PDB_2019 0x1425643b0
void AddVerticesForCorner(const EdgeData& arPrevEdge, const NiPoint3& arCurrentvertLoc, const EdgeData& arNextEdge, float afOffset, BSScrapArray<NiPoint3>& arOutOffsetVerts)
{
    AngleSinCos prevAngle;   // src: reasoned (heading of the previous edge's outward side)
    AngleSinCos nextAngle;   // src: reasoned (heading of the next edge's outward side)
    if (!arPrevEdge.bZeroLength) {
        prevAngle.fSin = arPrevEdge.finvLength * arPrevEdge.Edge.y;   // Q14: sine first, as the register order shows
        prevAngle.fCos = -(arPrevEdge.finvLength * arPrevEdge.Edge.x);
        if (!arNextEdge.bZeroLength) {
            nextAngle.fSin = -(arNextEdge.finvLength * arNextEdge.Edge.y);   // Q14: sine first, as the register order shows
            nextAngle.fCos = arNextEdge.finvLength * arNextEdge.Edge.x;
        } else {
            nextAngle.fCos = -prevAngle.fSin;
            nextAngle.fSin = prevAngle.fCos;
        }
    } else {
        if (arNextEdge.bZeroLength)
            return;
        nextAngle.fSin = -(arNextEdge.finvLength * arNextEdge.Edge.y);   // Q14: sine first, as the register order shows
        nextAngle.fCos = arNextEdge.finvLength * arNextEdge.Edge.x;
        prevAngle.fCos = nextAngle.fSin;
        prevAngle.fSin = -nextAngle.fCos;
    }

    NiPoint3 prevOffset(prevAngle.fSin * afOffset, prevAngle.fCos * afOffset, 0.0f);   // src: reasoned
    NiPoint3 nextOffset(nextAngle.fSin * afOffset, nextAngle.fCos * afOffset, 0.0f);   // src: reasoned

    AngleSinCos prev45 = prevAngle + AngleSinCos(DEG_45_VelocityObstacle);           // src: reasoned
    AngleSinCos anglePI(3.14159265f);   // src: reasoned
    AngleSinCos prevBack;    // src: reasoned
    prevBack.fSin = prevAngle.fSin * anglePI.fCos - prevAngle.fCos * anglePI.fSin;
    prevBack.fCos = prevAngle.fCos * anglePI.fCos + prevAngle.fSin * anglePI.fSin;
    AngleSinCos toBack;   // src: reasoned
    toBack.fCos = prev45.fCos * prevBack.fCos + prev45.fSin * prevBack.fSin;
    toBack.fSin = prev45.fSin * prevBack.fCos - prev45.fCos * prevBack.fSin;
    AngleSinCos toNext = prev45 - nextAngle;   // src: reasoned
    if (toNext > toBack) {
        AngleSinCos deltaAngle = nextAngle - prevAngle;   // src: PC_PDB_2019 local deltaAngle
        deltaAngle.DivideBy2();
        AngleSinCos midAngle;   // src: reasoned
        midAngle.fSin = nextAngle.fSin * deltaAngle.fCos - nextAngle.fCos * deltaAngle.fSin;
        midAngle.fCos = nextAngle.fSin * deltaAngle.fSin + nextAngle.fCos * deltaAngle.fCos;
        arOutOffsetVerts.PushBack(arCurrentvertLoc + prevOffset);
        arOutOffsetVerts.PushBack(arCurrentvertLoc + NiPoint3(midAngle.fSin * afOffset, midAngle.fCos * afOffset, 0.0f));
        arOutOffsetVerts.PushBack(arCurrentvertLoc + nextOffset);
    } else {
        float fDet = nextAngle.fSin * prevAngle.fCos - nextAngle.fCos * prevAngle.fSin;   // src: reasoned
        if (fabsf(fDet) > 0.1f) {
            float fScale = afOffset / fDet;   // src: reasoned
            prevOffset = NiPoint3(prevAngle.fCos - nextAngle.fCos, nextAngle.fSin - prevAngle.fSin, prevOffset.z) * fScale;
        }
        arOutOffsetVerts.Add(arCurrentvertLoc + prevOffset);
    }
}

}
}
}   // namespace ns_VelocityObstacle_Utilities_AddVerticesForCorner
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1425655f0  bspathfinding/VelocityObstacle.cpp:1008
namespace ns_VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges_BSScrapArrayAllocator {
extern void ScrapHeap_Deallocate(ScrapHeap *, void *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(void *) throw();
struct Functor {
  const void *const *vtable;
  void *allocator;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[],
    *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[], *VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, Functor &, unsigned,
                          unsigned) throw();
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, Functor &, unsigned, unsigned,
                          unsigned) throw();
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, Functor &, unsigned,
                              unsigned) throw();
class BSScrapArrayAllocator {
public:
  ScrapHeap *heap;
  void *data;
  unsigned capacity;
  unsigned Capacity() const { return capacity; }
  void* Data() { return data; }
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacityAndFlags;
  union {
    void *heap;
    unsigned char local[N];
  };
  BSTSmallArrayHeapAllocator() : capacityAndFlags(0x80000000u) {}
  unsigned Capacity() const { return capacityAndFlags & 0x7fffffff; }
  void *Data() { return capacityAndFlags & 0x80000000 ? local : heap; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  void SetCapacity(unsigned n, const void *const *vtable) {
    Functor f = {vtable, this};
    BSTArrayBase_SetAllocSize(this, f, this->Capacity(), n, sizeof(T));
  }
  unsigned Grow(const void *const *vt) throw() {
    unsigned cap = this->Capacity();
    Functor f = {vt, this};
    unsigned idx = BSTArrayBase_AddUninitialized(this, f, cap, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return idx;
  }
};
template <class T>
class ScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~ScrapArray() {
    if (this->data) {
      BSScrapArrayAllocator_Deallocate(this);
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Reserve(unsigned n) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, f, n, sizeof(T));
  }
  static void operator delete(void *p) {
    ScrapHeap **block = static_cast<ScrapHeap **>(p) - 1;
    ScrapHeap_Deallocate(*block, block);
  }
};
struct VertHandle;
typedef ScrapArray<VertHandle> EdgeList;
struct Arena;
extern void BSTObjectArenaScrapAllocBase_ctor(void *) throw();
extern void BSTObjectArena_dtor_BSNavmesh(Arena *) throw();
struct Arena {
  void *heap, *head, **next, *tail, *free, *endValue, *firstValue;
  unsigned size;
  Arena() {
    BSTObjectArenaScrapAllocBase_ctor(this);
    head = 0;
    next = &head;
    tail = 0;
    free = 0;
    endValue = 0;
    firstValue = 0;
    size = 0;
  }
  ~Arena() { BSTObjectArena_dtor_BSNavmesh(this); }
};
struct EdgeVisitor;
extern void BSPathing_EdgeFoundVisitor_dtor(EdgeVisitor *) throw();
struct EdgeVisitor {
  const void *const *methods;
  ScrapArray<EdgeList *> *lists;
  Arena *meshes;
  NiPoint3 center;
  float radius;
  bool facingOnly;
  EdgeVisitor(ScrapArray<EdgeList *> &a, Arena &m, const NiPoint3 &p, float r)
      : methods(VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_vftable), lists(&a), meshes(&m), center(p), radius(r),
        facingOnly(true) {
    if (a.data)
      a.size = 0;
  }
  ~EdgeVisitor() { BSPathing_EdgeFoundVisitor_dtor(this); }
};
class BSPathing;
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void BSPathing_ForEachOpenEdgeWithinRadius(BSPathing *, BSPathingLocation &, float,
                          unsigned char, EdgeVisitor &) throw();
extern void VelocityObstacle_Utilities_OffsetEdgeList(const EdgeList &, float,
                          ScrapArray<NiPoint3> &) throw();
namespace VelocityObstacle {
static inline float Minimum(float a, float b) { return a < b ? a : b; }
static inline float Maximum(float a, float b) { return a > b ? a : b; }
class ObstaclePolygon {
public:
  NiPoint3 BoundsMin, BoundsMax;
  BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>> Vertices;
  unsigned eType;
  __forceinline ObstaclePolygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
      BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX), eType(1) {}
  __forceinline void AddVertex(const NiPoint3 &p) {
    BoundsMin.x = Minimum(p.x, BoundsMin.x);
    BoundsMax.x = Maximum(p.x, BoundsMax.x);
    BoundsMin.y = Minimum(p.y, BoundsMin.y);
    BoundsMax.y = Maximum(p.y, BoundsMax.y);
    BoundsMin.z = Minimum(p.z, BoundsMin.z);
    BoundsMax.z = Maximum(p.z, BoundsMax.z);
    unsigned idx = Vertices.Grow(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable);
    if (idx != ~0u)
      new (static_cast<NiPoint3 *>(Vertices.Data()) + idx) NiPoint3(p);
  }
};
} // namespace VelocityObstacle
namespace VelocityObstacle {
namespace Utilities {
template <class A>
bool DoBuildVOsFromNavmeshEdges(BSPathingLocation &, float, float,
                                BSTArray<ObstaclePolygon, A> &);
template <>
// src: PC_PDB_2019 0x1425655f0
bool DoBuildVOsFromNavmeshEdges<BSScrapArrayAllocator>(
    BSPathingLocation &arCenter, float afDist, float afOffset,
    BSTArray<ObstaclePolygon, BSScrapArrayAllocator>
        &arRetObstaclesA) {
  ScrapArray<EdgeList *> edgesA;
  edgesA.Reserve(32);
  Arena keepMeshesAroundA;
  EdgeVisitor buildEdgeListFunctor(edgesA, keepMeshesAroundA, arCenter.Location,
                                   afDist);
  BSPathing_ForEachOpenEdgeWithinRadius(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, arCenter, afDist, 3, buildEdgeListFunctor);
  arRetObstaclesA.SetCapacity(arRetObstaclesA.size + edgesA.size,
                              BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
  for (unsigned i = 0; i < edgesA.size; ++i) {
    ScrapArray<NiPoint3> verts;
    VelocityObstacle_Utilities_OffsetEdgeList(*edgesA[i], afOffset, verts);
    if (verts.size) {
      unsigned index = arRetObstaclesA.Grow(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
      if (index != ~0u)
        new (static_cast<ObstaclePolygon*>(arRetObstaclesA.Data()) + index) ObstaclePolygon;
      for (unsigned j = 0; j < verts.size; ++j) {
        const NiPoint3 &p = verts[j];
        static_cast<ObstaclePolygon*>(arRetObstaclesA.Data())[index].AddVertex(p);
      }
    }
  }
  bool found = edgesA.size != 0;
  for (unsigned i = 0; i < edgesA.size; ++i)
    delete edgesA[i];
  return found;
}
} // namespace Utilities
} // namespace VelocityObstacle
}   // namespace ns_VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges_BSScrapArrayAllocator
