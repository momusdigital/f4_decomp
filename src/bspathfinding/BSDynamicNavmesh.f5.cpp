// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTSingletonSDM.h"
#include "NiTransform.h"
#include "BSIntrusiveRefCounted.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include <math.h>
#include "TESForm.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint2.h"
#include <stdint.h>
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/TESChildCell.h"
#include "shared/BSTArrayIterator.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSNavmeshObstacleCoverData.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmesh.h"
#include "types/NavMesh.h"
#include "types/TESObjectCELL.h"
#include "types/hkRefCountedProperties.h"
#include "types/BSNavmeshObstacleUndoData.h"
#include "types/BSNavmeshClosedDoorInfo.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriangleDoorPortal.h"
#include "types/BSNavmeshWaypoint.h"
#include "types/BSNavmeshGrid.h"
#include "types/ScrapHeap.h"
#include "types/BSPathingCell.h"
#include "enums/BSContainer.h"

// @f4 0x1424d6c20  bspathfinding/BSDynamicNavmesh.cpp:758
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_AddNavmeshForObject {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const float real_40a00000;  // Five units of padding around the triangle bounds.
extern __declspec(thread) unsigned int etMemContextS;
extern unsigned __int64 appTimer_uiLastTime;

class MemoryContextScope {
public:
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

private:
    unsigned int uiPrevious;
};

static inline void SetRow(NiPoint4& row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static inline void AssignRow(NiPoint4& dest, const NiPoint4& src) {
    SetRow(dest, src.v.x, src.v.y, src.v.z, src.v.w);
}

static inline void AssignRotation(NiMatrix3& dest, const NiMatrix3& src) {
    for (int i = 0; i < 3; ++i)
        AssignRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

static inline void CopyRow(NiPoint4& dest, const NiPoint4& src) {
    dest.v.x = src.v.x;
    dest.v.y = src.v.y;
    dest.v.z = src.v.z;
    dest.v.w = src.v.w;
}

struct TransformedBounds {
    NiTransform Transform;
    NiPoint3 MinLocalPos, MaxLocalPos;
};

struct AxisBounds {
    NiPoint3 Min, Max;
};

namespace BSNavmeshMath {
class OrientedBoundingBox : public TransformedBounds {};
struct AxisAlignedBoundingBox {
    NiPoint3 Min, Max;
};
}

extern AxisBounds& ComputeWorldBoxBounds(AxisBounds& arResult, const TransformedBounds& arBounds);

template <class T>
inline T& GetAt(const BSTArray<T, BSTArrayHeapAllocator>& arArray, unsigned int auiIndex) {
    return static_cast<T*>(arArray.data)[auiIndex];
}

template <class T>
inline unsigned int Add(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arItem) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray);
    unsigned int uiIndex = arArray.AddUninitialized(functor, arArray.capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
        new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}


class BSNavmeshObstacleData : public NiRefObject {
public:
    BSNavmeshObstacleData();
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 16, true); }

    bhkNPCollisionObject* pColObj;
    BSNavmeshObstacleCoverData* spCoverData;
    NiPoint3A Center;
    NiPoint4 hkRot;
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin, OriginalMax;
    NiPoint3A BoxMin, BoxMax;
    NiPoint3A aabbMin, aabbMax;
    unsigned char remainder[0x50];
};






