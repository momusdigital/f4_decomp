// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint2.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <new>
#include <atomic>
#include <emmintrin.h>
#include "shared/MovementMessage.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"

// @f4 0x14249f730  bspathfinding/BSPathingSolution.cpp:1606
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_SmoothHeights {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


namespace BSRandom
{
float Float0To1();
}

extern const float real_42800000;

// Construction, assignment and destruction all pass the location address first.
// The location layout declares only the data members.
extern BSPathingLocation *BSPathingLocation_ctor(BSPathingLocation *self);
extern BSPathingLocation *BSPathingLocation_ctor_2(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &arLoc);
extern bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation *self);
extern bool BSPathingLocation_GetNavMeshZRange(const BSPathingLocation *self, NiPoint2 &arOutTriangleRange);
extern void BSPathingLocation_SetLocation(BSPathingLocation *self, const NiPoint3 &arLocation);

class ScopedLocation : public BSPathingLocation
{
  public:
    const NiPoint3 &GetPosition() const { return Location; }
    void SetLocation(const NiPoint3 &pos) { BSPathingLocation_SetLocation(this, pos); }
    void Assign(const BSPathingLocation &loc) { BSPathingLocation_operator_assign(this, loc); }
    float DistanceSqrXYTo(const NiPoint3 &other) const
    {
        const NiPoint3 pos = GetPosition();
        const NiPoint3 delta = pos - other;
        return delta.SqrXYLength();
    }
    bool ResolveNavMeshInfo() { return BSPathingLocation_ResolveNavMeshInfo(this); }
    bool GetNavMeshZRange(NiPoint2 &range) const { return BSPathingLocation_GetNavMeshZRange(this, range); }
    ScopedLocation() { BSPathingLocation_ctor(this); }
    explicit ScopedLocation(const BSPathingLocation &arLoc) { BSPathingLocation_ctor_2(this, arLoc); }
    ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

class MovementMessage;
class BSPathingNode
{
  public:
    BSPathingLocation &GetLocation() { return Location; }
    BSPathingLocation Location; // 0x0
    MovementMessage* spActionAtNode;       // 0x30
    NiPoint3 Tangent;           // 0x38
};

class BSPathingStart
{
  public:
    const NiPoint3 &GetPosition() const { return Location.Location; }
    BSPathingLocation Location; // 0x0
    float Tangent;              // 0x30
};

class BSPathingGoal
{
  public:
    const BSPathingLocation &GetLocation() const { return Location; }
    NiPoint3 TargetPoint;         // 0x0
    float fTargetAngleTolerance;  // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;                // 0x40
    float fGoalRadius;            // 0x44
    float fNormalizedSpeedAtGoal; // 0x48
};

class BSPathingLockData;
class BSPathingActorAttributes
{
  public:
    float GetHeight() const { return fHeight; }
    float GetFloatHeight() const { return fFloatHeight; }
    bool CanFly() const { return (ucTraversalFlags >> 1) & 1; }
    float fRadius;                  // 0x0
    float fHeight;                  // 0x4
    float fFloatHeight;             // 0x8
    BSPathingLockData* spLockData;               // 0x10
    unsigned int uiData;            // 0x18
    unsigned char ucTraversalFlags; // 0x1c
};

class BSPathingRequest
{
  public:
    virtual ~BSPathingRequest();
    float GetStartHeight() const { return GetStart().GetPosition().z; }
    const BSPathingLocation &GetGoalLocation() const { return GetGoal().GetLocation(); }
    bool IsGoalHeightFixed() const { return (GetGoalLocation().uiClientData & 0x10) != 0; }
    float GetFloatHeight() const { return GetAttributes().GetFloatHeight(); }
    float GetHalfHeight() const { return GetAttributes().GetHeight() * 0.5f; }
    bool CanFly() const { return GetAttributes().CanFly(); }
    const BSPathingGoal &GetGoal() const { return Goal; }
    const BSPathingStart &GetStart() const { return Start; }
    const BSPathingActorAttributes &GetAttributes() const { return ActorAttributes; }
    long iRefCount;                           // 0x8
    BSPathingStart Start;                     // 0x10
    BSPathingGoal Goal;                       // 0x48
    char Restrictions[0x18];                  // 0x98
    char SearchParameters[0x10];              // 0xb0
    BSPathingActorAttributes ActorAttributes; // 0xc0
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
  public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
    T *GetData() { return static_cast<T *>(this->QBuffer()); }
    T &GetAt(uint32_t index) { return GetData()[index]; }
    T &operator[](uint32_t auiIndex) { return GetAt(auiIndex); }
    bool SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != size && auiSize > this->QAllocSize())
        {
            bool bAllocated;
            if (!this->QAllocSize())
                bAllocated = this->Allocate(auiSize, sizeof(T));
            else
                bAllocated = this->Reallocate(auiSize, size, 0, 0, sizeof(T));
            if (!bAllocated)
                return false;
        }
        size = auiSize;
        return true;
    }
};

