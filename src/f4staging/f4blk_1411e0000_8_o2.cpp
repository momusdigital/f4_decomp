// src/f4staging/f4blk_1411e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1411e80a0
namespace f4m_1411e80a0 {
void FUN_1411e80c0(void* apThis);

void* FUN_1411e80a0(void* apThis)
{
	FUN_1411e80c0(apThis);
	return apThis;
}
}   // namespace f4m_1411e80a0

// @f4 0x1411e80c0
namespace f4m_1411e80c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BSNavmesh;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1411e80c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1411e80c0Functor& functor, uint32_t count, uint32_t itemSize);

// A point in space.  src: PC_PDB_2019 (layout)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A triangle of a navmesh.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// A node of a combat navmesh search.  src: PC_PDB_2019 (layout)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    int8_t Flags;
};

// A BSTArray of search nodes on the heap allocator.
class Unknown1411e80c0Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const CombatNavmeshSearchNode* begin() const
    {
        const CombatNavmeshSearchNode* first = nullptr;
        if (size) {
            first = static_cast<const CombatNavmeshSearchNode*>(data);
        }
        return first;
    }
    const CombatNavmeshSearchNode* end() const
    {
        const CombatNavmeshSearchNode* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const CombatNavmeshSearchNode*>(data) + size;
        }
        return last;
    }
};

// A BSTArray of navmesh locations on the scrap heap.
class Unknown1411e80c0 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array from the locations of the search nodes.
    Unknown1411e80c0* FUN_1411e80c0(const Unknown1411e80c0Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1411e80c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(BSFastNavmeshTriLocation));
    }

    void Add(const BSFastNavmeshTriLocation& item)
    {
        Unknown1411e80c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFastNavmeshTriLocation));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshTriLocation*>(pBuffer) + index) BSFastNavmeshTriLocation(item);
        }
    }
};

Unknown1411e80c0* Unknown1411e80c0::FUN_1411e80c0(const Unknown1411e80c0Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    FUN_141b10d00(this);
    InitialReserve(aCopy.size);
    const CombatNavmeshSearchNode* node = aCopy.begin();
    const CombatNavmeshSearchNode* last = aCopy.end();
    for (; node != last; ++node) {
        Add(BSFastNavmeshTriLocation(*node));
    }
    return this;
}
}   // namespace f4m_1411e80c0

// @f4 0x1411e8210
namespace f4m_1411e8210 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1411e8210(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_1411e8210

// @f4 0x1411e8260
namespace f4m_1411e8260 {
// The owning object holds an inline-capable element array; bit 31 of `flags`
// selects inline storage at offset 8, otherwise offset 8 is a data pointer.
struct Target {
    uint32_t flags;                 // +0x00
    void* data;                     // +0x08
    uint32_t unk10, unk14, unk18, unk1c;
    uint32_t unk20, unk24, unk28, unk2c;
    uint32_t unk30, unk34, unk38, unk3c;
    uint32_t unk40, unk44, unk48, unk4c;
    uint32_t unk50, unk54, unk58, unk5c;
    uint32_t unk60, unk64, unk68, unk6c;
    uint32_t unk70, unk74;
    BSTArrayBase array;             // +0x78
};

// The two vtables used by the temporary allocator functor.
extern "C" {
extern void* DAT_142c543e0;         // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>
extern void* DAT_142c496c8;         // BSTArrayBase::IAllocatorFunctor
void FUN_1424fb5c0(void* element, void* arg);
}

struct Functor {
    void* vtable;
    void* alloc;
};

uint32_t FUN_1411e8260(Target* self, void* arg) {
    uint32_t index = self->flags & 0x7fffffffu;
    Functor functor;
    functor.vtable = &DAT_142c543e0;
    functor.alloc = self;
    uint32_t result = self->array.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), index, 0x38u);
    functor.vtable = &DAT_142c496c8;

    if (result != 0xffffffffu) {
        void* data = (self->flags & 0x80000000u) ? (char*)self + 8 : self->data;
        void* element = (char*)data + (size_t)result * 0x38u;
        if (element)
            FUN_1424fb5c0(element, arg);
    }
    return result;
}
}   // namespace f4m_1411e8260