template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static void Release(T* apPtr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

static inline float NiMin(float a, float b) { return a < b ? a : b; }
static inline float NiMax(float a, float b) { return a > b ? a : b; }

template <class T>
inline T& GetAtP(BSTArray<T, BSTArrayHeapAllocator>* apArray, unsigned int auiIndex) {
    return static_cast<T*>(apArray->data)[auiIndex];
}

class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer> {
    class BuildThread;
public:
    struct OperationRecord {
        unsigned int uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spUndercutObstaclesA;
    };

    void AddNavmeshForObject(const TESObjectREFR* const apRef,
                             BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                             const BSNavmeshMath::OrientedBoundingBox& arBounds, unsigned char aLayer);

private:
    void CreateObstaclesForNavmeshUndercut(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                           const NiTransform& arTransform,
                                           BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& arOUTUndercutObstaclesA);

    struct PrecutActivationRecord;
    BSTArray<PrecutActivationRecord, BSTArrayHeapAllocator> PrecutTogglesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> NewNavmeshesToPrecutA;
    unsigned char ActivePrecutIDsA[0x30];
    BSTArray<OperationRecord, BSTArrayHeapAllocator> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// The array is the sole argument to the no-argument Add member.
extern unsigned int BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Add(BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>* self);

// src: PC_PDB_2019 0x1424d6c20
void DynamicNavmesh::AddNavmeshForObject(const TESObjectREFR* const apRef,
                                         BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                         const BSNavmeshMath::OrientedBoundingBox& arBounds, unsigned char aLayer) {
    MemoryContextScope context(74);
    const TESForm* pBaseObject = reinterpret_cast<const TESForm*>(apRef->data.pObjectReference);
    if (!pBaseObject)
        return;
    int eFormType = pBaseObject->cFormType;
    if (eFormType == 0x20 || eFormType == 0x29)
        return;
    if (arBounds.MaxLocalPos.z - arBounds.MinLocalPos.z >= 16.0f ||
        (arspNavmesh && arspNavmesh->Triangles.size > 0)) {
        unsigned int uiParentID = apRef->iFormID;
        BSAutoLock<BSSpinLock> lock(kUpdateOperationsLock);
        unsigned int uiIndex;
        unsigned int uiCount = OperationsA.size;
        for (uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
            if (static_cast<OperationRecord*>(OperationsA.data)[uiIndex].uiParentID == uiParentID)
                break;
        }
        BSTArray<OperationRecord, BSTArrayHeapAllocator>* pOps;
        if (uiIndex < uiCount) {
            pOps = &OperationsA;
        } else {
            pOps = &OperationsA;
            uiIndex = BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Add(pOps);
        }
        OperationRecord& rRecord = GetAtP(pOps, uiIndex);
        BSNavmeshMath::AxisAlignedBoundingBox aabb = {NiPoint3(FLT_MAX, FLT_MAX, FLT_MAX), NiPoint3(-FLT_MAX, -FLT_MAX, -FLT_MAX)};
        rRecord.uiParentID = uiParentID;
        rRecord.Layer = aLayer;
        AssignRotation(rRecord.Bounds.Transform.m_Rotate, arBounds.Transform.m_Rotate);
        rRecord.Bounds.Transform.m_Translate = arBounds.Transform.m_Translate;
        rRecord.Bounds.Transform.m_fScale = arBounds.Transform.m_fScale;
        rRecord.Bounds.MinLocalPos = arBounds.MinLocalPos;
        rRecord.Bounds.MaxLocalPos = arBounds.MaxLocalPos;
        rRecord.Bounds.MinLocalPos -= NiPoint3(5.0f, 5.0f, 5.0f);
        rRecord.Bounds.MaxLocalPos += NiPoint3(5.0f, 5.0f, 5.0f);
        if (arspNavmesh && arspNavmesh->Triangles.size > 0) {
            rRecord.spNavmeshToInject = arspNavmesh;
            int iTriangleCount = static_cast<unsigned short>(arspNavmesh->Triangles.size);
            for (unsigned short usTriangle = 0; usTriangle < iTriangleCount; ++usTriangle) {
                const BSNavmeshTriangle& rTriangle = GetAt(arspNavmesh->Triangles, usTriangle);
                for (int iVertex = 0; iVertex < 3; ++iVertex) {
                    const NiPoint3& rPoint = GetAt(arspNavmesh->Vertices, rTriangle.Vertices[iVertex]).Location;
                    if (rPoint.x < aabb.Min.x)
                        aabb.Min.x = rPoint.x;
                    if (rPoint.y < aabb.Min.y)
                        aabb.Min.y = rPoint.y;
                    if (rPoint.z < aabb.Min.z)
                        aabb.Min.z = rPoint.z;
                    if (rPoint.x > aabb.Max.x)
                        aabb.Max.x = rPoint.x;
                    if (rPoint.y > aabb.Max.y)
                        aabb.Max.y = rPoint.y;
                    if (rPoint.z > aabb.Max.z)
                        aabb.Max.z = rPoint.z;
                }
            }
            if (aabb.Max.z - aabb.Min.z >= 155.0f) {
                CreateObstaclesForNavmeshUndercut(arspNavmesh, arBounds.Transform, rRecord.spUndercutObstaclesA);
            } else {
                const float minPadding = -2.0f;
                NiPoint3 kBoxMin(aabb.Min.x - minPadding, aabb.Min.y - minPadding, aabb.Min.z - minPadding);
                NiPoint3 kBoxMax(aabb.Max.x - 2.0f, aabb.Max.y - 2.0f, aabb.Max.z - 2.0f);
                TransformedBounds obb;
                CopyRow(obb.Transform.m_Rotate.m_pEntry[0], arBounds.Transform.m_Rotate.m_pEntry[0]);
                CopyRow(obb.Transform.m_Rotate.m_pEntry[1], arBounds.Transform.m_Rotate.m_pEntry[1]);
                CopyRow(obb.Transform.m_Rotate.m_pEntry[2], arBounds.Transform.m_Rotate.m_pEntry[2]);
                obb.Transform.m_Translate = arBounds.Transform.m_Translate;
                obb.Transform.m_fScale = arBounds.Transform.m_fScale;
                obb.MinLocalPos = kBoxMin;
                obb.MaxLocalPos = kBoxMax;
                AxisBounds kWorldBounds;
                ComputeWorldBoxBounds(kWorldBounds, obb);
                NiPointer<BSNavmeshObstacleData> spObstacle(new BSNavmeshObstacleData);
                AssignRotation(spObstacle->Orientation, arBounds.Transform.m_Rotate);
                spObstacle->Center = arBounds.Transform.m_Translate;
                spObstacle->BoxMin = kBoxMin;
                spObstacle->BoxMax = kBoxMax;
                spObstacle->aabbMin = kWorldBounds.Min;
                spObstacle->aabbMax = kWorldBounds.Max;
                Add(rRecord.spUndercutObstaclesA, spObstacle);
            }
            aabb.Min += NiPoint3(-5.0f, -5.0f, -5.0f);
            aabb.Max += NiPoint3(real_40a00000, real_40a00000, real_40a00000);
            rRecord.Bounds.MinLocalPos.x = NiMin(aabb.Min.x, rRecord.Bounds.MinLocalPos.x);
            rRecord.Bounds.MinLocalPos.y = NiMin(aabb.Min.y, rRecord.Bounds.MinLocalPos.y);
            rRecord.Bounds.MinLocalPos.z = NiMin(aabb.Min.z, rRecord.Bounds.MinLocalPos.z);
            rRecord.Bounds.MaxLocalPos.x = NiMax(aabb.Max.x, rRecord.Bounds.MaxLocalPos.x);
            rRecord.Bounds.MaxLocalPos.y = NiMax(aabb.Max.y, rRecord.Bounds.MaxLocalPos.y);
            rRecord.Bounds.MaxLocalPos.z = NiMax(aabb.Max.z, rRecord.Bounds.MaxLocalPos.z);
        }
        rRecord.NavmeshBounds.Min = aabb.Min;
        rRecord.NavmeshBounds.Max = aabb.Max;
        LastModificationTime = static_cast<float>(appTimer_uiLastTime) * 0.001f;
        bNeedsBuild = true;
    }
}
}   // namespace ns_DynamicNavmesh_AddNavmeshForObject
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424d8740  bspathfinding/BSDynamicNavmesh.cpp:2510
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_PartitionNavmeshByNormal {
#define BSTARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (layout: BSTArray<T, Allocator> is the allocator followed by BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(data));
    }
    BSTArrayIterator<T> end()
    {
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(data) + size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// src: reasoned (navmesh triangle: three vertex indices, flags at +0x10)
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    uint32_t extraInfo;
    uint32_t flags;
    uint32_t coverFlags;
};

// src: reasoned (a navmesh vertex is its position)
struct BSNavmeshVertex {
    NiPoint3 location;
};

// src: reasoned (only the fields this function reads: the vertex and triangle arrays)
class NavMesh {
public:
    uint8_t unk00[0x38];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> triangles;
};

class BSNavmeshMath {
public:
    static float CalculateTriangleNormalAndArea(const NiPoint3& a, const NiPoint3& b, const NiPoint3& c, NiPoint3& normal);
};

class DynamicNavmesh {
public:
    struct NavmeshPartition {
        NiPoint3 Normal;
        NiPoint3 MinPos;
        NiPoint3 MaxPos;
    };
    void PartitionNavmeshByNormal(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                  float aMinPartitionCos, BSScrapArray<NavmeshPartition>& arOUTPartitions);
};

// Gamebryo's NiMath helpers, inlined by the game.
// @f4-second-body 0x1403132a0
inline float NiMin(float a, float b) { return a < b ? a : b; }
// @f4-second-body 0x140313290
inline float NiMax(float a, float b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1424d8740
void DynamicNavmesh::PartitionNavmeshByNormal(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh,
                                              float aMinPartitionCos, BSScrapArray<NavmeshPartition>& arOUTPartitions)
{
    NiPoint3 normal;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 1.0f;
    if (arOUTPartitions.data) {
        arOUTPartitions.Deallocate();
        arOUTPartitions.size = 0;
    }
    int triangleCount = static_cast<uint16_t>(arspNavmesh.pPtr->triangles.size);
    for (uint16_t i = 0; i < triangleCount; ++i) {
        const BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(arspNavmesh.pPtr->triangles.data)[i];
        bool excluded = (triangle.flags & 0x20) != 0;  // src: reasoned (flag bit 5 skips the triangle)
        if (excluded)
            continue;
        const NiPoint3& a = static_cast<BSNavmeshVertex*>(arspNavmesh.pPtr->vertices.data)[triangle.vertices[0]].location;
        const NiPoint3& b = static_cast<BSNavmeshVertex*>(arspNavmesh.pPtr->vertices.data)[triangle.vertices[1]].location;
        const NiPoint3& c = static_cast<BSNavmeshVertex*>(arspNavmesh.pPtr->vertices.data)[triangle.vertices[2]].location;
        BSNavmeshMath::CalculateTriangleNormalAndArea(a, b, c, normal);

        bool found = false;
        for (NavmeshPartition& partition : arOUTPartitions) {
            if (normal.x * partition.Normal.x + normal.y * partition.Normal.y + normal.z * partition.Normal.z >= aMinPartitionCos) {
                partition.MinPos.x = NiMin(partition.MinPos.x, NiMin(a.x, NiMin(b.x, c.x)));
                partition.MinPos.y = NiMin(partition.MinPos.y, NiMin(a.y, NiMin(b.y, c.y)));
                partition.MinPos.z = NiMin(partition.MinPos.z, NiMin(a.z, NiMin(b.z, c.z)));
                partition.MaxPos.x = NiMax(partition.MaxPos.x, NiMax(a.x, NiMax(b.x, c.x)));
                partition.MaxPos.y = NiMax(partition.MaxPos.y, NiMax(a.y, NiMax(b.y, c.y)));
                partition.MaxPos.z = NiMax(partition.MaxPos.z, NiMax(a.z, NiMax(b.z, c.z)));
                found = true;
                break;
            }
        }
        if (!found) {
            uint32_t index = arOUTPartitions.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOUTPartitions),
                                                              arOUTPartitions.capacity, sizeof(NavmeshPartition));
            NavmeshPartition& partition = static_cast<NavmeshPartition*>(arOUTPartitions.data)[index];
            partition.Normal = normal;
            partition.MinPos.x = NiMin(a.x, NiMin(b.x, c.x));
            partition.MinPos.y = NiMin(a.y, NiMin(b.y, c.y));
            partition.MinPos.z = NiMin(a.z, NiMin(b.z, c.z));
            partition.MaxPos.x = NiMax(a.x, NiMax(b.x, c.x));
            partition.MaxPos.y = NiMax(a.y, NiMax(b.y, c.y));
            partition.MaxPos.z = NiMax(a.z, NiMax(b.z, c.z));
        }
    }
}
}   // namespace ns_DynamicNavmesh_PartitionNavmeshByNormal
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424d8bf0  bspathfinding/BSDynamicNavmesh.cpp:2580
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_CreateObstaclesForNavmeshUndercut {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& aRhs) const { return pItem != aRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            new (&(*this)[uiIndex]) T(aItem);
        return uiIndex;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>)