class BSPathingCellManager
{
  public:
    virtual void CellManagerSlot00();
    virtual void CellManagerSlot01();
    virtual void CellManagerSlot02();
    virtual void CellManagerSlot03();
    virtual void CellManagerSlot04();
    virtual void CellManagerSlot05();
    virtual void CellManagerSlot06();
    virtual void CellManagerSlot07();
    virtual void CellManagerSlot08();
    virtual float GetHeight(const BSPathingLocation &arLocation);
};
extern BSPathingCellManager *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

inline float FloorHeight(const BSPathingLocation &location, bool canFly)
{
    return canFly ? -FLT_MAX : BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetHeight(location);
}
inline float NiMax(float afA, float afB)
{
    return afA > afB ? afA : afB;
}
inline float NiMin(float afA, float afB)
{
    return afA < afB ? afA : afB;
}
inline float NiClamp(float afValue, float afMin, float afMax)
{
    return afValue > afMax ? afMax : (afValue < afMin ? afMin : afValue);
}
struct SmoothingData
{
    void SetHeight(float height) { fHeight = height; }
    void SetMinHeight(float low) { fMinHeight = low; }
    void SetMaxHeight(float high) { fMaxHeight = high; }
    void SetDistance(float distance) { fDistance = distance; }
    float Distance() const { return fDistance; }
    float LimitToRange(float height) const
    {
        const float low = MinHeight() > height ? MinHeight() : height;
        return low < MaxHeight() ? low : MaxHeight();
    }
    float Height() const { return fHeight; }
    float MinHeight() const { return fMinHeight; }
    float MaxHeight() const { return fMaxHeight; }
    float fHeight;    // 0x0
    float fMinHeight; // 0x4
    float fMaxHeight; // 0x8
    float fDistance;  // 0xc
};

class BSPathingSolution
{
  public:
    BSPathingNode *GetNodes() { return static_cast<BSPathingNode *>(CurrentPathingNodes.QBuffer()); }
    BSPathingNode &Node(uint32_t index) { return GetNodes()[index]; }
    BSPathingLocation &GetNodeLocation(uint32_t index) { return Node(index).GetLocation(); }
    unsigned int GetNodeCount() const { return CurrentPathingNodes.size; }
    void SmoothHeights(const BSPathingRequest *apRequest);

    long iRefCount;                                                     // 0x0
    char VirtualPathingNodes[0x80];                                     // 0x8
    int iFirstLoadedVirtualNodeIndex;                                   // 0x88
    int iLastLoadedVirtualNodeIndex;                                    // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes; // 0x90
    float fGoalRadius;                                                  // 0xa8
    bool bIncompletePath;                                               // 0xac
    bool bRequestGoalUnused;                                            // 0xad
};

