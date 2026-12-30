// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <climits>
#include <float.h>
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <atomic>
#include <cstdint>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xlocale>
#include "shared/ArrayCount.h"
#include "shared/Factory.h"
#include "shared/InitializedOwner.h"
#include "shared/PathPoint.h"
#include "shared/MovementMessage.h"
#include "shared/BSPathingSolution.h"
#include "shared/ScatterEntry.h"
#include "BSFixedString.h"
#include "fields/BSPathingSolution.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingNode.h"
#include "enums/BSCRC32.h"

// @f4 0x14249c410  bspathfinding/BSPathingSolution.cpp:65
namespace ns_BSPathingSolution_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* pThis);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pThis);

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

struct BSTSmallArrayStub {
    unsigned int uiCapacity;
    unsigned int pad0;
    void* data[14];
    BSTArrayBase base;
    BSTSmallArrayStub() : uiCapacity(0x80000000) {
        BSTArrayBase_ctor(&base);
    }
};

struct BSTArrayStub {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayStub() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTSmallArrayStub VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArrayStub CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    BSPathingSolution();
};

// src: PC_PDB_2019 0x14249c410
BSPathingSolution::BSPathingSolution()
    : iFirstLoadedVirtualNodeIndex(-1)
    , iLastLoadedVirtualNodeIndex(-1)
    , fGoalRadius(-1.0f)
    , bIncompletePath(false)
    , bRequestGoalUnused(false)
{
}
}   // namespace ns_BSPathingSolution_ctor

// @f4 0x14249c480  bspathfinding/BSPathingSolution.cpp:71
namespace ns_BSPathingSolution_ctor_2 {
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};


class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSPathingSolution(const BSPathingSolution& arPath);

    void CopyTo(BSPathingSolution* apPath) const;

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249c480
BSPathingSolution::BSPathingSolution(const BSPathingSolution& arPath)
{
    arPath.CopyTo(this);
}
}   // namespace ns_BSPathingSolution_ctor_2

// @f4 0x14249c4f0  bspathfinding/BSPathingSolution.cpp:77
namespace ns_BSPathingSolution_dtor {
// Destructor of a container record (name unknown): shuts it down (BSPathingSolution_Clear), destroys its array of 0x48-byte
// entries (+0x90; each by BSPathingNode_dtor), then its member at +8 (BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_dtor).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Entry
{
    ~Entry() throw() { BSPathingNode_dtor(); }
    void BSPathingNode_dtor() throw();

    char unk00[0x48];
};

struct EntryArray
{
    ~EntryArray() throw()
    {
        Entry* item = (Entry*)allocator.data;
        if (item) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Entry();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Member
{
    ~Member() throw() { BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_dtor(); }
    void BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_dtor() throw();

    char unk00[0x88];
};

struct Container
{
    ~Container();
    void BSPathingSolution_Clear() throw();

    void* unk00;                   // 00
    Member member;        // 08
    EntryArray entries;   // 90
};

Container::~Container()
{
    BSPathingSolution_Clear();
}
}   // namespace ns_BSPathingSolution_dtor

// @f4 0x14249c6f0  bspathfinding/BSPathingSolution.cpp:1256
namespace ns_BSPathingSolution_Write {
struct BSPathingStreamWrite
{
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void WriteCount(uint32_t value);
    virtual void WriteUInt(uint32_t value);
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void WriteBool(bool value);
};

struct Entry
{
    uint64_t unk00[9];
};

void BSPathingNode_Write(Entry* entry, BSPathingStreamWrite* writer) throw();
void BSPathingNode_dtor(Entry* entry) throw();
void BSPathingStream_Trait_Write_BSVirtualPathingNode(BSPathingStreamWrite* writer, void* header) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

class ScrapHeap;
struct BSScrapArrayAllocator
{
    void Deallocate() throw();
    ScrapHeap* heap;
    Entry* data;
    uint32_t capacity;
};

struct EntryArray
{
    Entry* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

struct ScrapEntryArray : BSScrapArrayAllocator
{
    BSTArrayBase base;
};

struct BSPathingSolution
{
    void* vtable;
    uint64_t header;
    uint64_t pad10[15];
    uint32_t iFirstLoadedVirtualNodeIndex;
    uint32_t iLastLoadedVirtualNodeIndex;
    EntryArray entries;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    void BSPathingSolution_Write(BSPathingStreamWrite& writer);
};

void BSPathingSolution::BSPathingSolution_Write(BSPathingStreamWrite& arStream)
{
    BSPathingStream_Trait_Write_BSVirtualPathingNode(&arStream, &header);
    arStream.WriteUInt(iFirstLoadedVirtualNodeIndex);
    arStream.WriteUInt(iLastLoadedVirtualNodeIndex);
    uint32_t count = entries.size;
    arStream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingNode_Write(&entries.data[i], &arStream);
    arStream.WriteFloat(fGoalRadius);
    arStream.WriteBool(bIncompletePath);
    arStream.WriteBool(bRequestGoalUnused);

    ScrapEntryArray temp;
    temp.heap = 0;
    temp.data = 0;
    temp.capacity = 0;
    BSTArrayBase_ctor(&temp.base);
    uint32_t extraCount = temp.base.size;
    arStream.WriteCount(extraCount);
    for (uint32_t i = 0; i < extraCount; ++i)
        BSPathingNode_Write(&temp.data[i], &arStream);
    if (temp.data)
    {
        Entry* e = temp.data;
        uint32_t n = temp.base.size;
        if (n)
        {
            uint64_t i = n;
            do
            {
                BSPathingNode_dtor(e);
                ++e;
            } while (--i);
        }
        temp.Deallocate();
        temp.base.size = 0;
    }
    BSTArrayBase_dtor(&temp.base);
}
}   // namespace ns_BSPathingSolution_Write

// @f4 0x14249c860  bspathfinding/BSPathingSolution.cpp:104
namespace ns_BSPathingSolution_GetType {
extern int icrc_BSPathingSolution;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingSolution_GetType()
{
    if (icrc_BSPathingSolution == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_BSPathingSolution, "BSPathingSolution", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_BSPathingSolution;
}
}   // namespace ns_BSPathingSolution_GetType

// @f4 0x14249c8a0  bspathfinding/BSPathingSolution.cpp:111
extern int icrc_BSPathingSolution;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingSolution_GetClassType()
{
    if (icrc_BSPathingSolution == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_BSPathingSolution, "BSPathingSolution", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_BSPathingSolution;
}

// @f4 0x14249ca00  bspathfinding/BSPathingSolution.cpp:1479
namespace ns_BSPathingSolution_IsValid {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void GetType() = 0;
    virtual void Write() = 0;
    virtual void Read() = 0;
    virtual void FixupNumericID() = 0;
    virtual void IsEqual() = 0;
    virtual void GetSpace() = 0;
    virtual void GetBhkWorld() = 0;
    virtual void QValid() = 0;
    virtual void QAttached() = 0;
    virtual void QLoaded() = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& cell) const = 0;
};

class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell>& GetCell() const;

private:
    unsigned char locationData[0x38];
};

class BSVirtualPathingNode : public BSPathingLocation {
public:
    bool IsVirtualTeleportDoorNode() const;
};

class BSPathingSolution {
public:
    bool IsValid() const;

private:
    uintptr_t pathingBase;
    unsigned virtualNodeCapacity;
    union {
        BSVirtualPathingNode* allocatedNodes;
        BSVirtualPathingNode localNodes[2];
    };
    unsigned virtualNodeCount;
    unsigned pathState;
    unsigned detailStart;
    unsigned detailEnd;
    BSTArrayHeapAllocator detailedNodesStorage;
    BSTArrayBase detailedNodes;

    const BSVirtualPathingNode& VirtualNode(unsigned i) const
    {
        return (virtualNodeCapacity & 0x80000000 ? localNodes : allocatedNodes)[i];
    }
};

// src: PC_PDB_2019 0x14249ca00
bool BSPathingSolution::IsValid() const
{
    bool valid = virtualNodeCount > 1;
    if (valid) {
        if (detailStart != UINT_MAX && detailEnd != UINT_MAX)
            valid = detailedNodes.size > 1;
        for (unsigned i = 0; i < virtualNodeCount - 1; ++i) {
            if (!valid)
                break;
            if (!VirtualNode(i).IsVirtualTeleportDoorNode()) {
                valid = VirtualNode(i).GetCell() && VirtualNode(i + 1).GetCell() &&
                        VirtualNode(i).GetCell()->IsInSameSpace(VirtualNode(i + 1).GetCell());
            }
        }
    }
    return valid;
}
}   // namespace ns_BSPathingSolution_IsValid

// @f4 0x14249cb80  bspathfinding/BSPathingSolution.cpp:1287
namespace ns_BSPathingSolution_SetLoadedVirtualNodeIndices {
class BSPathingSolution;
// src: reasoned - stores two dwords at +0x88/+0x8c
void BSPathingSolution_SetLoadedVirtualNodeIndices(BSPathingSolution* self, int aiFirst, int aiLast)
{
    *(unsigned int *)&((fields::BSPathingSolution *)self)->iFirstLoadedVirtualNodeIndex = aiFirst;
    *(unsigned int *)&((fields::BSPathingSolution *)self)->iLastLoadedVirtualNodeIndex = aiLast;
}
}   // namespace ns_BSPathingSolution_SetLoadedVirtualNodeIndices

// @f4 0x14249cba0  bspathfinding/BSPathingSolution.cpp:121
namespace ns_BSPathingSolution_ComputeVirtualPathLength {
// Reasoned: BSPathingSolution_ComputeVirtualPathLength_uint over all but the last point (count at 0x80), or 0 with fewer than two.
struct BSPathingSolution
{
    float BSPathingSolution_ComputeVirtualPathLength_uint(uint32_t first, uint32_t last);
    float BSPathingSolution_ComputeVirtualPathLength();