template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};



// src: PC_PDB_2019 (BSNavmesh): Vertices at 0x10, Triangles at 0x28
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;      // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (NavMesh: the form, its cell link, then the navmesh at 0x28)
class NavMeshFormPart
{
public:
    virtual ~NavMeshFormPart();

    uint64_t unk08;   // meaning unknown
    uint64_t unk10;   // meaning unknown
    uint64_t unk18;   // meaning unknown
};

class NavMeshCellPart
{
public:
    virtual ~NavMeshCellPart();
};

class NavMesh : public NavMeshFormPart, public NavMeshCellPart, public BSNavmesh
{
};


// src: PC_PDB_2019 (BSNavmeshObstacleData, 336 bytes): the members used here
class BSNavmeshObstacleData : public NiRefObject
{
public:
    BSNavmeshObstacleData();

    bhkNPCollisionObject* pColObj;              // 0x10
    BSNavmeshObstacleCoverData* spCoverData;    // 0x18
    NiPoint3A Center;                           // 0x20
    NiPoint4 unk30;                             // meaning unknown
    NiPoint4 unk40;                             // meaning unknown
    NiPoint4 unk50;                             // meaning unknown
    NiPoint4 unk60;                             // meaning unknown
    NiMatrix3 Orientation;                      // 0x70
    NiPoint4 unkA0;                             // meaning unknown
    NiPoint4 unkB0;                             // meaning unknown
    NiPoint3A BoxMin;                           // 0xc0
    NiPoint3A BoxMax;                           // 0xd0
    NiPoint3A aabbMin;                          // 0xe0
    NiPoint3A aabbMax;                          // 0xf0
    NiPoint4 unk100;                            // meaning unknown
    NiPoint4 unk110;                            // meaning unknown
    NiPoint4 unk120;                            // meaning unknown
    NiPoint4 unk130;                            // meaning unknown
    NiPoint4 unk140;                            // meaning unknown
};

namespace BSNavmeshMath
{
// src: PC_PDB_2019 (BSNavmeshMath::OrientedBoundingBox)
class OrientedBoundingBox
{
public:
    NiTransform Transform;
    NiPoint3 Min;
    NiPoint3 Max;
};

// src: PC_PDB_2019 (BSNavmeshMath::AxisAlignedBoundingBox)
class AxisAlignedBoundingBox
{
public:
    AxisAlignedBoundingBox(const OrientedBoundingBox& arOBB);

    NiPoint3 Min;
    NiPoint3 Max;
};
}

inline void CopyTransform(NiTransform& kDest, const NiTransform& kSrc)
{
    for (int r = 0; r < 3; ++r)
    {
        kDest.m_Rotate.m_pEntry[r].v.x = kSrc.m_Rotate.m_pEntry[r].v.x;
        kDest.m_Rotate.m_pEntry[r].v.y = kSrc.m_Rotate.m_pEntry[r].v.y;
        kDest.m_Rotate.m_pEntry[r].v.z = kSrc.m_Rotate.m_pEntry[r].v.z;
        kDest.m_Rotate.m_pEntry[r].v.w = kSrc.m_Rotate.m_pEntry[r].v.w;
    }
    kDest.m_Translate.x = kSrc.m_Translate.x;
    kDest.m_Translate.y = kSrc.m_Translate.y;
    kDest.m_Translate.z = kSrc.m_Translate.z;
    kDest.m_fScale = kSrc.m_fScale;
}

class DynamicNavmesh
{
public:
    struct NavmeshPartition
    {
        NiPoint3 Normal;
        NiPoint3 MinPos;
        NiPoint3 MaxPos;
    };

private:
    void PartitionNavmeshByNormal(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, float afMinDot, BSScrapArray<NavmeshPartition>& arPartitionsA);
    void CreateObstaclesForNavmeshUndercut(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, const NiTransform& arTransform, BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& arOUTUndercutObstaclesA);
};