// src: PC_PDB_2019 0x14249f730
void BSPathingSolution::SmoothHeights(const BSPathingRequest *apRequest)
{
    const unsigned int uiNodeCount = GetNodeCount();
    const int iNodeCount = uiNodeCount;
    const bool bCanFly = apRequest->CanFly();
    const float fFloatHeight = apRequest->GetFloatHeight();
    const float fHalfHeight = apRequest->GetHalfHeight();
    if (iNodeCount >= 2)
    {
        const float fStartHeight = apRequest->GetStartHeight();
        const BSPathingLocation &rGoalLoc = apRequest->GetGoalLocation();
        const NiPoint3 goalPos = rGoalLoc.Location;
        NiPoint3 lastPos = goalPos;
        const NiPoint3 rLastNodePos = GetNodeLocation(iNodeCount - 1).Location;
        const float fEndDistSqr = (goalPos - rLastNodePos).SqrXYLength();
        const int iCount = fEndDistSqr > 0.0001f ? iNodeCount + 1 : iNodeCount;

        BSScrapArray<SmoothingData> smoothingDataA;
        smoothingDataA.SetSize(iCount);

        float fTotalDistance = 0.0f;
        for (int i = iCount - 1; i >= 0; --i)
        {
            SmoothingData &rData = smoothingDataA[i];
            ScopedLocation currentLoc;
            currentLoc.Assign(i >= iNodeCount ? rGoalLoc : GetNodeLocation(i));
            const NiPoint3 currentPos = currentLoc.GetPosition();
            rData.SetHeight(currentPos.z);
            float fMinHeight = FloorHeight(currentLoc, bCanFly);
            fTotalDistance += (lastPos - currentPos).XYLength();
            rData.SetDistance(fTotalDistance);
            lastPos = currentPos;
            fMinHeight = NiMax(fMinHeight, currentPos.z);
            fMinHeight += fFloatHeight;
            currentLoc.ResolveNavMeshInfo();
            NiPoint2 navMeshZRange;
            currentLoc.GetNavMeshZRange(navMeshZRange);
            if (navMeshZRange.x + fFloatHeight > fMinHeight)
                fMinHeight = navMeshZRange.x + fFloatHeight;
            float fMaxHeight = navMeshZRange.y;
            if (fMaxHeight < FLT_MAX)
            {
                fMaxHeight -= fHalfHeight;
                fMaxHeight = NiMax(fMinHeight, fMaxHeight);
                rData.SetMinHeight(fMinHeight);
            }
            else
            {
                fMaxHeight = FLT_MAX;
                rData.SetMinHeight(fMinHeight);
            }
            rData.SetMaxHeight(fMaxHeight);
        }

        if (fTotalDistance > 0.0f)
        {
            smoothingDataA[0].SetHeight(fStartHeight);
            const float fInvDistance = 1.0f / fTotalDistance;
            const float fHeightDelta = goalPos.z + fFloatHeight - fStartHeight;
            for (int i = 1; i < iCount - 1; ++i)
            {
                SmoothingData &rData = smoothingDataA[i];
                const float fHeight = (1.0f - fInvDistance * rData.Distance()) * fHeightDelta + fStartHeight;
                rData.SetHeight(rData.LimitToRange(fHeight));
            }
        }

        {
            ScopedLocation endLoc(GetNodeLocation(iNodeCount - 1));
            NiPoint3 endPos = endLoc.GetPosition();
            SmoothingData &rData = smoothingDataA[iCount - 1];
            if (apRequest->IsGoalHeightFixed())
            {
                endPos.z = goalPos.z;
            }
            else
            {
                endPos.z = NiClamp(endPos.z, rData.MinHeight(), rData.MaxHeight());
            }
            rData.SetHeight(endPos.z);
            endLoc.SetLocation(endPos);
            BSPathingLocation_operator_assign(&GetNodeLocation(iNodeCount - 1), endLoc);
        }

        for (int iPass = 0; iPass < 10; ++iPass)
        {
            for (int i = 1; i < iCount - 1; ++i)
            {
                SmoothingData &rData = smoothingDataA[i];
                const float fAverage = (smoothingDataA[i - 1].Height() + smoothingDataA[i + 1].Height()) * 0.5f;
                rData.SetHeight(rData.LimitToRange(fAverage));
            }
        }

        BSPathingLocation *pLastLoc = 0;
        BSPathingLocation *pEditLoc = 0;
        BSPathingLocation *pNextLoc = iNodeCount > 0 ? &GetNodeLocation(0) : 0;
        for (int i = 0; i < iNodeCount; ++i)
        {
            pLastLoc = pEditLoc;
            pEditLoc = pNextLoc;
            pNextLoc = i < iNodeCount - 1 ? &GetNodeLocation(i + 1) : 0;
            if (pEditLoc)
            {
                ScopedLocation editLoc(*pEditLoc);
                SmoothingData &rData = smoothingDataA[i];
                NiPoint3 editPos = editLoc.GetPosition();
                if (pLastLoc)
                {
                    const float fRandom = BSRandom::Float0To1();
                    ScopedLocation lastLoc(*pLastLoc);
                    float fDistanceSqr = lastLoc.DistanceSqrXYTo(editPos);
                    if (pNextLoc)
                    {
                        ScopedLocation nextLoc(*pNextLoc);
                        fDistanceSqr = NiMin(fDistanceSqr, nextLoc.DistanceSqrXYTo(editPos));
                    }
                    // The same zero bounds the scale and disables random vertical displacement.
                    const float fFloor = _mm_cvtss_f32(_mm_setzero_ps());
                    const float fScale = NiClamp((sqrtf(fDistanceSqr) - real_42800000) * 0.015625f, fFloor, 1.0f);
                    editPos.z =
                        NiMin(fScale * fRandom * fFloor * fFloatHeight + rData.Height(), rData.MaxHeight());
                }
                else
                {
                    editPos.z = NiMin(NiMax(rData.fHeight, rData.fMinHeight), rData.fMaxHeight);
                }
                editLoc.SetLocation(editPos);
                BSPathingLocation_operator_assign(pEditLoc, editLoc);
            }
        }
    }
    else if (iNodeCount > 0)
    {
        BSPathingLocation *pEditLoc = &GetNodeLocation(0);
        ScopedLocation editLoc(*pEditLoc);
        NiPoint3 editPos = editLoc.GetPosition();
        float fMinHeight = FloorHeight(editLoc, bCanFly);
        fMinHeight = NiMax(fMinHeight, editPos.z);
        fMinHeight += fFloatHeight;
        NiPoint2 navMeshZRange;
        editLoc.GetNavMeshZRange(navMeshZRange);
        if (navMeshZRange.x + fFloatHeight > fMinHeight)
            fMinHeight = navMeshZRange.x + fFloatHeight;
        float fMaxHeight = navMeshZRange.y;
        if (fMaxHeight < FLT_MAX)
        {
            fMaxHeight -= fHalfHeight;
            fMaxHeight = NiMax(fMinHeight, fMaxHeight);
        }
        else
        {
            fMaxHeight = FLT_MAX;
        }
        const float fHeight = NiClamp(editPos.z, fMinHeight, fMaxHeight);
        editPos.z = fHeight;
        editLoc.SetLocation(editPos);
        BSPathingLocation_operator_assign(pEditLoc, editLoc);
    }
}
}   // namespace ns_BSPathingSolution_SmoothHeights
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1424a0280  bspathfinding/BSPathingSolution.cpp:1788
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_SpliceStart {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The aligned point of the path finding code: 16 bytes, the three coordinates and a pad. The shared NiPoint3A has
// no alignment and no SqrLength, so this unit keeps its own until the shared one carries them (src: PC_PDB_2019 layout).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }

    // The square length through SSE: the square of all four lanes, then the horizontal sum of the first three.
    float SqrLength() const
    {
        __m128 kVector = _mm_load_ps((const float*)this);
        kVector = _mm_mul_ps(kVector, kVector);
        __m128 kShuffle = _mm_shuffle_ps(kVector, kVector, _MM_SHUFFLE(2, 1, 2, 1));
        kVector = _mm_add_ss(kVector, kShuffle);
        kShuffle = _mm_shuffle_ps(kShuffle, kShuffle, _MM_SHUFFLE(1, 1, 1, 1));
        return _mm_cvtss_f32(_mm_add_ss(kVector, kShuffle));
    }

    unsigned char pad000c[0x4];
};