// @f4 0x1411e82f0
namespace f4m_1411e82f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0;
    uint8_t pad4[0x74];
    unsigned char m78;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void* vf0(int);
    int m8;
};

struct Object4
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    float m0;
    float m4;
    float m8;
};

struct StackObj40
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c543e0[];
void FUN_1411e8f00(Object*, int, int, void*, void*, void*);
int FUN_141b10d80(void*, void*, int, int);

int FUN_1411e82f0(Object* apArg1, void* apArg2, Object4* apArg3, Object2* apArg4)
{
    StackObj40 tmp;
    void* tmp2;
    StackObj30 tmp3;
    int value = apArg1->m0;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c543e0;
    int result = FUN_141b10d80(&apArg1->m78, &tmp, value & 0x7fffffff, 0x38);
    if (result != -1)
    {
        tmp2 = apArg4->m0;
        if (tmp2 != 0)
        {
            _InterlockedIncrement((long*)&apArg4->m0->m8);
        }
        float value4 = apArg3->m4;
        tmp3.m0 = apArg3->m0;
        float value5 = apArg3->m8;
        tmp3.m4 = value4;
        tmp3.m8 = value5;
        FUN_1411e8f00(apArg1, result, 1, apArg2, &tmp3, &tmp2);
    }
    Object3* value7 = apArg4->m0;
    if (value7 != 0)
    {
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf0(1);
        }
    }
    return result;
}
}   // namespace f4m_1411e82f0

// @f4 0x1411e83d0
namespace f4m_1411e83d0 {
class ScrapHeap;
class BSScrapArrayAllocator {public: ScrapHeap* pScrapHeap; void* pBuffer; unsigned int uiAllocSize;};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
 BSNavmesh* pNavMesh; unsigned short usTriangle;
 BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& h):pNavMesh(h.pNavMesh),usTriangle(h.usTriangle) {}
};
class NiPoint3 {public:float x,y,z; NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {}};
struct BSFastNavmeshTriLocation:BSFastNavmeshTriHandle {
 NiPoint3 Location;
 BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& p):BSFastNavmeshTriHandle(p),Location(p.Location) {}
};
template<class T>class CombatFlagsT {public:T bits;};
class CombatNavmeshSearchNode:public BSFastNavmeshTriLocation {public:float fDistance; unsigned short usUserData; unsigned char ucGoalIndex; CombatFlagsT<char> Flags;};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {public:template<class A>unsigned int Add(A aP0);};
// src: PC_PDB_2019 0x1411e83d0
template<>template<>unsigned int BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Add<CombatNavmeshSearchNode>(CombatNavmeshSearchNode aP0) {
 BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
 unsigned int index=AddUninitialized(allocator,uiAllocSize,sizeof(BSFastNavmeshTriLocation));
 if(index!=~0u) {
  CombatNavmeshSearchNode node(aP0);
  new(static_cast<BSFastNavmeshTriLocation*>(pBuffer)+index)BSFastNavmeshTriLocation(node);
 }
 return index;
}
}   // namespace f4m_1411e83d0

// @f4 0x1411e8460
namespace f4m_1411e8460 {
class BSNavmesh;

// Reference-counting policy of BSTSmartPointer for objects that carry their own count.  src: PC_PDB_2019 (name)
struct BSTSmartPointerIntrusiveRefCount {
};

// An owning pointer: one object pointer, compared by address.  src: PC_PDB_2019 (name)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator T*() const { return pObject; }

    T* pObject;
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when a < b, else 0.
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (a < b) return -1;
        return 0;
    }
};

// Exchanges two 8-byte elements bit for bit, without copying them as objects.
template <class T>
inline void ArraySwap(T& arA, T& arB) {
    static_assert(sizeof(T) == sizeof(uint64_t), "ArraySwap exchanges 8-byte elements");
    uint64_t* pA = reinterpret_cast<uint64_t*>(&arA);
    uint64_t* pB = reinterpret_cast<uint64_t*>(&arB);
    uint64_t temp = *pA;
    *pA = *pB;
    *pB = temp;
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex);