// src: PC_PDB_2019 0x1424d8bf0
void DynamicNavmesh::CreateObstaclesForNavmeshUndercut(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh, const NiTransform& arTransform, BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>& arOUTUndercutObstaclesA)
{
    if (!arspNavmesh || arspNavmesh->Triangles.size <= 0)
        return;

    BSScrapArray<NavmeshPartition> partitions;
    PartitionNavmeshByNormal(arspNavmesh, 0.96592581f, partitions);

    for (NavmeshPartition& kPartition : partitions)
    {
        NiPoint3 kExtent = kPartition.MaxPos - kPartition.MinPos;
        NiPoint3 kAlongX(0.0f, 1.0f, 0.0f);
        NiPoint3 kAlongY(1.0f, 0.0f, 0.0f);
        float fAlongX = fabsf(-kPartition.Normal.Cross(kAlongX).z);
        float fAlongY = fabsf(-kPartition.Normal.Cross(kAlongY).z);

        int iSlices = static_cast<int>(ceilf((fAlongX >= fAlongY ? kExtent.x * fAlongX : kExtent.y * fAlongY) * 0.03125f));
        if (iSlices < 1)
            iSlices = 1;
        float fStep = 1.0f / static_cast<float>(iSlices);
        float fStepX = fStep * kExtent.x;
        float fStepY = fStep * kExtent.y;

        int iCreated = 0;
        for (int i = 0; i < iSlices; ++i)
        {
            NiPoint3 kMin, kMax;
            if (fAlongX >= fAlongY)
            {
                kMin.y = kPartition.MinPos.y;
                kMax.y = kPartition.MaxPos.y;
                kMin.x = static_cast<float>(i) * fStepX + kPartition.MinPos.x;
                kMax.x = kMin.x + fStepX;
            }
            else
            {
                kMin.x = kPartition.MinPos.x;
                kMax.x = kPartition.MaxPos.x;
                kMin.y = static_cast<float>(i) * fStepY + kPartition.MinPos.y;
                kMax.y = kMin.y + fStepY;
            }

            kMin.z = FLT_MAX;
            kMax.z = -FLT_MAX;
            bool bFound = false;
            for (BSNavmeshVertex& kVert : arspNavmesh->Vertices)
            {
                const NiPoint3& kVertex = kVert.Location;
                if (kVertex.x >= kMin.x && kVertex.x <= kMax.x && kVertex.y >= kMin.y && kVertex.y <= kMax.y)
                {
                    if (kVertex.y == kMin.z) { if (kMin.z >= kVertex.z) kMin.z = kVertex.z; }
                    else { if (kMin.z >= kVertex.z) kMin.z = kVertex.z; }
                    kMax.z = kVertex.z;
                    bFound = true;
                }
            }

            if (bFound)
            {
                if (iCreated > 0)
                {
                    BSNavmeshObstacleData* pLast = arOUTUndercutObstaclesA[arOUTUndercutObstaclesA.size - 1];
                    if (pLast->BoxMin.z > kMax.z)
                        kMax.z = pLast->BoxMin.z;
                    else if (pLast->BoxMax.z < kMin.z)
                        kMin.z = pLast->BoxMax.z;
                }

                NiPointer<BSNavmeshObstacleData> spObstacle = new (MemoryManager::Instance().Allocate(sizeof(BSNavmeshObstacleData), 16, true)) BSNavmeshObstacleData;
                spObstacle->Orientation = arTransform.m_Rotate;
                spObstacle->Center = arTransform.m_Translate;

                kMin.x += 2.0f;
                kMin.y += 2.0f;
                kMin.z += 2.0f;
                kMax.x += -2.0f;
                kMax.y += -2.0f;
                kMax.z += -2.0f;
                spObstacle->BoxMin.x = kMin.x;
                spObstacle->BoxMin.y = kMin.y;
                spObstacle->BoxMin.z = kMin.z;
                spObstacle->BoxMax.x = kMax.x;
                spObstacle->BoxMax.y = kMax.y;
                spObstacle->BoxMax.z = kMax.z;

                BSNavmeshMath::OrientedBoundingBox obb;
                CopyTransform(obb.Transform, arTransform);
                obb.Min.x = kMin.x;
                obb.Min.y = kMin.y;
                obb.Min.z = kMin.z;
                obb.Max.x = kMax.x;
                obb.Max.y = kMax.y;
                obb.Max.z = kMax.z;
                BSNavmeshMath::AxisAlignedBoundingBox aabb(obb);
                spObstacle->aabbMin = aabb.Min;
                spObstacle->aabbMax = aabb.Max;

                arOUTUndercutObstaclesA.Add(spObstacle);
                ++iCreated;
            }
            else if (iCreated > 0)
            {
                NiPointer<BSNavmeshObstacleData>& spLast = arOUTUndercutObstaclesA[arOUTUndercutObstaclesA.size - 1];
                kMin.x += 2.0f;
                kMin.y += 2.0f;
                kMax.x += -2.0f;
                kMax.y += -2.0f;
                BSNavmeshObstacleData* pLast = spLast;
                if (kMin.x >= pLast->BoxMin.x)
                    kMin.x = pLast->BoxMin.x;
                if (kMin.y >= pLast->BoxMin.y)
                    kMin.y = pLast->BoxMin.y;
                kMin.z = pLast->BoxMin.z;
                if (kMax.x <= pLast->BoxMax.x)
                    kMax.x = pLast->BoxMax.x;
                if (kMax.y <= pLast->BoxMax.y)
                    kMax.y = pLast->BoxMax.y;
                kMax.z = pLast->BoxMax.z;
                pLast->BoxMin = kMin;
                pLast->BoxMax = kMax;

                BSNavmeshMath::OrientedBoundingBox obb;
                CopyTransform(obb.Transform, arTransform);
                obb.Min.x = kMin.x;
                obb.Min.y = kMin.y;
                obb.Min.z = kMin.z;
                obb.Max.x = kMax.x;
                obb.Max.y = kMax.y;
                obb.Max.z = kMax.z;
                BSNavmeshMath::AxisAlignedBoundingBox aabb(obb);
                spLast->aabbMin = aabb.Min;
                spLast->aabbMax = aabb.Max;
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_CreateObstaclesForNavmeshUndercut
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1424dc540  bspathfinding/BSDynamicNavmesh.cpp:1571
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_TessellateConnectableEdges {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline float BroadcastDot(__m128 v) { return _mm_shuffle_ps(v, v, 0).m128_f32[0]; }

// Packed operations load and store each point at a 16-byte boundary.
class __declspec(align(16)) NiPoint3ASSE : public NiPoint3A {
  public:
    NiPoint3ASSE() {}
    NiPoint3ASSE(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
    }
    NiPoint3ASSE(const NiPoint3ASSE& arPt) { _mm_store_ps(&x, _mm_load_ps(&arPt.x)); }
    NiPoint3ASSE& operator=(const NiPoint3ASSE& arPt) {
        _mm_store_ps(&x, _mm_load_ps(&arPt.x));
        return *this;
    }
    NiPoint3ASSE& operator*=(float afScalar) {
        _mm_store_ps(&x, _mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScalar)));
        return *this;
    }
    NiPoint3ASSE operator-(const NiPoint3ASSE& arPt) const {
        NiPoint3ASSE result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x)));
        return result;
    }
    NiPoint3ASSE operator+(const NiPoint3ASSE& arPt) const {
        NiPoint3ASSE result;
        _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x)));
        return result;
    }
    NiPoint3ASSE operator*(float afScalar) const {
        NiPoint3ASSE result(*this);
        result *= afScalar;
        return result;
    }
    __m128 DotSimd(const NiPoint3ASSE& arPt) const {
        __m128 prod = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x));
        __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
        prod = _mm_add_ss(prod, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        prod = _mm_add_ss(prod, yz);
        return prod;
    }
    __m128 SqrLengthSimd() const {
        __m128 prod = _mm_load_ps(&x);
        prod = _mm_mul_ps(prod, prod);
        __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
        prod = _mm_add_ss(prod, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        prod = _mm_add_ss(prod, yz);
        return prod;
    }
    float SqrLength() const { return SqrLengthSimd().m128_f32[0]; }
};

struct BSNavmeshVertex {
    BSNavmeshVertex(const NiPoint3& arLocation) : location(arLocation) {}
    NiPoint3 location;
};

struct BSNavmeshTriangle {
    bool IsDeleted() const { return ((triangleFlags >> 5) & 1) != 0; }
    unsigned short GetVertexIndex(unsigned int aiIndex) const { return vertices[aiIndex]; }
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class NavmeshArray : public BSTArray<T, Allocator> {
  public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    unsigned int QSize() const { return size; }
};

template <class T> class BSScrapArray : public NavmeshArray<T, BSScrapArrayAllocator> {
  public:
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    unsigned short AddVertex(const BSNavmeshVertex& aVertex);

    NavmeshArray<BSNavmeshVertex> Vertices;
    NavmeshArray<BSNavmeshTriangle> Triangles;
};


class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
  public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;

struct BSFastNavmeshTriangleHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangleIndex;
};
struct BSFastNavmeshEdgeHandle {
    BSFastNavmeshTriangleHandle Triangle;
    int iEdgeIndex;
};

// GatherOpenEdges has internal linkage and takes a mesh pointer and a scrap array by reference.
extern void GatherOpenEdges_BSTSmartPointer(const NavMeshPtr& arspNavmesh, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA,
                          unsigned short aStartTriIndex, unsigned short aEndTriIndex);

// Edge direction tolerance and maximum vertical separation.
extern const float real_3f7f069e;
static const float real_42000000 = 32.0f;

namespace DynamicNavmesh {
class BuildThread {
  private:
    void TessellateConnectableEdges(NavMeshPtr& arspNavmeshA, NavMeshPtr& arspNavmeshB, bool& arOUTTouchedA,
                                    bool& arOUTTouchedB);
    void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex,
                                        unsigned short aVertIndex,
                                        BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA);
};
} // namespace DynamicNavmesh