struct BSTSmartPointerIntrusiveRefCount;
class BSPathingCell;
class BSNavmeshInfo;

// The intrusive smart pointer, as the path finding code uses it (src: PC_PDB_2019 layout: the pointer, 0x8)
template <class TTarget, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    TTarget* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    TTarget* pPtr;
};

// The dynamic array over an allocator, with the members SpliceStart needs (src: PC_PDB_2019 layout: the allocator
// block, then the element count at 0x10)
template <class TItem, class TArrayAllocator>
class BSTArray : protected TArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            TArrayAllocator::Deallocate();
            size = 0;
        }
    }

    // Q14: forced inline, as the game's code has it at the call site; the release barrier (no code of its own) is
    // what keeps the allocator functor's destructor after BSTArrayBase::InsertUninitialized, as in the game's code.
    __forceinline bool InsertUninitialized(unsigned int auiIndex)
    {
        bool bResult;
        {
            BSTArrayAllocatorFunctor<TArrayAllocator> kFunctor(this);
            bResult = BSTArrayBase::InsertUninitialized(kFunctor, this->QBuffer(), this->QAllocSize(), auiIndex, sizeof(TItem));
        }
        std::atomic_thread_fence(std::memory_order_release);
        return bResult;
    }

    inline bool Insert(unsigned int auiIndex, const TItem& arItem)
    {
        bool bInserted = InsertUninitialized(auiIndex);
        if (bInserted)
        {
            TItem* pDestination = &(*this)[auiIndex];
            if (pDestination)
                new (pDestination) TItem(arItem);
        }

        return bInserted;
    }

    unsigned int QSize() const { return size; }

    TItem& operator[](unsigned int auiIndex) { return static_cast<TItem*>(this->QBuffer())[auiIndex]; }
    const TItem& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 layout: the small array, 0x80 (its block is the shared BSTSmallArrayHeapAllocator<112>)