    uint8_t  unk00[0x80];
    uint32_t VirtualPathingNodes_iSize; // 0x80
};

float BSPathingSolution::BSPathingSolution_ComputeVirtualPathLength()
{
    uint32_t n = VirtualPathingNodes_iSize;
    if (n > 1)
        return BSPathingSolution_ComputeVirtualPathLength_uint(0, n - 1);
    return 0.0f;
}
}   // namespace ns_BSPathingSolution_ComputeVirtualPathLength

// @f4 0x14249d2e0  bspathfinding/BSPathingSolution.cpp:1583
namespace ns_BSPathingSolution_ComputeTotalPathLength {
// BSTSmallArray<BSVirtualPathingNode,2>: only the element count (at +0x78 inside the array) is used here
struct VirtualNodeArray
{
    uint32_t size() const { return uiSize; }

    char pad00[0x78];
    uint32_t uiSize;        // 0x78
    char pad7c[4];
};

class BSPathingSolution
{
public:
    float ComputeTotalPathLength() const;
    float ComputeVirtualPathLength(unsigned int auiStart, unsigned int auiEnd) const;
    float ComputeVirtualDistanceBetweenParameters(float afStart, float afEnd) const;
    float ComputeDetailedPathLength() const;

    void* pad00;                                        // BSIntrusiveRefCounted
    VirtualNodeArray VirtualPathingNodes;     // 0x08
    int iFirstLoadedVirtualNodeIndex;                   // 0x88
    int iLastLoadedVirtualNodeIndex;                    // 0x8c
};

// src: PC_PDB_2019 0x14249d2e0
float BSPathingSolution::ComputeTotalPathLength() const
{
    uint32_t uiCount = VirtualPathingNodes.size();
    if (uiCount != 0)
    {
        int iFirst = iFirstLoadedVirtualNodeIndex;
        if (iFirst >= 0 && iFirst < (int)uiCount)
        {
            int iLast = iLastLoadedVirtualNodeIndex;
            if (iLast >= 0 && iLast < (int)uiCount)
            {
                float fStart = ComputeVirtualDistanceBetweenParameters(0.0f, (float)iFirst);
                float fDetailed = ComputeDetailedPathLength();
                return ComputeVirtualDistanceBetweenParameters((float)iLastLoadedVirtualNodeIndex, (float)(VirtualPathingNodes.size() - 1))
                    + (fDetailed + fStart);
            }
        }
        return ComputeVirtualPathLength(0, uiCount - 1);
    }
    return 0.0f;
}
}   // namespace ns_BSPathingSolution_ComputeTotalPathLength

// @f4 0x14249d410  bspathfinding/BSPathingSolution.cpp:655
namespace ns_BSPathingSolution_ComputeDistanceBetweenParameters {
struct HermiteSegment {
  PathPoint cubic, quadratic, linear, origin, displacement;
  float inversePlanarLengthSquared;
  void BSPathingSpline_ctor();
  void BSPathingSpline_SetKeys_NiPoint3(const PathPoint &, const PathPoint &, const PathPoint &,
                     const PathPoint &, bool);
  float BSPathingSpline_ApproxLength(float start, float end, unsigned steps) const;
};
struct PathKnot {
  PathPoint position;
  unsigned char knotData[44];
  PathPoint tangent;
  float parameter;
};
struct BSPathingSolution {
  unsigned char pathData[0x90];
  BSTArrayHeapAllocator storage;
  BSTArrayBase knots;
  PathKnot *points() const { return static_cast<PathKnot *>(storage.data); }
  const PathKnot *at(unsigned index) const { return &points()[index]; }
  void setup(HermiteSegment &curve, unsigned index) const {
    const PathKnot &a = *at(index);
    const PathKnot &b = *at(index + 1);
    curve.BSPathingSpline_SetKeys_NiPoint3(a.position, a.tangent, b.position, b.tangent, false);
  }
  float BSPathingSolution_ComputeDistanceBetweenParameters(float start, float end) const;
};

float BSPathingSolution::BSPathingSolution_ComputeDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const {
  float result;
  if (knots.size && afGoalParameter - afStartParameter > 0.0001f) {
    unsigned first = static_cast<unsigned>(afStartParameter);
    unsigned last = static_cast<unsigned>(afGoalParameter - 0.0001f);
    HermiteSegment spline;
    if (first == last) {
      spline.BSPathingSpline_ctor();
      setup(spline, first);
      result = spline.BSPathingSpline_ApproxLength(afStartParameter - first, afGoalParameter - first, 2);
    } else {
      spline.BSPathingSpline_ctor();
      setup(spline, first);
      result = spline.BSPathingSpline_ApproxLength(afStartParameter - first, 1.0f, 2);
      setup(spline, last);
      result += spline.BSPathingSpline_ApproxLength(0.0f, afGoalParameter - last, 2);
      for (unsigned i = first + 1; i < last; ++i) {
        setup(spline, i);
        result += spline.BSPathingSpline_ApproxLength(0.0f, 1.0f, 2);
      }
    }
  } else {
    result = 0.0f;
  }
  return result;
}
}   // namespace ns_BSPathingSolution_ComputeDistanceBetweenParameters

// @f4 0x14249dbf0  bspathfinding/BSPathingSolution.cpp:619
namespace ns_BSPathingSolution_ComputeDistanceToParameter {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO; // Zero vector.

class BSPathingSpline {
public:
    BSPathingSpline()
        : c3(NiPoint3_ZERO), c2(NiPoint3_ZERO), c1(NiPoint3_ZERO), c0(NiPoint3_ZERO),
          SplineDelta(NiPoint3_ZERO), fOneOverDeltaSqrXYLength(FLT_MAX)
    {
    }