// Split only at an interior projection that clears both endpoints and lies near the other vertex.
static inline bool FindTessellationPoint(const NiPoint3ASSE& arPoint, const NiPoint3ASSE& arStart,
                                         const NiPoint3ASSE& arEnd, NiPoint3ASSE& arOut) {
    NiPoint3ASSE edge = arEnd - arStart;
    float t = BroadcastDot((arPoint - arStart).DotSimd(edge)) / _mm_cvtss_f32(edge.SqrLengthSimd());
    if (t > 0.0f && t < 1.0f) {
        NiPoint3ASSE closest = edge * t + arStart;
        if ((closest - arStart).SqrLength() > 25.0f && (closest - arEnd).SqrLength() > 25.0f &&
            fabs(closest.z - arPoint.z) < real_42000000 && (closest - arPoint).SqrXYLength() < 1024.0f) {
            arOut = closest;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x1424dc540
void DynamicNavmesh::BuildThread::TessellateConnectableEdges(NavMeshPtr& arspNavmeshA,
                                                             NavMeshPtr& arspNavmeshB, bool& arOUTTouchedA,
                                                             bool& arOUTTouchedB) {
    arOUTTouchedA = false;
    arOUTTouchedB = false;
    bool bDone;
    do {
        bDone = true;
        BSScrapArray<BSFastNavmeshEdgeHandle> openEdgesA;
        BSScrapArray<BSFastNavmeshEdgeHandle> openEdgesB;
        GatherOpenEdges_BSTSmartPointer(arspNavmeshA, openEdgesA, 0, 0xffff);
        GatherOpenEdges_BSTSmartPointer(arspNavmeshB, openEdgesB, 0, 0xffff);
        for (unsigned int a = 0; a < openEdgesA.QSize(); ++a) {
            const BSFastNavmeshEdgeHandle& edgeA = openEdgesA[a];
            const BSNavmeshTriangle& triA = arspNavmeshA->Triangles[edgeA.Triangle.usTriangleIndex];
            if (triA.IsDeleted())
                continue;
            const NiPoint3& a0 = arspNavmeshA->Vertices[triA.GetVertexIndex(edgeA.iEdgeIndex)].location;
            const NiPoint3& a1 =
                arspNavmeshA->Vertices[triA.GetVertexIndex((edgeA.iEdgeIndex + 1) % 3)].location;
            NiPoint3 dirA = a1 - a0;
            dirA.Unitize();
            for (unsigned int b = 0; b < openEdgesB.QSize(); ++b) {
                const BSFastNavmeshEdgeHandle& edgeB = openEdgesB[b];
                const BSNavmeshTriangle& triB = arspNavmeshB->Triangles[edgeB.Triangle.usTriangleIndex];
                if (triB.IsDeleted())
                    continue;
                const NiPoint3& b0 = arspNavmeshB->Vertices[triB.GetVertexIndex(edgeB.iEdgeIndex)].location;
                const NiPoint3& b1 =
                    arspNavmeshB->Vertices[triB.GetVertexIndex((edgeB.iEdgeIndex + 1) % 3)].location;
                NiPoint3 dirB = b1 - b0;
                dirB.Unitize();
                if (dirB.Dot(-dirA) < real_3f7f069e)
                    continue;
                NiPoint3ASSE newVertLoc;
                if (FindTessellationPoint(b0, a0, a1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshA;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, a, usNewVert, openEdgesA);
                    bDone = false;
                    arOUTTouchedA = true;
                    break;
                } else if (FindTessellationPoint(b1, a0, a1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshA;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, a, usNewVert, openEdgesA);
                    bDone = false;
                    arOUTTouchedA = true;
                    break;
                } else if (FindTessellationPoint(a0, b0, b1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshB;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, b, usNewVert, openEdgesB);
                    bDone = false;
                    arOUTTouchedB = true;
                } else if (FindTessellationPoint(a1, b0, b1, newVertLoc)) {
                    BSNavmesh* pNavmesh = arspNavmeshB;
                    BSNavmeshVertex newVert(newVertLoc);
                    unsigned short usNewVert = pNavmesh->AddVertex(newVert);
                    BreakEdgeAndUpdateOpenEdgeList(pNavmesh, b, usNewVert, openEdgesB);
                    bDone = false;
                    arOUTTouchedB = true;
                }
            }
        }
    } while (!bDone);
}
}   // namespace ns_DynamicNavmesh_BuildThread_TessellateConnectableEdges
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424de730  bspathfinding/BSDynamicNavmesh.cpp:150
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_DoPhysicsTrace {
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;


class hknpCollisionFilter;

struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits;
  hkUint8 m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  hkRefCountedProperties* m_properties;
  hknpShape(hkUint8 dispatchType, float radius) : m_properties(0) {
    m_numShapeKeyBits = 0;
    m_dispatchType = dispatchType;
    m_convexRadius = radius;
    m_userData = 0;
    m_flags = 0;
  }
};

template <class T> struct hkRelArray {
  hkUint16 m_size;
  hkUint16 m_offset;
  T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};

class hkcdVertex : public hkVector4f {};

class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
  hknpConvexShape(int numVertices, float radius) : hknpShape(1, radius) {
    m_flags |= 1;
    m_vertices.m_offset = 16;
    m_vertices.m_size = static_cast<hkUint16>(numVertices);
  }
  hkcdVertex *getVertices() { return m_vertices.begin(); }
  static __forceinline hknpConvexShape *createInPlace(int numVertices, float radius, void *buffer) {
    hknpConvexShape *shape = new (buffer) hknpConvexShape(numVertices, radius);
    shape->setMemorySizeAndFlags(0);
    return shape;
  }
};


struct hknpClosestPointsQuery : hknpCollisionQuery {
  hkPadSpu<const hknpShape *> m_shape;
  hkPadSpu<float> m_maxDistance;
  hkPadSpu<const hknpBody *> m_body;
  hknpClosestPointsQuery(const hknpShape *shape) : m_shape(shape), m_maxDistance(0.0f), m_body(0) {}
};

struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = hknpBodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  hknpClosestHitCollector() {}
};

class hknpAnyHitCollector : public hknpClosestHitCollector {
public:
  hknpAnyHitCollector() {
    m_hints = 1;
    m_hit.reset();
    m_hasHit = false;
  }
};

class hknpModifierManager {
public:
  char m_modifiersAndSolvers[0x5e8];
  hknpCollisionFilter *m_collisionFilter;
};


struct ReadAccessScope {
  hknpThreadSafetyCheck &check;
  ReadAccessScope(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccessScope() { check.releaseReadAccess(); }
};

class hknpWorld : public hkReferencedObject {
public:
  char m_managers[0x140];
  hknpModifierManager *m_modifierManager;
  char m_internals[0x538];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  void getClosestPoints(const hknpClosestPointsQuery &query, const hkTransformf &queryShapeTransform,
                        hknpCollisionQueryCollector *collector) const;
  hknpCollisionFilter *getCollisionFilter() const {
    ReadAccessScope access(m_threadSafetyCheck);
    return m_modifierManager->m_collisionFilter;
  }
};

class hknpBSWorld : public hknpWorld {};

extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);