template <class TItem, unsigned int uiElementCount>
class BSTSmallArray : public BSTArray<TItem, BSTSmallArrayHeapAllocator<uiElementCount * sizeof(TItem)> >
{
};

// src: PC_PDB_2019 layout: the scrap heap array
template <class TItem>
class BSScrapArray : public BSTArray<TItem, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 layout (0x30): the location, the mesh it lies on and the cell it belongs to
class BSPathingLocation
{
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arHintLoc);
    ~BSPathingLocation();
    bool GetIsValid() const;

    NiPoint3 Location;
    uint8_t unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[0x4];
};

// src: PC_PDB_2019 layout (0x38): a node of the virtual path and the action to run there
class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};

// src: PC_PDB_2019 layout (0x48): a node of the path
class BSPathingNode
{
public:
    BSPathingNode(const BSPathingLocation& arLocation, const NiPoint3& arTangent);
    BSPathingNode(const BSPathingNode& arOther);
    ~BSPathingNode();

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 layout (0xb0): a path
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    bool ComputeLocationFromParameter(float afCurrentSplineParameter, NiPoint3A& arOutLoc) const;
    bool FindTangentOnPath(float afCurrentParameter, NiPoint3& arReturnTangent) const;
    void SpliceStart(const float afSplicePoint, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPreviousSolution, const bool aLockGoalTangent);

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    uint8_t unknown0ae[0x2];
};

// src: PC_PDB_2019: the path finding singleton's interface SpliceStart needs
class BSPathing
{
public:
    bool ComputePathTangents(BSPathingSolution& arPath, const bool abLockStartTangent, const bool abLockGoalTangent) const;
};

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern "C" const float real_45800000; // 0x142c5bf78

// Q14: the difference of a point and an aligned point, through a copy of the first one; the statement order
// (x, y, then z after the first two differences) is the one the game's code compiles from.
inline NiPoint3A PathingPointDifference(const NiPoint3& arA, const NiPoint3A& arB)
{
    NiPoint3A copy;
    NiPoint3A result;
    copy.x = arA.x;
    copy.y = arA.y;
    result.x = copy.x - arB.x;
    result.y = copy.y - arB.y;
    copy.z = arA.z;
    result.z = copy.z - arB.z;
    return result;
}