    void SetKeys(const NiPoint3& start, const NiPoint3& startTangent, const NiPoint3& end,
                 const NiPoint3& endTangent, bool normalize);
    float ApproxLength(float start, float end, unsigned int steps);

private:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

class BSPathingLocation {
public:
    NiPoint3 Location;

private:
    unsigned char navigationData[0x24];
};


class BSPathingNode {
public:
    BSPathingLocation PathingLocation;
    MovementMessage* Action;
    NiPoint3 Tangent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};


class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    float ComputeDistanceToParameter(float afParameter) const;
    float ComputeDetailedPathLength() const;

private:
    // Storage for BSTSmallArray<BSVirtualPathingNode, 2>.
    uint64_t VirtualPathingNodes[16];
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249dbf0
float BSPathingSolution::ComputeDistanceToParameter(float afParameter) const
{
    if (!CurrentPathingNodes.size) {
        return 0.0f;
    }
    if (afParameter >= static_cast<float>(CurrentPathingNodes.size - 1)) {
        return ComputeDetailedPathLength();
    }

    BSPathingSpline spline;
    float distance = 0.0f;
    const int segment = static_cast<int>(afParameter);
    for (int i = 0; i < segment; ++i) {
        const BSPathingNode& start = CurrentPathingNodes[i];
        const BSPathingNode& end = CurrentPathingNodes[i + 1];
        spline.SetKeys(start.PathingLocation.Location, start.Tangent,
                       end.PathingLocation.Location, end.Tangent, false);
        distance += spline.ApproxLength(0.0f, 1.0f, 2);
    }

    const BSPathingNode& start = CurrentPathingNodes[segment];
    const BSPathingNode& end = CurrentPathingNodes[segment + 1];
    spline.SetKeys(start.PathingLocation.Location, start.Tangent,
                   end.PathingLocation.Location, end.Tangent, false);
    return spline.ApproxLength(0.0f, afParameter - static_cast<float>(segment), 2) + distance;
}
}   // namespace ns_BSPathingSolution_ComputeDistanceToParameter

// @f4 0x14249df60  bspathfinding/BSPathingSolution.cpp:308
namespace ns_BSPathingSolution_FindPointOnPath {
struct BSPathingSolution;

struct BSPathingSolution
{
    uint8_t pad0[0xa0];
    unsigned int CurrentPathingNodes_iSize;
    bool FindPointOnPath(float apArg2, float apArg3, bool apArg4, void* apArg5, void* apArg6, float apArg7);
};

struct StackObj80
{
    void* m0;
};

bool BSPathingSolution_ComputeLocationFromParameter(BSPathingSolution*, float, void*);
bool BSPathingSolution_FindPointOnPathImpl_BSPathingSpline(BSPathingSolution*, void*, float, float, unsigned char, void*, void*, float);

bool BSPathingSolution::FindPointOnPath(float afCurrentParameter, float afDist, bool abForward, void* arfNewSplineT, void* arNewPoint, float afTolerance)
{
    unsigned char startLocation[12];
    StackObj80 functor;
    bool result = CurrentPathingNodes_iSize > 0;
    if (result)
    {
        BSPathingSolution_ComputeLocationFromParameter(this, afCurrentParameter, startLocation);
        functor.m0 = startLocation;
        result = BSPathingSolution_FindPointOnPathImpl_BSPathingSpline(this, &functor, afCurrentParameter, afDist, abForward, arfNewSplineT, arNewPoint, afTolerance);
    }
    return result;
}
}   // namespace ns_BSPathingSolution_FindPointOnPath

// @f4 0x14249e010  bspathfinding/BSPathingSolution.cpp:367
struct Vec3 { float x, y, z; };

struct Segment
{
    Vec3 start;
    Vec3 end;
};

struct Query
{
    void BSPathingSolution_FindPointOnPathOnCylinder(const Vec3* center, float a, float halfHeight, float b, bool c, uint64_t d, uint64_t e, float f);
    void BSPathingSolution_FindPointOnPathImpl_SqrLengthFromVerticalSegmentFunctor(const Segment* seg, float b, float a, bool c, uint64_t d, uint64_t e, float f);
};

void Query::BSPathingSolution_FindPointOnPathOnCylinder(const Vec3* center, float a, float halfHeight, float b, bool c, uint64_t d, uint64_t e, float f)
{
    Segment seg;
    seg.start.x = center->x;
    seg.start.y = center->y;
    seg.start.z = center->z + halfHeight;
    seg.end.x = center->x;
    seg.end.y = center->y;
    seg.end.z = center->z - halfHeight;
    BSPathingSolution_FindPointOnPathImpl_SqrLengthFromVerticalSegmentFunctor(&seg, b, a, c, d, e, f);
}

// @f4 0x14249e0b0  bspathfinding/BSPathingSolution.cpp:514
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_FindTangentOnPath {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS


class BSPathingSpline {
public:
  NiPoint3 c3, c2, c1, c0, SplineDelta;
  float fOneOverDeltaSqrXYLength;
  BSPathingSpline()
      : c3(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        c2(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        c1(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        c0(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        SplineDelta(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        fOneOverDeltaSqrXYLength(FLT_MAX) {}
  void SetKeys(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
               const NiPoint3 &, bool);
  void FindTangentOnSpline(float, NiPoint3 &) const;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  // The two inline virtual nodes share a 112-byte buffer.
  BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;

  const BSPathingNode *Nodes() const {
    return static_cast<const BSPathingNode *>(CurrentPathingNodes.QBuffer());
  }
  const BSPathingNode *Begin() const {
    return CurrentPathingNodes.size ? Nodes() : 0;
  }
  bool FindTangentOnPath(float afCurrentParameter, NiPoint3 &arReturnTangent) const;
};

// src: PC_PDB_2019 0x14249e0b0
bool BSPathingSolution::FindTangentOnPath(float afCurrentParameter, NiPoint3 &arReturnTangent) const {
  const int index = static_cast<int>(afCurrentParameter);
  unsigned count = CurrentPathingNodes.size;
  const int last = static_cast<int>(count) - 1;
  if (index < last) {
    BSPathingSpline spline;
    const BSPathingNode *nodes = Nodes();
    const BSPathingNode &start = nodes[static_cast<unsigned>(index)];
    const BSPathingNode &end = nodes[static_cast<unsigned>(index) + 1];
    spline.SetKeys(start.Location.Location, start.Tangent,
                   end.Location.Location, end.Tangent, false);
    spline.FindTangentOnSpline(afCurrentParameter - static_cast<float>(index), arReturnTangent);
    return true;
  }

  const BSPathingNode *tail = CurrentPathingNodes.size ? &Begin()[--count] : 0;
  if (tail) {
    arReturnTangent.x = tail->Tangent.x;
    arReturnTangent.y = tail->Tangent.y;
    arReturnTangent.z = tail->Tangent.z;
    if (index == last && !(afCurrentParameter - static_cast<float>(last) >= 0.0001f))
      return true;
  }
  return false;
}
}   // namespace ns_BSPathingSolution_FindTangentOnPath
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14249e220  bspathfinding/BSPathingSolution.cpp:552
namespace ns_BSPathingSolution_FindTangentAndAccelerationOnPath {
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
};

extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern const float real_7f7fffff;

class BSPathingSpline {
public:
    BSPathingSpline()
    {
        c3.x = NiPoint3_ZERO; c3.y = NiPoint3_ZERO_y; c3.z = NiPoint3_ZERO_z;
        c2.x = NiPoint3_ZERO; c2.y = NiPoint3_ZERO_y; c2.z = NiPoint3_ZERO_z;
        c1.x = NiPoint3_ZERO; c1.y = NiPoint3_ZERO_y; c1.z = NiPoint3_ZERO_z;
        c0.x = NiPoint3_ZERO; c0.y = NiPoint3_ZERO_y; c0.z = NiPoint3_ZERO_z;
        SplineDelta.x = NiPoint3_ZERO; SplineDelta.y = NiPoint3_ZERO_y; SplineDelta.z = NiPoint3_ZERO_z;
        fOneOverDeltaSqrXYLength = real_7f7fffff;
    }

    void SetKeys(const NiPoint3& arLocation1, const NiPoint3& arTangent1, const NiPoint3& arLocation2, const NiPoint3& arTangent2, bool ab3DSpace);
    void FindTangentAndAccelerationOnSpline(float afParameter, NiPoint3& arReturnTangent, NiPoint3& arReturnAcc) const;

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

// One node of a path, 0x48 bytes; only the fields read here are modelled.
class BSPathingNode {
public:
    NiPoint3 Location;      // +0x00
    uint32_t unkc;
    uint64_t Location_pNavMesh;
    uint64_t Location_pNavMeshes;
    uint64_t Location_spCell_pPtr;
    uint64_t unk28;
    uint64_t spActionAtNode_pPtr;
    NiPoint3 Tangent;       // +0x38
    float unk44;
};


class BSPathingNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSPathingNode& operator[](uint32_t i) const { return ((BSPathingNode*)data)[i]; }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    bool FindTangentAndAccelerationOnPath(float afCurrentParameter, NiPoint3A& arReturnTangent, NiPoint3A& arReturnAcceleration) const;

    uint8_t VirtualPathingNodes[0x80];      // +0x08 BSTSmallArray<BSVirtualPathingNode,2>
    int32_t iFirstLoadedVirtualNodeIndex;   // +0x88
    int32_t iLastLoadedVirtualNodeIndex;    // +0x8c
    BSPathingNodeArray CurrentPathingNodes; // +0x90
    float fGoalRadius;                      // +0xa8
    bool bIncompletePath;                   // +0xac
    bool bRequestGoalUnused;                // +0xad
};

// src: PC_PDB_2019 0x14249e220
bool BSPathingSolution::FindTangentAndAccelerationOnPath(float afCurrentParameter, NiPoint3A& arReturnTangent, NiPoint3A& arReturnAcceleration) const
{
    int iNode = (int)afCurrentParameter;
    if (iNode < (int)CurrentPathingNodes.size - 1) {
        BSPathingSpline spline;
        const BSPathingNode& kNode = CurrentPathingNodes[iNode];
        const BSPathingNode& kNext = CurrentPathingNodes[iNode + 1];
        spline.SetKeys(kNode.Location, kNode.Tangent, kNext.Location, kNext.Tangent, false);
        spline.FindTangentAndAccelerationOnSpline(afCurrentParameter - (float)iNode, arReturnTangent, arReturnAcceleration);
        return true;
    }
    return false;
}
}   // namespace ns_BSPathingSolution_FindTangentAndAccelerationOnPath

// @f4 0x14249e350  bspathfinding/BSPathingSolution.cpp:926
void FindClosestPointFunctor();
void BSPathingSolution_FindClosestPointOnPathImpl(unsigned __int64, void*, unsigned __int64, float, unsigned __int64, unsigned __int64);

void BSPathingSolution_FindClosestPointOnPath(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	BSPathingSolution_FindClosestPointOnPathImpl(auiArg0, FindClosestPointFunctor, auiArg1, afArg2, auiArg3, auiArg4);
}

// @f4 0x14249e380  bspathfinding/BSPathingSolution.cpp:937
namespace ns_BSPathingSolution_FindClosestPointOnPathXY {
void FindClosestXYPointFunctor();
void BSPathingSolution_FindClosestPointOnPathImpl(unsigned __int64, void*, unsigned __int64, float, unsigned __int64, unsigned __int64);

void BSPathingSolution_FindClosestPointOnPathXY(unsigned __int64 auiArg0, unsigned __int64 arPoint, float afMinParameter, unsigned __int64 arfReturnParameter, unsigned __int64 arReturnPoint)
{
	BSPathingSolution_FindClosestPointOnPathImpl(auiArg0, FindClosestXYPointFunctor, arPoint, afMinParameter, arfReturnParameter, arReturnPoint);
}
}   // namespace ns_BSPathingSolution_FindClosestPointOnPathXY

// @f4 0x14249f280  bspathfinding/BSPathingSolution.cpp:832
namespace ns_BSPathingSolution_CopyTo {
struct BSPathingSolution;
struct Arg1;

struct Member8_Object
{
	char data[0x80];
};

struct Member90_Object
{
	char data[0x1c];
};

struct BSPathingSolution
{
	char pad00[0x8];
	Member8_Object VirtualPathingNodes;
	unsigned int u88;
	unsigned int u8c;
	Member90_Object CurrentPathingNodes;
	unsigned char uac;
	unsigned char uad;
    void CopyTo(Arg1* apArg1);
};

struct Member8_Arg1
{
	char data[0x80];
};

struct Member90_Arg1
{
	char data[0x1c];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u88;
	unsigned int u8c;
	Member90_Arg1 k90;
	unsigned char uac;
	unsigned char uad;
};

extern __declspec(thread) unsigned int etMemContextS;
void BSTArray_CopyTo_BSVirtualPathingNode(void*, void*);
void BSTArray_CopyTo_BSPathingNode_CombatPathBuilder(void*, void*);

void BSPathingSolution::CopyTo(Arg1* apDest)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x4a;
	apDest->u88 = u88;
	apDest->u8c = u8c;
	apDest->uac = (unsigned char)uac;
	apDest->uad = (unsigned char)uad;
	BSTArray_CopyTo_BSVirtualPathingNode(&VirtualPathingNodes, &apDest->k8);
	BSTArray_CopyTo_BSPathingNode_CombatPathBuilder(&CurrentPathingNodes, &apDest->k90);
	etMemContextS = v0;
}
}   // namespace ns_BSPathingSolution_CopyTo

// @f4 0x14249f6e0  bspathfinding/BSPathingSolution.cpp:1470
uint64_t BSPathingSolution_IterateOverPathTangentAndAcceleration(float, uint64_t, float, float);

extern float real_7f7fffff;

float BSPathingSolution_FindMinimumTurnRadius(uint64_t self, float afParameter, float afMaxLookAheadDistance)
{
    float outputValue1;
    const float value1 = real_7f7fffff;
    outputValue1 = value1;
    BSPathingSolution_IterateOverPathTangentAndAcceleration(value1, reinterpret_cast<uintptr_t>(&outputValue1), afParameter, afMaxLookAheadDistance);
    const float value4 = outputValue1;
    return value4;
}

// @f4 0x1424a0500  bspathfinding/BSPathingSolution.cpp:1831
namespace ns_BSPathingSolution_TrimPath_NiPoint3 {
typedef bool ClosestPointOnSegment(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                                   NiPoint3& closestPoint, float& distance, float& fraction);

extern "C" bool FindClosestPointFunctor(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                             NiPoint3& closestPoint, float& distance, float& fraction);

class BSPathingSolution {
public:
    void TrimPath(const NiPoint3& point);
    void TrimPath(float pathParameter);

private:
    template <class ProjectPoint>
    void FindClosestPointOnPathImpl(ProjectPoint& projectPoint, const NiPoint3& point, float startParameter,
                                    float& pathParameter, NiPoint3& closestPoint);
};

// src: PC_PDB_2019 0x1424a0500
void BSPathingSolution::TrimPath(const NiPoint3& arLocation)
{
    float pathParameter;
    {
        float fparameter = 0.0f;
        NiPoint3 closestLocation;
        FindClosestPointOnPathImpl<ClosestPointOnSegment>(FindClosestPointFunctor, arLocation, 0.0f, fparameter, closestLocation);
        pathParameter = fparameter;
    }
    return TrimPath(pathParameter);
}
}   // namespace ns_BSPathingSolution_TrimPath_NiPoint3

// @f4 0x1424a09a0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112 {
void BSVirtualPathingNode_ctor_2(void* item, void* ctx);

struct ProcessedItem
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
};

struct ItemContainer
{
    uint32_t flags;  // high bit selects inline storage at +8
    void* items;     // +8
};

void BSTArray_ConstructItems_BSVirtualPathingNode_112(ItemContainer* container, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    char* base = (container->flags & 0x80000000u)
                     ? reinterpret_cast<char*>(container) + 8
                     : static_cast<char*>(container->items);
    ProcessedItem* item = reinterpret_cast<ProcessedItem*>(base) + aiStartIndex;
    if (aiCount != 0)
    {
        for (size_t i = aiCount; i != 0; --i)
        {
            if (item)
                BSVirtualPathingNode_ctor_2(item, aP0);
            ++item;
        }
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112

// @f4 0x1424a0a00  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSVirtualPathingNode {
struct BSTArrayBaseAllocSize : BSTArrayBase
{
    bool BSTArrayBase_SetAllocSize(const IAllocatorFunctor& arFunctor, uint32_t auiCurrentCapacity, uint32_t auiNewCapacity,
                       uint32_t auiItemSize);
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() const { return uiUsingInternalBuffer ? (void*)Buffer.cInternal : Buffer.pExternal; }
    uint32_t GetCapacity() const { return uiAllocSize; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        void* pExternal;
        char cInternal[BUFFER_SIZE];
    } Buffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data() const { return (T*)Allocator::GetData(); }
    T* begin() const { return size == 0 ? 0 : data(); }
    T* end() const { return size == 0 ? 0 : data() + size; }
    T& operator[](uint32_t i) { return data()[i]; }

    uint32_t Add(const T& arItem);
    bool SetAllocSize(const IAllocatorFunctor& arFunctor, uint32_t auiCurrentCapacity, uint32_t auiNewCapacity,
                      uint32_t auiItemSize)
    {
        return static_cast<BSTArrayBaseAllocSize*>(static_cast<BSTArrayBase*>(this))
            ->BSTArrayBase_SetAllocSize(arFunctor, auiCurrentCapacity, auiNewCapacity, auiItemSize);
    }
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pObject;
        if (pNew != pObject)
        {
            T* pOld = pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pObject;
};

class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

    char cData[0x30];
};

class BSVirtualPathingNode : public BSPathingLocation
{
public:
    BSTSmartPointer<BSIntrusiveRefCounted> spData;
};

// src: PC_PDB_2019 0x1424a0a00
template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t i = 0;
        for (const T *p = begin(), *pEnd = end(); p != pEnd; ++p)
            arDestArray[i++] = *p;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.GetCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator2>(&arDestArray), uiCapacity, size, sizeof(T2)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t i = 0;
            for (const T *p = begin(), *pEnd = end(); p != pEnd; ++p)
            {
                if (i < uiDestSize)
                    arDestArray[i++] = *p;
                else
                    arDestArray.Add(*p);
            }
            bResult = true;
        }
    }
    return bResult;
}

template bool BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::CopyTo<
    BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >(
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_BSVirtualPathingNode

// @f4 0x1424a1270  bspathfinding/BSPathingSolution.cpp:385
namespace ns_BSPathingSolution_FindPointOnPathImpl_BSPathingSpline {

class MovementMessage;
static_assert(sizeof(BSPathingNode) == 0x48, "BSPathingNode must be 0x48");

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        const NiPoint3& rPoint;
    };

    BSPathingSpline();
    void SetKeys(
        const NiPoint3& arLocation1,
        const NiPoint3& arTangent1,
        const NiPoint3& arLocation2,
        const NiPoint3& arTangent2,
        bool ab3DSpace);

    template <class Functor>
    bool FindPointOnSpline(
        Functor& arFunctor,
        float afStartParameter,
        float afDistance,
        bool abForward,
        float& arfReturnParameter,
        NiPoint3& arReturnPoint,
        float afEpsilon);

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
};

class BSPathingSolution {
public:
    uint8_t unk00[0x90];
    BSTArray<BSPathingNode> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    const BSPathingNode* GetLastNode() const;
    const BSPathingNode* GetFirstNode() const;

    const BSPathingNode* GetLastNodeInline() const
    {
        if (CurrentPathingNodes.size == 0) {
            return nullptr;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    const BSPathingNode* GetFirstNodeInline() const
    {
        return (CurrentPathingNodes.size != 0) ? CurrentPathingNodes.Data() : nullptr;
    }

    template <class Functor>
    bool FindPointOnPathImpl(
        Functor& arFunctor,
        float afCurrentParameter,
        float afDist,
        bool abForward,
        float& arfNewParameter,
        NiPoint3& arNewPoint,
        float afTolerance) const;
};

// src: PC_PDB_2019 0x1424a1270
template <>
bool BSPathingSolution::FindPointOnPathImpl<BSPathingSpline::SqrLengthFromPointFunctor>(
    BSPathingSpline::SqrLengthFromPointFunctor& arFunctor,
    float afCurrentParameter,
    float afDist,
    bool abForward,
    float& arfNewParameter,
    NiPoint3& arNewPoint,
    float afTolerance) const
{
    uint32_t numNodes = CurrentPathingNodes.size;
    bool bValid = (numNodes != 0);
    if (bValid) {
        if (abForward) {
            int32_t lastIdx = static_cast<int32_t>(numNodes - 1);
            float maxParam = static_cast<float>(lastIdx);
            bValid = (maxParam > afCurrentParameter);
            if (!bValid) {
                arfNewParameter = maxParam;
                const BSPathingNode* lastNode = GetLastNodeInline();
                arNewPoint = lastNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    abForward,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    ++idx;
                    bValid = (idx < lastIdx);
                    if (!bValid) {
                        arfNewParameter = maxParam;
                        const BSPathingNode* lastNode = GetLastNode();
                        arNewPoint = lastNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            0.0f,
                            afDist,
                            abForward,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        } else {
            bValid = (afCurrentParameter > 0.0f);
            if (!bValid) {
                arfNewParameter = 0.0f;
                const BSPathingNode* firstNode = GetFirstNodeInline();
                arNewPoint = firstNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                if (idx < 0) {
                    idx = 0;
                }
                if (idx >= static_cast<int32_t>(numNodes - 1)) {
                    --idx;
                }
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    false,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    --idx;
                    bValid = (idx >= 0);
                    if (!bValid) {
                        arfNewParameter = 0.0f;
                        const BSPathingNode* firstNode = GetFirstNode();
                        arNewPoint = firstNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            1.0f,
                            afDist,
                            false,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        }
    }
    return bValid;
}
}   // namespace ns_BSPathingSolution_FindPointOnPathImpl_BSPathingSpline

// @f4 0x1424a16b0  bspathfinding/BSPathingSolution.cpp:385
namespace ns_BSPathingSolution_FindPointOnPathImpl_SqrLengthFromVerticalSegmentFunctor {

class MovementMessage;
static_assert(sizeof(BSPathingNode) == 0x48, "BSPathingNode must be 0x48");

class SqrLengthFromVerticalSegmentFunctor {
public:
    NiPoint3 Point;
    float fHeight;
};

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        const NiPoint3& rPoint;
    };

    BSPathingSpline();
    void SetKeys(
        const NiPoint3& arLocation1,
        const NiPoint3& arTangent1,
        const NiPoint3& arLocation2,
        const NiPoint3& arTangent2,
        bool ab3DSpace);

    template <class Functor>
    bool FindPointOnSpline(
        Functor& arFunctor,
        float afStartParameter,
        float afDistance,
        bool abForward,
        float& arfReturnParameter,
        NiPoint3& arReturnPoint,
        float afEpsilon);

    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
};

class BSPathingSolution {
public:
    uint8_t unk00[0x90];
    BSTArray<BSPathingNode> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    const BSPathingNode* GetLastNode() const;
    const BSPathingNode* GetFirstNode() const;

    const BSPathingNode* GetLastNodeInline() const
    {
        if (CurrentPathingNodes.size == 0) {
            return nullptr;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    const BSPathingNode* GetFirstNodeInline() const
    {
        return (CurrentPathingNodes.size != 0) ? CurrentPathingNodes.Data() : nullptr;
    }

    template <class Functor>
    bool FindPointOnPathImpl(
        Functor& arFunctor,
        float afCurrentParameter,
        float afDist,
        bool abForward,
        float& arfNewParameter,
        NiPoint3& arNewPoint,
        float afTolerance) const;
};

// src: PC_PDB_2019 0x1424a16b0
template <>
bool BSPathingSolution::FindPointOnPathImpl<SqrLengthFromVerticalSegmentFunctor>(
    SqrLengthFromVerticalSegmentFunctor& arFunctor,
    float afCurrentParameter,
    float afDist,
    bool abForward,
    float& arfNewParameter,
    NiPoint3& arNewPoint,
    float afTolerance) const
{
    uint32_t numNodes = CurrentPathingNodes.size;
    bool bValid = (numNodes != 0);
    if (bValid) {
        if (abForward) {
            int32_t lastIdx = static_cast<int32_t>(numNodes - 1);
            float maxParam = static_cast<float>(lastIdx);
            bValid = (maxParam > afCurrentParameter);
            if (!bValid) {
                arfNewParameter = maxParam;
                const BSPathingNode* lastNode = GetLastNodeInline();
                arNewPoint = lastNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    abForward,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    ++idx;
                    bValid = (idx < lastIdx);
                    if (!bValid) {
                        arfNewParameter = maxParam;
                        const BSPathingNode* lastNode = GetLastNode();
                        arNewPoint = lastNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            0.0f,
                            afDist,
                            abForward,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        } else {
            bValid = (afCurrentParameter > 0.0f);
            if (!bValid) {
                arfNewParameter = 0.0f;
                const BSPathingNode* firstNode = GetFirstNodeInline();
                arNewPoint = firstNode->Location.Location;
            } else {
                int32_t idx = static_cast<int32_t>(afCurrentParameter);
                if (idx < 0) {
                    idx = 0;
                }
                if (idx >= static_cast<int32_t>(numNodes - 1)) {
                    --idx;
                }
                BSPathingSpline spline;
                const BSPathingNode& n0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                const BSPathingNode& n1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                spline.SetKeys(n0.Location.Location, n0.Tangent, n1.Location.Location, n1.Tangent, false);
                bool bFound = spline.FindPointOnSpline(
                    arFunctor,
                    afCurrentParameter - static_cast<float>(idx),
                    afDist,
                    false,
                    arfNewParameter,
                    arNewPoint,
                    afTolerance);

                while (!bFound && bValid) {
                    --idx;
                    bValid = (idx >= 0);
                    if (!bValid) {
                        arfNewParameter = 0.0f;
                        const BSPathingNode* firstNode = GetFirstNode();
                        arNewPoint = firstNode->Location.Location;
                    } else {
                        const BSPathingNode& s0 = CurrentPathingNodes[static_cast<uint32_t>(idx)];
                        const BSPathingNode& s1 = CurrentPathingNodes[static_cast<uint32_t>(idx + 1)];
                        spline.SetKeys(s0.Location.Location, s0.Tangent, s1.Location.Location, s1.Tangent, false);
                        bFound = spline.FindPointOnSpline(
                            arFunctor,
                            1.0f,
                            afDist,
                            false,
                            arfNewParameter,
                            arNewPoint,
                            afTolerance);
                    }
                }

                if (bValid) {
                    arfNewParameter += static_cast<float>(idx);
                }
            }
        }
    }
    return bValid;
}
}   // namespace ns_BSPathingSolution_FindPointOnPathImpl_SqrLengthFromVerticalSegmentFunctor

// @f4 0x1424a2870  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSPathingSolution {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSPathingSolution(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSPathingSolution(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingSolution(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathingSolution

// @f4 0x1424a29e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_BSPathingSolution(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingSolution(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution(char* map, unsigned int* aKey, void* aValue, bool* arPreviousValue)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_BSPathingSolution(map, *(void**)(map + 0x618), hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BSPathingSolution(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution

// @f4 0x1424a2a80  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingNode_BSScrapArrayAllocator {
struct Item48 {
    uint8_t unk00[0x48];
};

struct Arg2 {
    uint8_t unk00[0x08];
    Item48* items;
    uint8_t unk10[0x08];
    uint32_t count;
};

struct BSPathingStreamWrite {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(uint32_t n) = 0;
    bool Write(Arg2* arVal);
};

extern void BSPathingNode_Write(Item48* it, BSPathingStreamWrite* obj);

// src: reasoned from disassembly
bool BSPathingStreamWrite::Write(Arg2* arVal) {
    uint32_t n = arVal->count;
    vfn4(n);
    for (uint32_t i = 0; i < n; ++i) {
        BSPathingNode_Write(&arVal->items[i], this);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingNode_BSScrapArrayAllocator

// @f4 0x1424a2ae0  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingNode_BSTArrayHeapAllocator {
extern "C" void BSPathingNode_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_BSTArray_BSPathingNode_BSTArrayHeapAllocator(void* dst, uint8_t* arVal)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arVal + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingNode_Write(*reinterpret_cast<uint8_t**>(arVal) + off, dst);
            off += 72;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingNode_BSTArrayHeapAllocator

// @f4 0x1424a2b50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BSPathingSolution {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution_2(uint32_t& key, IBSTCreator<BSPathingSolution>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingSolution();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > > : public BSTDerivedCreator<BSPathingSolution, BSPathingSolution > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingSolution>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingSolution()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BSPathingSolution

// @f4 0x1424a2ba0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSPathingSolution {
class BSPathingSolution;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution_2(uint32_t& key, IBSTCreator<BSPathingSolution>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingSolution();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingSolution>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingSolution()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSPathingSolution

// @f4 0x1424a2bf0  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_BSPathingSolution {
extern const uint8_t AutoRegisterFactory_vftable_BSPathingSolution;
extern const uint8_t AutoRegisterPathing_vftable_BSPathingSolution;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingSolution();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSPathingSolution(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingSolution(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_BSPathingSolution(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_BSPathingSolution;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingSolution()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSPathingSolution(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingSolution(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_BSPathingSolution;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_BSPathingSolution

// @f4 0x1424a2cb0  bscore/BSScrapArray.inl:23
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSPathingNode_ctor_BSPathingSolution(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}

// @f4 0x1424a2ce0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSPathingSolution_SmoothHeights_5_SmoothingData_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_BSPathingSolution_SmoothHeights_5_SmoothingData_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BSPathingSolution_SmoothHeights_5_SmoothingData_ctor

// @f4 0x1424a2d10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_ctor_BSPathingSolution {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_BSPathingNode_BSScrapArrayAllocator_ctor_BSPathingSolution(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_ctor_BSPathingSolution

// @f4 0x1424a2d40  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_SmoothHeights(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}

// @f4 0x1424a2d70  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_ctor {
void BSTArrayBase_ctor(BSTArrayBase* array);

// Allocator of a small array: bit 31 of capacity marks the inline buffer as in use.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heap;
        void* local[14];
    } storage;
};

// Small array: the allocator with its 0x70-byte inline buffer, then the element count at +0x78.
struct SmallPointerArray {
    SmallArrayAllocator allocator;
    BSTArrayBase base;

    SmallPointerArray* BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_ctor();
};

// Constructor: marks the inline buffer as the storage and constructs the element count.
SmallPointerArray* SmallPointerArray::BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_ctor()
{
    allocator.capacity = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_ctor

// @f4 0x1424a2df0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSVirtualPathingNode_2_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTSmallArray_BSVirtualPathingNode_2_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x78);
    return self;
}
}   // namespace ns_BSTSmallArray_BSVirtualPathingNode_2_ctor

// @f4 0x1424a2ec0
namespace ns_BSScrapArray_BSPathingNode_dtor_BSPathingSolution {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathingNode_dtor_BSPathingSolution();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathingNode_dtor_BSPathingSolution()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathingNode_dtor_BSPathingSolution

// @f4 0x1424a2ef0
namespace ns_BSScrapArray_BSPathingSolution_SmoothHeights_5_SmoothingData_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathingSolution_SmoothHeights_5_SmoothingData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathingSolution_SmoothHeights_5_SmoothingData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathingSolution_SmoothHeights_5_SmoothingData_dtor

// @f4 0x1424a2f20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_dtor_BSPathingSolution {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathingNode_BSScrapArrayAllocator_dtor_BSPathingSolution();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSPathingNode_BSScrapArrayAllocator_dtor_BSPathingSolution()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_dtor_BSPathingSolution

// @f4 0x1424a2f50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_SmoothHeights {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_SmoothHeights();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_SmoothHeights()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_SmoothHeights

// @f4 0x1424a2f80  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_dtor {
extern "C" {
void BSVirtualPathingNode_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[56];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[112];
    };
    uint32_t size;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = size;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSVirtualPathingNode_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_dtor

// @f4 0x1424a3040
namespace ns_BSVirtualPathingNode_operator_assign {
// A reference-counted engine object.  src: reasoned name
struct MovementMessage
{
    virtual ~MovementMessage();
    long uiRefCount;   // 0x08
};

// The pathing location record being assigned.  src: symbol
// (?FormatPathingLocation@@YAXAEBUPathingLocation@@PEADH@Z gives the type name)
struct PathingLocation
{
    uint8_t m_auGap00[0x20];
    MovementMessage* m_pRef20;   // 0x20
    uint8_t m_auGap28[8];
    MovementMessage* m_pRef30;   // 0x30
};

// Copies the record's common fields and its first reference member.
// src: reasoned name
extern "C" void BSPathingLocation_operator_assign(PathingLocation* self, const PathingLocation* other);

// src: reasoned name — copy-assigns the pathing location's expired member.
PathingLocation* BSVirtualPathingNode_operator_assign(PathingLocation* self, const PathingLocation* other)
{
    BSPathingLocation_operator_assign(self, other);

    MovementMessage* pNew = other->m_pRef30;
    MovementMessage* pOld = self->m_pRef30;
    if (pNew != pOld)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->uiRefCount);
        self->m_pRef30 = pNew;
        if (pOld != NULL)
        {
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }

    return self;
}
}   // namespace ns_BSVirtualPathingNode_operator_assign

// @f4 0x1424a3180
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSPathingSolution {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingSolution>* AutoRegisterCreator_BSPathingSolution_BSTSmartPointerPathingFactoryManager_BSPathingSolution_64_ScalarDeletingDestructor(IBSTCreator<BSPathingSolution>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingSolution>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSPathingSolution

// @f4 0x1424a31d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSPathingSolution {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingSolution>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BSPathingSolution(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingSolution>::AutoRegisterFactory_scalar_deleting_dtor_BSPathingSolution(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSPathingSolution

// @f4 0x1424a3220
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_BSPathingSolution {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingSolution>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_BSPathingSolution(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingSolution>::AutoRegisterPathing_scalar_deleting_dtor_BSPathingSolution(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_BSPathingSolution

// @f4 0x1424a3270
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSPathingSolution {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BSPathingSolution, BSPathingSolution>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingSolution>* BSTDerivedCreator_BSPathingSolution_ScalarDeletingDestructor(IBSTCreator<BSPathingSolution>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingSolution>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BSPathingSolution

// @f4 0x1424a32c0
namespace ns_IBSTCreator_BSPathingSolution_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<BSPathingSolution> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingSolution>* IBSTCreator_BSPathingSolution_ScalarDeletingDestructor(IBSTCreator<BSPathingSolution>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingSolution>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSPathingSolution_scalar_deleting_dtor

// @f4 0x1424a3310
namespace ns_BSVirtualPathingNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSVirtualPathingNode_dtor(void*, int);

void* BSVirtualPathingNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSVirtualPathingNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSVirtualPathingNode_scalar_deleting_dtor

// @f4 0x1424a3410  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_Clear_BSPathingSolution {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathingNode_BSScrapArrayAllocator_Clear_BSPathingSolution(bool enable);
};

void NiCamera::BSTArray_BSPathingNode_BSScrapArrayAllocator_Clear_BSPathingSolution(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_Clear_BSPathingSolution

// @f4 0x1424a3440  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SmoothHeights {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_SmoothHeights(bool enable);
};

void NiCamera::BSTArray_Clear_SmoothHeights(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_SmoothHeights

// @f4 0x1424a3470  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_Clear {
extern "C" {
void BSVirtualPathingNode_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct Elem {
    uint8_t raw[0x38];
    ~Elem() { BSVirtualPathingNode_dtor(this); }
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x70];
    };
    uint32_t size;

    Elem* Data() {
        return local ? (Elem*)inlineBuf : (Elem*)heapPtr;
    }

    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void SmallArr::ClearElements(bool abFreeMemory) {
    if (Data()) {
        uint32_t n = size;
        Elem* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_Clear

// @f4 0x1424a3500  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_ConstructDefaultItems {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::BSPathingNode  // src: modding community (Buffout 4 PDB)
    void BSPathingNode_ctor();

    uint8_t bytes[72];
};
class ScrapHeap;

// BSTArray<BSPathingNode, BSScrapArrayAllocator>
struct BSPathingNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathingNodeArrayScrap::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->BSPathingNode_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x1424a3550  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSVirtualPathingNode {
extern "C" void BSVirtualPathingNode_ctor(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

extern "C" void BSTArray_ConstructDefaultItems_BSVirtualPathingNode(Cls* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* base;
    if (self->flags & 0x80000000U) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = static_cast<uint8_t*>(self->data);
    }
    uint8_t* item = base + static_cast<uint64_t>(aiStartIndex) * 0x38;
    if (aiCount != 0) {
        uint64_t n = aiCount;
        do {
            if (item != nullptr) {
                BSVirtualPathingNode_ctor(item);
            }
            item += 0x38;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSVirtualPathingNode

// @f4 0x1424a35d0  bssystem/bstcreatefactory.h:110
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingSolution;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingSolution* BSPathingSolution_ctor(void* memory);  // BSPathingSolution's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<BSPathingSolution, BSPathingSolution>'s vtable, shared by the factory classes built on it). Makes a new BSPathingSolution on the
// engine heap for this creator.
BSPathingSolution* Create(BSTDerivedCreator<BSPathingSolution, BSPathingSolution>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return BSPathingSolution_ctor(memory);
    }
    return 0;
}

// @f4 0x1424a3620  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_BSPathingSolution_BSPathingSolution_Destroy {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSTDerivedCreator_BSPathingSolution_BSPathingSolution_Destroy(void* unused, void* apCreatedObject)
{
    if (apCreatedObject == nullptr)
        return;

    BSPathingSolution_dtor(apCreatedObject);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apCreatedObject, false);
}
}   // namespace ns_BSTDerivedCreator_BSPathingSolution_BSPathingSolution_Destroy

// @f4 0x1424a3690  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSVirtualPathingNode {
struct ElementReference;
struct ArrayElement
{
    uint8_t elementData[0x30];
    ElementReference* reference;
};

void BSVirtualPathingNode_dtor(ArrayElement* element);

struct ElementArray
{
    uint32_t storageFlags;
    union
    {
        ArrayElement* heapElements;
        ArrayElement inlineElements[1];
    };

    ArrayElement* Data()
    {
        if (storageFlags & 0x80000000)
            return inlineElements;
        return heapElements;
    }

    void BSTArray_DestructItems_BSVirtualPathingNode(uint32_t firstIndex, uint32_t count);
};

void ElementArray::BSTArray_DestructItems_BSVirtualPathingNode(uint32_t aiStartIndex, uint32_t aiCount)
{
    ArrayElement* element = Data() + aiStartIndex;
    if (aiCount)
    {
        size_t remaining = aiCount;
        do
        {
            BSVirtualPathingNode_dtor(element);
            ++element;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSVirtualPathingNode

// @f4 0x1424a3700  bspathfinding/BSPathingSolution.h:600
namespace ns_BSPathingSolution_GetFirstNode {
struct BSPathingSolution
{
    uint8_t unk00[0x90];
    uint64_t CurrentPathingNodes_pBuffer;
    uint8_t unk98[0x08];
    uint32_t CurrentPathingNodes_iSize;
};

extern "C" uint64_t BSPathingSolution_GetFirstNode(const BSPathingSolution* self)
{
    if (self->CurrentPathingNodes_iSize == 0)
    {
        return 0;
    }

    return self->CurrentPathingNodes_pBuffer;
}
}   // namespace ns_BSPathingSolution_GetFirstNode

// @f4 0x1424a3720  bscore/BSTArray.inl:537
struct BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution_Entry
{
    uint8_t data[0x48];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution_Array
{
    BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution_Entry* BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution();

    BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution_Entry* data;     // 0x00
    uint64_t             capacity; // 0x08
    uint32_t             size;     // 0x10
};

BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution_Entry* BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution_Array::BSTArray_BSPathingNode_BSTArrayHeapAllocator_GetLast_BSPathingSolution()
{
    return &data[size - 1];
}

// @f4 0x1424a3740  bspathfinding/BSPathingSolution.h:609
namespace ns_BSPathingSolution_GetLastNode {
struct BSPathingNode {
    uint8_t data[72];
};

struct Array {
    BSPathingNode* entries;
    uint8_t pad8[0x8];
    uint32_t count;

    bool Empty() const { return count == 0; }
    BSPathingNode* Last() { return &entries[count - 1]; }
};

struct BSPathingSolution {
    uint8_t pad0[0x90];
    Array CurrentPathingNodes;
    BSPathingNode* GetLastNode();
};

BSPathingNode* BSPathingSolution::GetLastNode()
{
    if (CurrentPathingNodes.Empty()) {
        return nullptr;
    }
    return CurrentPathingNodes.Last();
}
}   // namespace ns_BSPathingSolution_GetLastNode

// @f4 0x1424a3770  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingSolution {
// BSTScatterTableEntry<uint, IBSTCreator<BSPathingSolution>*>: one slot of the hash table.
struct UintIBSTCreatorBSPathingSolutionEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSPathingSolutionEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSPathingSolution>*: the counts of a hash table.
struct UintIBSTCreatorBSPathingSolutionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSPathingSolutionEntry* GetNewEntry(UintIBSTCreatorBSPathingSolutionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSPathingSolutionEntry* UintIBSTCreatorBSPathingSolutionEntryKernel::GetNewEntry(UintIBSTCreatorBSPathingSolutionEntry* apTable)
{
    UintIBSTCreatorBSPathingSolutionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingSolution

// @f4 0x1424a3860  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize48(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x48);
}

// @f4 0x1424a38b0  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSScrapArrayAllocator_Read {
struct BSPathingStreamRead {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* outCount);
};

struct Target {
    uint64_t unk00;
    void* items;
};

struct Item {
    uint8_t unk00[0x48];
};

void BSTArray_BSPathingNode_BSScrapArrayAllocator_SetSize(Target* target, uint32_t count);
void BSPathingNode_Read(Item* item, void* source);

bool BSPathingStream_Trait_BSTArray_BSPathingNode_BSScrapArrayAllocator_Read(BSPathingStreamRead* source, Target* arRetVal)
{
    uint32_t count;
    source->unk20(&count);
    BSTArray_BSPathingNode_BSScrapArrayAllocator_SetSize(arRetVal, count);

    for (uint32_t i = 0; i < count; ++i)
    {
        Item* items = (Item*)arRetVal->items;
        BSPathingNode_Read(&items[i], source);
    }

    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSScrapArrayAllocator_Read

// @f4 0x1424a3920  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Read {
extern "C" void BSTArray_BSPathingNode_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void BSPathingNode_Read(void* element, void* arg);

struct Vtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*slot4)(void* self, uint32_t* out);
};

struct BSPathingStreamRead {
    Vtable* vtable;
};

struct Container {
    void* data;
};

extern "C" bool BSPathingStream_Trait_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Read(BSPathingStreamRead* self, Container* arRetVal)
{
    uint32_t count;
    self->vtable->slot4(self, &count);
    BSTArray_BSPathingNode_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    for (uint32_t i = 0; i < count; ++i) {
        uint8_t* base = static_cast<uint8_t*>(arRetVal->data);
        BSPathingNode_Read(base + static_cast<uint64_t>(i) * 0x48, self);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Read

// @f4 0x1424a3990  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSVirtualPathingNode {
struct Elem38 {
    uint8_t data[0x38];
};

struct InlineArr38 {
    uint32_t flags00;
    uint32_t unk04;
    union {
        Elem38* ptr08;
        Elem38 inline08[1];
    };
};

struct BSPathingStreamRead {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v20(uint32_t* out);
};

extern void BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_SetSize(InlineArr38* a2, uint32_t count);
extern void BSVirtualPathingNode_Read(Elem38* e, BSPathingStreamRead* self);

bool copy_elems_38(BSPathingStreamRead* self, InlineArr38* arRetVal) {
    uint32_t count;
    self->v20(&count);
    BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_SetSize(arRetVal, count);
    for (uint32_t i = 0; i < count; ++i) {
        Elem38* base = (arRetVal->flags00 & 0x80000000) ? arRetVal->inline08 : arRetVal->ptr08;
        BSVirtualPathingNode_Read(&base[i], self);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSVirtualPathingNode

// @f4 0x1424a3a30  bspathfinding/bspathingstream.h:69
namespace ns_BSPathingStream_Trait_BSPathingNode_Read {
// src: reasoned name

void BSPathingNode_Read(void*, void*);

bool BSPathingStream_Trait_BSPathingNode_Read(char* arStream, char* arVal)
{
    BSPathingNode_Read(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingNode_Read

// @f4 0x1424a3a50  bspathfinding/bspathingstream.h:69
// src: reasoned name

void BSVirtualPathingNode_Read(void*, void*);

bool BSPathingStream_Trait_BSVirtualPathingNode_Read(char* rcx, char* rdx)
{
    BSVirtualPathingNode_Read(rdx, rcx);
    return 1;
}

// @f4 0x1424a3a70  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSPathingSolution {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSPathingSolution(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSPathingSolution(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSPathingSolution

// @f4 0x1424a3a90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPathingSolution {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSPathingSolution_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSPathingSolution(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSPathingSolution_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPathingSolution

// @f4 0x1424a3b40  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Remove {
extern "C" void BSPathingNode_dtor(void*);

struct Item {
    uint8_t unk00[0x48];
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_BSPathingNode_BSTArrayHeapAllocator_Remove(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        if (arr->data) {
            Item* it = arr->data;
            if (size) {
                size_t i = size;
                do {
                    BSPathingNode_dtor(it);
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item* it = arr->data + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            BSPathingNode_dtor(it);
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
    arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, moveCount, sizeof(Item));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Remove

// @f4 0x1424a3c10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSPathingSolution_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPathingSolution(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSPathingSolution_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingSolution(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathingSolution_2

// @f4 0x1424a3d60  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_BSPathingSolution(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_BSPathingSolution(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BSPathingSolution_2(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_BSPathingSolution(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash_BSPathingSolution(a_map);
	}
}

// @f4 0x1424a3e00  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSPathingSolution {
struct BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingData;  // `BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData, BSScrapArrayAllocator>
struct BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingDataArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 16  /* sizeof(`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BSPathingSolution

// @f4 0x1424a3e90  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_SetSize {
// A 0x48-byte array element; only its destructor is used here.
struct Element {
    void BSPathingNode_dtor();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

// BSTArray<Element, BSScrapArrayAllocator>.
struct ElementArray : BSScrapArrayAllocator, BSTArrayBase {
    bool BSTArray_BSPathingNode_BSScrapArrayAllocator_SetSize(uint32_t newSize);
    void BSTArray_BSPathingNode_BSScrapArrayAllocator_ConstructDefaultItems(uint32_t index, uint32_t count);
    void BSTArray_BSPathingNode_BSScrapArrayAllocator_DestructItems(uint32_t index, uint32_t count);
};

// Resizes the array, constructing new elements or destroying the removed ones.
bool ElementArray::BSTArray_BSPathingNode_BSScrapArrayAllocator_SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        Element* items = static_cast<Element*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].BSPathingNode_dtor();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = Allocate(aiNewSize, sizeof(Element));
        } else {
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(Element));
        }
        if (result) {
            BSTArray_BSPathingNode_BSScrapArrayAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_BSPathingNode_BSScrapArrayAllocator_DestructItems(aiNewSize, size - aiNewSize);
    } else {
        BSTArray_BSPathingNode_BSScrapArrayAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_SetSize

// @f4 0x1424a3f80  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_SetSize {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems_BSVirtualPathingNode(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_DestructItems_BSVirtualPathingNode(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSVirtualPathingNode_dtor(void* p);

class SmallAlloc {
public:
    void* GetData() {
        return local ? localBuf : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Allocate(this, count, itemSize, 112u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize, 112u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[112];
    };
};


struct Elem {
    uint8_t unk00[0x38];
    ~Elem() { BSVirtualPathingNode_dtor(this); }
};

class BSTArraySetSize : public SmallAlloc, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x1424a3f80
bool BSTArraySetSize::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem* p = static_cast<Elem*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(aiNewSize, sizeof(Elem));
        } else {
            ok = Reallocate(aiNewSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_BSVirtualPathingNode(this, size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_BSVirtualPathingNode(this, aiNewSize, size - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_BSVirtualPathingNode(this, size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSVirtualPathingNode_BSTSmallArrayHeapAllocator_112_SetSize

// @f4 0x1424a4170  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSScrapArrayAllocator_Write {
struct Item48 {
    uint8_t unk00[0x48];
};

struct Arg2 {
    uint8_t unk00[0x08];
    Item48* items;
    uint8_t unk10[0x08];
    uint32_t count;
};

struct BSPathingStreamWrite {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(uint32_t n) = 0;
};

extern void BSPathingNode_Write(Item48* it, BSPathingStreamWrite* obj);

// src: reasoned from disassembly
bool BSPathingStream_Trait_BSTArray_BSPathingNode_BSScrapArrayAllocator_Write(BSPathingStreamWrite* arStream, Arg2* arVal) {
    uint32_t n = arVal->count;
    arStream->vfn4(n);
    for (uint32_t i = 0; i < n; ++i) {
        BSPathingNode_Write(&arVal->items[i], arStream);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSScrapArrayAllocator_Write

// @f4 0x1424a41d0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Write {
// Output stream; slot 4 writes a 32-bit count.
struct BSPathingStreamWrite
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void WriteCount(uint32_t count);
};

// One 0x48-byte record.
struct Record
{
    uint8_t data[0x48];
};

void BSPathingNode_Write(Record* record, BSPathingStreamWrite* stream);

struct RecordArray
{
    Record* items;   // 0x00
    uint8_t pad08[8];
    uint32_t count;  // 0x10
};

// Writes the record count followed by every record.
bool BSPathingStream_Trait_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Write(BSPathingStreamWrite* arStream, RecordArray* arVal)
{
    uint32_t count = arVal->count;
    arStream->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingNode_Write(&arVal->items[i], arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Write

// @f4 0x1424a4230  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSVirtualPathingNode {

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
    uint32_t capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
protected:
    const void* Data() const {
        return capacityAndLocalFlag & 0x80000000u ? local : heap;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const {
        return static_cast<const T*>(this->Data())[index];
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
};

class BSVirtualPathingNode {
    // The copy constructor at 0x1424fb530 copies the location, then retains the message.
    BSPathingLocation location;
    BSTSmartPointer<MovementMessage> message;
public:
    void Write(BSPathingStreamWrite& stream) const;
};

namespace BSPathingStream {
    template <class T> struct Trait;
    template <class T, class Allocator> struct Trait<BSTArray<T, Allocator> > {
        static bool Write(BSPathingStreamWrite& stream, const BSTArray<T, Allocator>& array);
    };
}

typedef BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualNodes;

// src: PC_PDB_2019 0x1424a4230
template <>
bool BSPathingStream::Trait<VirtualNodes>::Write(BSPathingStreamWrite& arStream, const VirtualNodes& arVal)
{
    const uint32_t count = arVal.size;
    arStream.DoWrite(count);
    for (uint32_t i = 0; i < count; ++i)
        arVal[i].Write(arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSVirtualPathingNode

// @f4 0x1424a42c0  bspathfinding/bspathingstream.h:64
namespace ns_BSPathingStream_Trait_BSPathingNode_Write {
// src: reasoned name

void BSPathingNode_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingNode_Write(char* arStream, char* arVal)
{
    BSPathingNode_Write(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingNode_Write

// @f4 0x1424a42e0  bspathfinding/bspathingstream.h:64
// src: reasoned name

void BSVirtualPathingNode_Write(void*, void*);

bool BSPathingStream_Trait_BSVirtualPathingNode_Write(char* rcx, char* rdx)
{
    BSVirtualPathingNode_Write(rdx, rcx);
    return 1;
}

// @f4 0x142b38b80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPathingSolution {
extern float DEG_1_BSPathingSolution;
extern float real_41700000;
extern float DEG_15_BSPathingSolution;

void init_DEG_15_BSPathingSolution()
{
	DEG_15_BSPathingSolution = real_41700000 * DEG_1_BSPathingSolution;
}
}   // namespace ns_init_DEG_15_BSPathingSolution

// @f4 0x142b38ba0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathingSolution;
extern float DEG_1_BSPathingSolution;

void init_DEG_1_BSPathingSolution()
{
    DEG_1_BSPathingSolution = DEG_TO_RAD_BSPathingSolution;
}

// @f4 0x142b38bc0  bspathfinding/BSPathingSolution.cpp:48
namespace ns_init_autoRegisterBSPathingSolution {
extern int icrc_BSPathingSolution;
extern unsigned char autoRegisterBSPathingSolution[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_BSPathingSolution(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterBSPathingSolution();

void init_autoRegisterBSPathingSolution()
{
    if (icrc_BSPathingSolution == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_BSPathingSolution, "BSPathingSolution", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_BSPathingSolution(autoRegisterBSPathingSolution, icrc_BSPathingSolution);
    atexit_atonexit(atexit_autoRegisterBSPathingSolution);
}
}   // namespace ns_init_autoRegisterBSPathingSolution

// @f4 0x142b38c80  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSPathingSolution;
extern float fMaxAngleToConsiderForwardC_BSPathingSolution;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingSolution()
{
    fMaxAngleToConsiderForwardC_BSPathingSolution = DEG_15_BSPathingSolution;
}

// @f4 0x142b38ca0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingSolution {
extern float DEG_1_BSPathingSolution;
extern float fSmallAngleS_BSPathingSolution;

void init_Movement_Constants_fSmallAngleS_BSPathingSolution()
{
    fSmallAngleS_BSPathingSolution = DEG_1_BSPathingSolution;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingSolution

// @f4 0x142b38cc0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathingSolution;
extern float fSmallAngleSpeedS_BSPathingSolution;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingSolution()
{
    fSmallAngleSpeedS_BSPathingSolution = DEG_1_BSPathingSolution;
}

// @f4 0x142c02010
namespace ns_atexit_autoRegisterBSPathingSolution {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingSolution_vftable;
extern void* autoRegisterBSPathingSolution;

void atexit_autoRegisterBSPathingSolution()
{
    autoRegisterBSPathingSolution = &IBSTCreator_BSPathingSolution_vftable;
}
}   // namespace ns_atexit_autoRegisterBSPathingSolution