class bhkWorld {
public:
  char worldState[96];
  hknpBSWorld *spWorldNP;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkWorldReadGuard {
  hknpBSWorld *world;
  int mode;

public:
  explicit bhkWorldReadGuard(hknpBSWorld *w) : mode(0) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = w;
      if (world)
        hknpBSWorld_markForRead(world);
    } else {
      world = 0;
      mode = 2;
    }
  }
  ~bhkWorldReadGuard() {
    if (world) {
      if (mode == 0)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

extern float fBS2HkScaleSC_BSDynamicNavmesh;

namespace {
// src: PC_PDB_2019 0x1424de730
bool DoPhysicsTrace(bhkWorld *apWorld, const NiPoint3 &arEdge0Vert0, const NiPoint3 &arEdge0Vert1,
                    const NiPoint3 &arEdge1Vert0, const NiPoint3 &arEdge1Vert1) {
  bool result = true;
  if (apWorld) {
    hknpBSWorld *world = apWorld->spWorldNP;
    NiPoint3 edge0 = arEdge0Vert1 - arEdge0Vert0;
    edge0.Unitize();
    NiPoint3 edge1 = arEdge1Vert1 - arEdge1Vert0;
    edge1.Unitize();
    edge0 = edge0 * 0.01f;
    edge0 = edge0 * 2.0f;
    edge1 = edge1 * 0.01f;
    edge1 = edge1 * 2.0f;
    const NiPoint3 lower(0.0f, 0.0f, 32.0f);
    const NiPoint3 upper(0.0f, 0.0f, 128.0f);
    NiPoint3 hullPoints[8] = {
        arEdge0Vert0 + lower + edge0, arEdge0Vert1 + lower - edge0, arEdge1Vert0 + lower + edge1,
        arEdge1Vert1 + lower - edge1, arEdge0Vert0 + upper + edge0, arEdge0Vert1 + upper - edge0,
        arEdge1Vert0 + upper + edge1, arEdge1Vert1 + upper - edge1,
    };
    __declspec(align(16)) char shapeBuffer[sizeof(hknpConvexShape) + 8 * sizeof(hkcdVertex)];
    hknpConvexShape *shape = hknpConvexShape::createInPlace(8, 0.01f, shapeBuffer);
    hkcdVertex *__restrict vertices = shape->getVertices();
    float scale = fBS2HkScaleSC_BSDynamicNavmesh;
    for (int i = 0; i < 8; ++i) {
      const NiPoint3 &point = hullPoints[i];
      hkcdVertex &vertex = vertices[i];
      vertex.m_quad.m128_f32[0] = point.x * scale;
      // Q14: Only the first vertex writes Z before Y in the unrolled loop.
      if (i == 0) {
        vertex.m_quad.m128_f32[2] = point.z * scale;
        vertex.m_quad.m128_f32[1] = point.y * scale;
      } else {
        vertex.m_quad.m128_f32[1] = point.y * scale;
        vertex.m_quad.m128_f32[2] = point.z * scale;
      }
      vertex.setInt24W(i);
    }
    hknpClosestPointsQuery query(shape);
    query.m_filterData.m_collisionFilterInfo = 0x60022;
    query.m_filter = world->getCollisionFilter();
    hknpAnyHitCollector collector;
    bhkWorldReadGuard lock(apWorld->spWorldNP);
    hkTransformf queryTransf;
    queryTransf.setIdentity();
    world->getClosestPoints(query, queryTransf, &collector);
    result = !collector.m_hasHit;
  }
  return result;
}
}
}   // namespace ns_DoPhysicsTrace
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424df160  bspathfinding/BSDynamicNavmesh.cpp:262
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_LinkCrossCellTriangleEdges {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the copy constructor, the destructor, the dereference and the arrow)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the index)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class template BSScrapArray over BSTArray with the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


// src: PDB 1.10.155 (the members at their offsets, the size, 0x18)
struct BSNavmeshTriangle
{
    bool GetFlag(unsigned int auiFlag) const { return (TriangleFlags >> auiFlag) & 1; }

    unsigned short Vertices[3];     // 00
    unsigned short Triangles[3];    // 06
    float fHeight;                  // 0c
    unsigned int TriangleFlags;     // 10
    unsigned char ucTraversalFlags; // 14
    unsigned char unknown015[0x3];
};



// src: PDB 1.10.155 (base, the destructor, virtual slot 1, the members at their offsets and CreatePortal, the size,
// 0x208; the members this function does not touch past the arrays are gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    void CreatePortal(const unsigned short ausTri, const unsigned int accumEdgeOnTri, BSNavmesh* apOtherNavmesh,
                      const unsigned short ausOtherTri, const unsigned int accumOtherEdgeOnTri);   // 0x1424ad350

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    unsigned char unknown0a0[0x30];
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;
    unsigned char unknown118[0x8];
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    unsigned char unknown138[0x90];
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
};


// src: PDB 1.10.155 (bases, the destructor, the overrides of the two bases' pure slots, the size, 0x230)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    virtual ~NavMesh();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;

    // src: PC_PDB_2019 0x14073dab0 (the navmesh's parent cell, resolved from the form reference at +0x208; the pack's
    // callee names call it NavMesh::GetSaveParentCell, the shared map has no name at this address)
    TESObjectCELL* GetParentCell() const;
};

namespace
{
    // src: reasoned name (the squared distance between two navmesh vertices)
    // Q14: the distances go through this inline helper with the difference in a named local; the same products
    // written in place give the game's code except for a swap of two xmm registers in the first distance.
    inline float GetSquaredDistance(const NiPoint3& arPt1, const NiPoint3& arPt2)
    {
        const NiPoint3 kDiff = arPt1 - arPt2;
        return kDiff * kDiff;
    }