// src: PC_PDB_2019 0x1424a0280
void BSPathingSolution::SpliceStart(const float afSplicePoint, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPreviousSolution, const bool aLockGoalTangent)
{
    unsigned int uiInsertIndex = (unsigned int)floorf(afSplicePoint);
    if (arspPreviousSolution && uiInsertIndex < arspPreviousSolution->CurrentPathingNodes.QSize())
    {
        NiPoint3A newNodePos;
        if (arspPreviousSolution->ComputeLocationFromParameter(afSplicePoint, newNodePos))
        {
            BSScrapArray<BSPathingNode*> insertNodes;
            const BSPathingNode* pPreviousNode = &arspPreviousSolution->CurrentPathingNodes[uiInsertIndex];
            if (pPreviousNode && pPreviousNode->Location.GetIsValid())
            {
                bool bInsertPreviousNode = true; // Q14: whether the previous node is inserted (the PDB lists no such local)
                if (PathingPointDifference(pPreviousNode->Location.Location, newNodePos).SqrLength() >= real_45800000)
                {
                    BSPathingLocation newNodeLocation(newNodePos, pPreviousNode->Location);
                    if (newNodeLocation.GetIsValid())
                    {
                        NiPoint3A tangent;
                        arspPreviousSolution->FindTangentOnPath(afSplicePoint, tangent);
                        BSPathingNode newNode(newNodeLocation, tangent);
                        if (CurrentPathingNodes.InsertUninitialized(0))
                        {
                            BSPathingNode* pDestination = &CurrentPathingNodes[0];
                            if (pDestination)
                                new (pDestination) BSPathingNode(newNode);
                        }
                    }
                    else
                    {
                        bInsertPreviousNode = false;
                    }
                }

                if (bInsertPreviousNode)
                {
                    CurrentPathingNodes.Insert(0, *pPreviousNode);
                    BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->ComputePathTangents(*this, true, aLockGoalTangent);
                }
            }
        }
    }
}
}   // namespace ns_BSPathingSolution_SpliceStart
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424a0550  bspathfinding/BSPathingSolution.cpp:1841
namespace ns_BSPathingSolution_TrimPath_float {
extern const NiPoint3 NiPoint3_ZERO;

class BSPathingLocation {
public:
  NiPoint3 Location;
  BSNavmeshInfo* pNavMesh;
  void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;

  BSPathingLocation() {}
  BSPathingLocation(const BSPathingLocation &);
  ~BSPathingLocation();
};

extern BSPathingLocation *BSPathingLocation_ctor_NiPoint3(BSPathingLocation *, const NiPoint3 &,
                                        const BSPathingLocation &);

class MovementMessage;
class BSPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage* spActionAtNode;
  NiPoint3 Tangent;
  float pad;
};

class BSPathingSpline {
public:
  NiPoint3 cubic, quadratic, linear, origin, displacement;
  float inversePlanarLengthSquared;
  BSPathingSpline()
      : cubic(NiPoint3_ZERO), quadratic(NiPoint3_ZERO), linear(NiPoint3_ZERO),
        origin(NiPoint3_ZERO), displacement(NiPoint3_ZERO),
        inversePlanarLengthSquared(FLT_MAX) {}
  void SetKeys(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
               const NiPoint3 &, bool);
  void FindTangentOnSpline(float, NiPoint3 &) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void Remove(unsigned aiIndex, unsigned aiHowMany);
  template <class P0, class P1> unsigned Add(P0, P1);
};

class BSPathingSolution {
public:
  char header[8];
  char VirtualPathingNodes[0x88];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void TrimPath(float afParameter);
};

// src: PC_PDB_2019 0x1424a0550
void BSPathingSolution::TrimPath(float afParameter) {
  float whole = static_cast<float>(static_cast<int>(afParameter));
  float lower = whole - 1.0f;
  unsigned index = static_cast<int>(afParameter - whole < 0.0f ? lower : whole);
  if (index + 1 >= CurrentPathingNodes.size)
    return;
  BSPathingNode *nodes = static_cast<BSPathingNode *>(CurrentPathingNodes.data);
  BSPathingNode &a = nodes[index];
  BSPathingNode &b = nodes[index + 1];
  BSPathingSpline spline;
  spline.SetKeys(a.Location.Location, a.Tangent, b.Location.Location, b.Tangent, false);
  float t = afParameter - static_cast<float>(index);
  NiPoint3 p = ((spline.cubic * t + spline.quadratic) * t + spline.linear) * t;
  if (spline.inversePlanarLengthSquared != FLT_MAX)
    p.z = (p.x * spline.displacement.x + p.y * spline.displacement.y) * spline.displacement.z * spline.inversePlanarLengthSquared;
  p.x += spline.origin.x;
  p.y += spline.origin.y;
  p.z += spline.origin.z;
  NiPoint3 location = p;
  NiPoint3 tangent;
  spline.FindTangentOnSpline(t, tangent);
  CurrentPathingNodes.Remove(index + 1, CurrentPathingNodes.size - index - 1);
  BSPathingNode *after = static_cast<BSPathingNode *>(CurrentPathingNodes.data);
  BSPathingLocation node;
  BSPathingLocation *made = BSPathingLocation_ctor_NiPoint3(&node, location, after[index].Location);
  CurrentPathingNodes.Add(*made, tangent);
}
}   // namespace ns_BSPathingSolution_TrimPath_float