// One partition step of the array quicksort: moves the elements greater than the first one above it and returns the
// pivot's final index.
// src: PC_PDB_2019 0x1411e8460
template <>
unsigned int ArrayPartitionRecursive<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>,
                                     ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >,
                                     BSScrapArrayAllocator>(
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>& arArray,
    const ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex) {
    unsigned int low = aiLowIndex;
    unsigned int high = aiHighIndex;
    const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& pivot = arArray[aiLowIndex];
    while (low < high) {
        while (low < high && arFunctor(arArray[high], pivot) > 0) {
            --high;
        }
        while (low < high && arFunctor(arArray[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            ArraySwap(arArray[low], arArray[high]);
        }
    }
    ArraySwap(arArray[aiLowIndex], arArray[high]);
    return high;
}
}   // namespace f4m_1411e8460

// @f4 0x1411e8520
namespace f4m_1411e8520 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1411e8460(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_1411e8520(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1411e8460(sorter, data, low, high);
            if (pivot != 0)
                FUN_1411e8520(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1411e8520

// @f4 0x1411e85b0
namespace f4m_1411e85b0 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FUN_1424b46f0(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool FUN_1424aedf0(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool FUN_1424b3360(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE FUN_1424af6b0(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool FUN_1424af450(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool FUN_1424c75f0(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::FUN_1424af450(edge, matchingEdge);
    }
};

// A lambda that decides edge by edge whether the ray may cross (its type has no name in C++).
struct EdgeFilterLambda_1411e85b0 {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return FUN_1411e7d30(from, to, edgeType);
    }

    // the lambda's operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_1411e7d30(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    bool FUN_1411e85b0(FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterLambda_1411e85b0& canTraverse,
                       BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float DAT_14302e784;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
bool BSNavmeshRaycast::FUN_1411e85b0(FindMatchingEdgeFunctorUseHandles& matchEdge,
                                     EdgeFilterLambda_1411e85b0& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FUN_1424b46f0(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::FUN_1424af6b0(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->FUN_1424aedf0(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::FUN_1424c75f0(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * DAT_14302e784;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->FUN_1424b3360(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}
}   // namespace f4m_1411e85b0

// @f4 0x1411e8a30
namespace f4m_1411e8a30 {
extern "C" void FUN_1411e8a90(void* a, void* b, void* c, uint8_t d);
extern "C" void FUN_141b137e0(void* self, void* node);

struct Cls_1411e8a30 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1411e8a30(Cls_1411e8a30* self, void* a2, uint8_t a3)
{
    FUN_1411e8a90(self, &self->unk08, a2, a3);
    if (a3 != 0) {
        void* node = self->unk10;
        if (node != nullptr) {
            do {
                void* cur = node;
                node = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x540);
                FUN_141b137e0(self, cur);
            } while (node != nullptr);
        }
    }
    self->unk00 = 0;
}
}   // namespace f4m_1411e8a30

// @f4 0x1411e8a90
namespace f4m_1411e8a90 {
// The tree node the sweep walks: the child links at 0x540 and the child count
// at 0x7E8.  src: reasoned name
struct TreeNode {
    char pad00[0x540];
    TreeNode* firstChild;  // +0x540
    char pad548[0x2A0];
    uint32_t childCount;   // +0x7E8
};

// The owner of the tree.  src: reasoned name
struct TreeOwner {
    uint32_t field00;   // +0x00
    uint32_t field04;   // +0x04
    char pad08[8];
    TreeNode* root;     // +0x10
};

// Puts the node back on the free list.  src: reasoned name
extern "C" void FUN_141b137e0(TreeOwner* self, TreeNode* node);

// Tears the tree down depth first, returning each node to the free list (or
// running the other teardown when the flag is set).  src: reasoned name
void FUN_1411e8a90(TreeOwner* self, TreeNode** slot, void* context, bool alternate)
{
    TreeNode* node = *slot;

    if (node != NULL)
    {
        uint32_t count = node->childCount;
        if (count != 0)
        {
            TreeNode** child = &node->firstChild;
            uint32_t remaining = count;
            do
            {
                FUN_1411e8a90(self, child, context, alternate);
                ++child;
            } while (--remaining);

            FUN_1411e8a90(self, child, context, alternate);
        }

        if (alternate)
        {
            FUN_141b137e0(self, node);
            self->field04 -= 0x54;
        }
        else
        {
            node->firstChild = self->root;
            node->childCount = 0;
            self->root = node;
        }
    }

    *slot = NULL;
}
}   // namespace f4m_1411e8a90

// @f4 0x1411e8d30
namespace f4m_1411e8d30 {
class BSNavmeshInfo;
struct BSNavmeshTriangleHandle {
    const BSNavmeshInfo* meshInfo;
    unsigned short triangle;
    BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle& rhs)
        : meshInfo(rhs.meshInfo), triangle(rhs.triangle) {}
};

struct BSNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    int edge;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

struct BSNavmeshEdgeLocation {
    BSNavmeshEdgeHandle edge;
    NiPoint3 location;

};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned, unsigned, P);
};

template<> template<>
// src: PC_PDB_2019 0x1411e8d30
void BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>::ConstructItems<const BSNavmeshEdgeLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSNavmeshEdgeLocation& aP0) {
    BSNavmeshEdgeLocation* next = static_cast<BSNavmeshEdgeLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSNavmeshEdgeLocation(aP0);
}
}   // namespace f4m_1411e8d30

// @f4 0x1411e8ea0
namespace f4m_1411e8ea0 {
extern "C" void FUN_1424fb5c0(void* self, void* src);

struct Cls_1411e8ea0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
};

extern "C" void FUN_1411e8ea0(Cls_1411e8ea0* self, uint32_t index, uint32_t count, void* src)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->data;
    } else {
        base = self->data;
    }
    uint8_t* item = static_cast<uint8_t*>(base) + static_cast<uint64_t>(index) * 0x38;
    if (count != 0) {
        uint64_t n = count;
        do {
            if (item != nullptr) {
                FUN_1424fb5c0(item, src);
            }
            item += 0x38;
            --n;
        } while (n != 0);
    }
}
}   // namespace f4m_1411e8ea0

// @f4 0x1411e8f00
namespace f4m_1411e8f00 {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer&);
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPointer;

class BSNavmeshInfo;
class BSVirtualPathingNode;
extern void FUN_1424fb6c0(BSVirtualPathingNode*, const BSNavmeshInfo*, const NiPoint3&, const DoorPointer&) throw();

class BSVirtualPathingNode {
    BSPathingLocation Location;
    void* spActionAtNode;
public:
    BSVirtualPathingNode(const BSNavmeshInfo* info, const NiPoint3& point, const DoorPointer& door) {
        FUN_1424fb6c0(this, info, point, door);
    }
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template <> template <>
// src: PC_PDB_2019 0x1411e8f00
void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::ConstructItems<const BSNavmeshInfo*, NiPoint3, DoorPointer>(unsigned aiStartIndex, unsigned aiCount, const BSNavmeshInfo* aP0, NiPoint3 aP1, DoorPointer aP2)
{
    BSVirtualPathingNode* next = static_cast<BSVirtualPathingNode*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSVirtualPathingNode(aP0, aP1, aP2);
}
}   // namespace f4m_1411e8f00

// @f4 0x1411e8fb0
namespace f4m_1411e8fb0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
    unsigned __int64 searchData;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1411e8fb0
void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::ConstructItems<CombatNavmeshSearchNode>(
    unsigned aiStartIndex, unsigned aiCount, CombatNavmeshSearchNode aP0)
{
    BSFastNavmeshTriLocation* next = static_cast<BSFastNavmeshTriLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshTriLocation(aP0);
}
}   // namespace f4m_1411e8fb0