    // src: PC_PDB_2019 0x1424df160
    void LinkCrossCellTriangleEdges(BSScrapArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> >& arspNavmeshes)
    {
        const unsigned int uiNavmeshCount = arspNavmeshes.size;
        for (unsigned int uiNavmesh = 0; uiNavmesh < uiNavmeshCount; ++uiNavmesh)
        {
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh = arspNavmeshes[uiNavmesh];
            TESObjectCELL* pParentCell = spNavmesh->GetParentCell();
            if (pParentCell)
            {
                const unsigned short usTriangleCount = static_cast<unsigned short>(spNavmesh->Triangles.size);
                for (unsigned short usTri = 0; usTri < usTriangleCount; ++usTri)
                {
                    BSNavmeshTriangle& tri = spNavmesh->Triangles[usTri];
                    if (!tri.GetFlag(5))
                    {
                        for (unsigned int uiVert = 0; uiVert < 3; ++uiVert)
                        {
                            if ((tri.TriangleFlags & (1u << uiVert)) == 0 && tri.Triangles[uiVert] == 0xffff)
                            {
                                const NiPoint3& ptVert1 = spNavmesh->Vertices[tri.Vertices[uiVert]].Location;
                                const NiPoint3& ptVert2 = spNavmesh->Vertices[tri.Vertices[(uiVert + 1) % 3]].Location;
                                bool bFound = false;
                                for (unsigned int uiOtherNavmesh = uiNavmesh + 1; uiOtherNavmesh < uiNavmeshCount && !bFound; ++uiOtherNavmesh)
                                {
                                    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spOtherNavmesh = arspNavmeshes[uiOtherNavmesh];
                                    if (pParentCell != spOtherNavmesh->GetParentCell())
                                    {
                                        const unsigned short usOtherTriangleCount = static_cast<unsigned short>(spOtherNavmesh->Triangles.size);
                                        for (unsigned short usOtherTri = 0; usOtherTri < usOtherTriangleCount && !bFound; ++usOtherTri)
                                        {
                                            BSNavmeshTriangle& otherTri = spOtherNavmesh->Triangles[usOtherTri];
                                            if (!otherTri.GetFlag(5))
                                            {
                                                for (unsigned int uiOtherVert = 0; uiOtherVert < 3 && !bFound; ++uiOtherVert)
                                                {
                                                    if ((otherTri.TriangleFlags & (1u << uiOtherVert)) == 0 && otherTri.Triangles[uiOtherVert] == 0xffff)
                                                    {
                                                        const NiPoint3& ptOtherVert1 = spOtherNavmesh->Vertices[otherTri.Vertices[uiOtherVert]].Location;
                                                        const NiPoint3& ptOtherVert2 = spOtherNavmesh->Vertices[otherTri.Vertices[(uiOtherVert + 1) % 3]].Location;
                                                        // 25.0f: the .rdata constant 0x142c5c8d8, the squared distance (5 units) under which two
                                                        // edge ends count as the same point
                                                        const float fDist1 = GetSquaredDistance(ptVert1, ptOtherVert1);
                                                        const float fDist2 = GetSquaredDistance(ptVert2, ptOtherVert2);
                                                        const float fDist3 = GetSquaredDistance(ptVert1, ptOtherVert2);
                                                        const float fDist4 = GetSquaredDistance(ptVert2, ptOtherVert1);
                                                        if ((fDist1 <= 25.0f && fDist2 <= 25.0f) ||
                                                            (fDist3 <= 25.0f && fDist4 <= 25.0f))
                                                        {
                                                            spNavmesh->CreatePortal(usTri, uiVert, spOtherNavmesh.pPtr, usOtherTri, uiOtherVert);
                                                            bFound = true;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_LinkCrossCellTriangleEdges
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424df8c0  bspathfinding/BSDynamicNavmesh.cpp:342
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSDynamicNavmesh_lambda_0ac9e295_operator_call {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


class TESObjectCELL : public TESForm {
public:
  int GetDataX() const;
  int GetDataY() const;
  bool IsBorderCell() const { return ((iFormFlags >> 13) & 1) != 0; }
};

struct BSNavmeshTriangle {
  bool IsDeleted() const { return ((triangleFlags >> 5) & 1) != 0; }
  unsigned short GetCoverCount() const {
    return (unsigned short)((triangleFlags >> 13) & 7);
  }
  void SetCoverCount(unsigned short ausCount) {
    if (ausCount > 7)
      ausCount = 7;
    triangleFlags =
        (triangleFlags & 0xffff1fff) | ((unsigned int)ausCount << 13);
  }

  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned int triangleFlags;
  char traversalFlags;
};

static __forceinline float NiMin(float a, float b) { return a < b ? a : b; }
static __forceinline float NiMax(float a, float b) { return a > b ? a : b; }

struct BSNavmeshVertex {
  NiPoint3 location;
  NiPoint2 XY() const {
    NiPoint2 pos = {location.x, location.y};
    return pos;
  }
};

template <class T, class Allocator>
class NavArray : public BSTArray<T, Allocator> {
public:
  T *begin() { return static_cast<T *>(this->data); }
  T &operator[](unsigned int i) { return static_cast<T *>(this->data)[i]; }
  unsigned int NewElement() {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    return AddUninitialized(functor, this->capacity, sizeof(T));
  }
  void Add(const T &arElement) {
    unsigned int index = NewElement();
    if (index != 0xffffffff)
      new (static_cast<T *>(this->data) + index) T(arElement);
  }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  long IncRefCount() {
    return _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned short GetOrCreateVertexAt(const NiPoint3 &arPosition,
                                     float afMaxError);
  unsigned short AddTriangle(const BSNavmeshTriangle &aTriangle);

  NavArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  NavArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  char navmeshData[0x1c8];
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
  // Construction skips a null allocation.
  static __forceinline void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  NavMesh();
  void SetParentCell(TESObjectCELL *apParentCell);
};

template <class T> class NavMeshPointer {
public:
  NavMeshPointer() : pObject(0) {}
  NavMeshPointer(const NavMeshPointer &arRhs) : pObject(arRhs.pObject) {
    if (pObject)
      pObject->IncRefCount();
  }
  ~NavMeshPointer() {
    if (pObject && pObject->DecRef() == 0)
      delete pObject;
  }
  void reset(T *apObject) {
    T *old = pObject;
    if (apObject != old) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (old && old->DecRef() == 0)
        delete old;
    }
  }
  T *operator->() const { return pObject; }
  bool operator!() const { return pObject == 0; }

  T *pObject;
};

struct ScatterEntry {
  unsigned short key;
  unsigned short value;
  ScatterEntry *pNext;
};

extern void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort(const unsigned short &arKey,
                          const unsigned short &arValue);
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue);

struct ScatterTable {
  bool BSTScatterTableKernel_SetAt_BSDynamicNavmesh(ScatterEntry *apTable, unsigned int auiHash,
                     const unsigned short &arKey, const unsigned short &arValue,
                     NoOpPreviousValueFunctor &arHandler);
  void BSTScatterTableBase_Rehash_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator();

  static __forceinline unsigned int HashKey(unsigned short ausKey) {
    unsigned int crc;
    BSCRC32_GenerateCRC_2(crc, ausKey, 0);
    return crc;
  }
  __forceinline void Clear() {
    if (pEntries) {
      ScatterEntry *e = pEntries;
      unsigned int n = uiSize;
      while (n) {
        --n;
        if (!e->pNext) {
          ++e;
          continue;
        }
        BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort(e->key, e->value);
        e->pNext = 0;
        ++e;
      }
      pScrapHeap->Deallocate(pEntries);
      pEntries = 0;
    }
    uiSize = 0;
    freeSlots = 0;
  }
  __forceinline ScatterEntry *Find(unsigned short ausKey) const {
    unsigned int hash = HashKey(ausKey);
    ScatterEntry *pResult = 0;
    if (pEntries) {
      ScatterEntry *e = &pEntries[hash & (uiSize - 1)];
      if (e && e->pNext) {
        do {
          if (e->key == ausKey) {
            pResult = e;
            break;
          }
          e = e->pNext;
        } while (e && e != pTerminator);
      }
    }
    return pResult;
  }
  __forceinline bool GetAt(unsigned short ausKey,
                           unsigned short &arValue) const {
    ScatterEntry *e = Find(ausKey);
    bool bFound = e != 0;
    if (bFound)
      arValue = e->value;
    return bFound;
  }
  __forceinline void SetAt(const unsigned short &arKey, unsigned int hash,
                           const unsigned short &arValue) {

    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_BSDynamicNavmesh(pEntries, hash, arKey, arValue, handler))
      BSTScatterTableBase_Rehash_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator();
  }

  unsigned int uiFlags;
  unsigned int uiSize;
  union {
    struct {
      unsigned int uiFree, uiLastFree;
    } counters;
    unsigned long long freeSlots;
  };
  ScatterEntry *pTerminator;
  ScrapHeap *pScrapHeap;
  ScatterEntry *pEntries;
};

struct VertexMap {
  void *allocator;
  ScatterTable table;
};

struct Closure {
  TESObjectCELL **ppParentCell;
  VertexMap *pVertexMap;
  NavMeshPointer<NavMesh> *pspOriginal;
  NavArray<NavMeshPointer<NavMesh>, BSScrapArrayAllocator> *pNewNavmeshes;
};

// The cell visitor receives four captures before the cell reference and returns
// a full word.
// src: PC_PDB_2019 0x1424df8c0
unsigned int BSDynamicNavmesh_lambda_0ac9e295_operator_call(const Closure *self, TESObjectCELL &arCurrentCell) {
  if (!arCurrentCell.IsBorderCell() && &arCurrentCell != *self->ppParentCell) {
    NavMeshPointer<NavMesh> spNewNavmesh;
    float fMinX = (float)(arCurrentCell.GetDataX() << 12);
    float fMinY = (float)(arCurrentCell.GetDataY() << 12);
    float fMaxX = fMinX + 4096.0f;
    float fMaxY = fMinY + 4096.0f;
    self->pVertexMap->table.Clear();
    for (unsigned short i = 0;; ++i) {
      if (i >=
          static_cast<unsigned short>((*self->pspOriginal)->Triangles.size))
        break;
      BSNavmeshTriangle &triangle = (*self->pspOriginal)->Triangles[i];
      if (triangle.IsDeleted())
        continue;
      unsigned short usverts[3];
      usverts[0] = triangle.vertices[0];
      usverts[1] = triangle.vertices[1];
      usverts[2] = triangle.vertices[2];
      const NiPoint2 p0 = (*self->pspOriginal)->Vertices[usverts[0]].XY();
      const NiPoint2 p1 = (*self->pspOriginal)->Vertices[usverts[1]].XY();
      const NiPoint2 p2 = (*self->pspOriginal)->Vertices[usverts[2]].XY();
      float fTriMinY = NiMin(p0.y, NiMin(p1.y, p2.y));
      float fTriMinX = NiMin(p0.x, NiMin(p1.x, p2.x));
      float fTriMaxY = NiMax(p0.y, NiMax(p1.y, p2.y));
      float fTriMaxX = NiMax(p0.x, NiMax(p1.x, p2.x));
      if (fTriMinX > fMaxX || fTriMaxX < fMinX || fTriMinY > fMaxY ||
          fTriMaxY < fMinY)
        continue;
      if (!spNewNavmesh) {
        spNewNavmesh.reset(new NavMesh);
        self->pNewNavmeshes->Add(spNewNavmesh);
        spNewNavmesh->SetParentCell(&arCurrentCell);
      }
      BSNavmeshTriangle newTri;
      const float height = triangle.height;
      const unsigned int triangleFlags = triangle.triangleFlags;
      newTri.traversalFlags = triangle.traversalFlags;
      newTri.height = height;
      newTri.triangleFlags = triangleFlags;
      newTri.SetCoverCount(newTri.GetCoverCount());
      newTri.triangles[0] = 0xffff;
      newTri.triangles[1] = 0xffff;
      newTri.triangles[2] = 0xffff;
      unsigned short newVertIndex[3];
      newVertIndex[0] = 0xffff;
      newVertIndex[1] = 0xffff;
      newVertIndex[2] = 0xffff;
      for (int j = 0; j < 3; ++j) {
        const unsigned short originalVertIndex = triangle.vertices[j];
        // Keep the index available while insertion takes the original by
        // reference.
        const unsigned short vertexIndex = originalVertIndex;
        if (!self->pVertexMap->table.GetAt(vertexIndex, newVertIndex[j])) {
          newVertIndex[j] = spNewNavmesh->GetOrCreateVertexAt(
              (*self->pspOriginal)->Vertices.begin()[vertexIndex].location,
              -1.0f);
          ScatterTable &map = self->pVertexMap->table;
          map.SetAt(originalVertIndex, ScatterTable::HashKey(vertexIndex),
                    newVertIndex[j]);
        }
      }
      newTri.vertices[0] = newVertIndex[0];
      newTri.vertices[1] = newVertIndex[1];
      newTri.vertices[2] = newVertIndex[2];
      spNewNavmesh->AddTriangle(newTri);
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_BSDynamicNavmesh_lambda_0ac9e295_operator_call
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424e02d0  bspathfinding/BSDynamicNavmesh.cpp:517
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_SnapPositionToWorld {
// The function-local static of SnapPositionToWorld, written out as the compiler generates it (guard bit and
// construction), because the checker binds only placeholders.
// SnapPositionToWorld copies the start position to the output, casts a shape in the world and raises the
// output height to the highest qualifying hit.
#define NIPOINT3A_SPECIAL_MEMBERS


class bhkWorld;
class BGSDefaultObject;

extern hkVector4f vHk2BSScaleSC_BSDynamicNavmesh;
extern BGSDefaultObject Workshop_MaterialTypeTerrain;
extern BGSDefaultObject Workshop_WorkshopPenetrationMaterialTypes;
extern unsigned __int64 customDecalLayerCollision_BSDynamicNavmesh; // customDecalLayerCollision, the function's own static value
extern int S10_BSDynamicNavmesh;             // the guard bit of that static



// src: PDB 1.10.155 (the scoped accessor and its reference member; access zero is the read access)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    uint8_t unknown000[0x38];
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;



// src: PDB 1.10.155 (the enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

// src: PDB 1.10.155 (the position, normal, fraction and body info members, the trailing gap named by its offset, the size, 0x60)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned __int64 unknown058; // the query type and hit result members, four bytes each, cleared by one zero store

    __forceinline hknpCollisionResult()
    {
        unknown058 = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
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
    }
};

// src: PDB 1.10.155 (base class, the hints and early-out members, the virtual slots in slot order, the size, 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}
    __forceinline hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (base class, the hits member, the size, 0x3f0)
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() {}
    __forceinline ~hknpAllHitsCollector() { reset(); } // the deleting copy inlines this body

    void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hits.clear(); }
    void addHit(const hknpCollisionResult& result);
    bool hasHit() const;
    __forceinline int getNumHits() const { return m_hits.getSize(); }
    __forceinline const hknpCollisionResult* getHits() const { return m_hits.begin(); }

private:
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

// src: PDB 1.10.155 (the shape member, the gaps named by their offsets, the size, 0x90)
struct hknpBody
{
    uint8_t unknown000[0x48];
    const hknpShape* m_shape;
    uint8_t unknown050[0x90 - 0x50];
};

// src: PDB 1.10.155 (the bodies member and the body getter, the gaps named by their offsets, the size, 0xc8)
struct hknpBodyManager
{
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.m_value]; }

    uint8_t unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (base class, the body manager and thread-safety members, the unchecked body getter, the gaps named by their offsets, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodyManager.getBody(bodyId);
    }

private:
    hknpBodyManager m_bodyManager;
    uint8_t unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t unknown06c8[0x8];
};

// src: PDB 1.10.155 (base class)
class hknpBSWorld : public hknpWorld
{
};

// src: PDB 1.10.155 (the behavior-world pointer member, the gap named by its offset)
class bhkWorld
{
public:
    uint8_t unknown000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

namespace DecalCaster
{
    enum CUSTOM_PICK
    {
        CUSTOM_PICK_ACTORS = 0,
        CUSTOM_PICK_BIPED = 1,
        CUSTOM_PICK_COUNT = 2
    };

    unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK aeCustomPick, bool abIgnoreActorRagdoll);
    unsigned int ShapeCast(bhkWorld* apWorld, const NiPoint3A& arFrom, const NiPoint3A& arTo, float afRadius,
                           hknpCollisionQueryCollector& arCollector, const unsigned __int64 aCustomCollideLayers);
}

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int aKey);
}

namespace Workshop
{
    bool IsMatchingMaterial(unsigned int aeMaterial, const BGSDefaultObject& arMaterialObject);
}

namespace
{

// src: PC_PDB_2019 0x1424e02d0
void SnapPositionToWorld(bhkWorld* apWorld, const NiPoint3A& arStartPos, const float afMaxZ, NiPoint3A& arOUTPos)
{
    arOUTPos = arStartPos;
    if (afMaxZ < arStartPos.z || !apWorld)
        return;

    hknpAllHitsCollector collector;
    collector.reset();

    NiPoint3A endPos;
    endPos.x = arStartPos.x;
    endPos.y = arStartPos.y;
    endPos.z = afMaxZ;

    unsigned __int64 customDecalLayerCollision;
    if ((S10_BSDynamicNavmesh & 1) == 0)
    {
        S10_BSDynamicNavmesh |= 1;
        customDecalLayerCollision =
            DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_ACTORS, true);
        customDecalLayerCollision_BSDynamicNavmesh = customDecalLayerCollision;
    }
    else
    {
        customDecalLayerCollision = customDecalLayerCollision_BSDynamicNavmesh;
    }

    DecalCaster::ShapeCast(apWorld, endPos, arStartPos, 0.1f, collector, customDecalLayerCollision);

    for (int i = 0; i < collector.getNumHits(); ++i)
    {
        const hknpCollisionResult& hit = collector.getHits()[i];
        TESObjectREFR* refr = TESHavokUtilities::FindBodyIdRef(*apWorld->spWorldNP, hit.m_hitBodyInfo.m_bodyId);
        if (!refr || !refr->IsCreated())
        {
            unsigned int material = bhkUtilFunctions::GetMaterialForShape(
                apWorld->spWorldNP->getBodyUnchecked(hit.m_hitBodyInfo.m_bodyId).m_shape, hit.m_hitBodyInfo.m_shapeKey);
            if (Workshop::IsMatchingMaterial(material, Workshop_MaterialTypeTerrain) ||
                Workshop::IsMatchingMaterial(material, Workshop_WorkshopPenetrationMaterialTypes))
            {
                hkVector4f maskedHit;
                // the scale vector is loaded aligned through its first component address and multiplied lane by lane
                maskedHit.m_quad = _mm_mul_ps(_mm_load_ps(vHk2BSScaleSC_BSDynamicNavmesh.getComponentAddress<0>()), hit.m_position.m_quad);
                float hitZ = maskedHit.getComponent<2>();
                arOUTPos.z = hitZ > arOUTPos.z ? hitZ : arOUTPos.z;
            }
        }
    }
}

} // namespace
}   // namespace ns_SnapPositionToWorld
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
