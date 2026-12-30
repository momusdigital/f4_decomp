// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <math.h>
#include <float.h>
#include "shared/AngleSinCos.h"
#include "types/ScrapHeap.h"
#include "types/BSPathingNode.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/GenerateNodeForArcParameters.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmesh.h"
#include "types/BSPathSmootherPOV.h"

// @f4 0x142557c50  bspathfinding/BSPathingNodeGenerator.cpp:254
namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_ctor {
// Allocator half of the object's array: the heap it draws from, then its block and capacity.
struct ScrapAllocator
{
    ScrapAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

extern float fMaxDistanceFromNavmeshMultSC_uValue_str;   // scale applied to the stored rate

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];   // vtable of the allocator functor for this allocator type

// The array's allocator functor: the functor vtable for this allocator type and the allocator it serves.
struct ScrapFunctor
{
    ScrapFunctor(ScrapAllocator* allocator) : vtbl(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(allocator) {}

    const void* const* vtbl;
    ScrapAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* array, ScrapFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// An array of 0x28-byte entries reserved for 0x20 of them, followed by the construction arguments.
struct Object
{
    Object(void* owner, void* first, void* second, void* third, float value, float rate, uint8_t flag);

    ScrapAllocator allocator;   // +0x00
    BSTArrayBase array;                  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    float unk38;
    uint8_t unk3c;
    float unk40;
    void* unk48;
};

// src: reasoned name unknown; kept as the placeholder.
// Builds the array, reserves room for 0x20 entries, then stores the arguments (the rate scaled by a constant).
Object::Object(void* arOutNodes, void* arStart, void* arEnd, void* arUnitDelta, float afActorRadius, float afActorHeight, uint8_t abCanFloat)
{
    BSTArrayBase_ctor(&array);
    ScrapFunctor functor(&allocator);
    BSTArrayBase_InitialReserve(&array, functor, 0x20, 0x28);
    unk20 = arStart;
    unk28 = arEnd;
    unk30 = arUnitDelta;
    unk38 = afActorRadius;
    unk3c = abCanFloat;
    unk40 = fMaxDistanceFromNavmeshMultSC_uValue_str * afActorHeight;
    unk48 = arOutNodes;
}
}   // namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_ctor

// @f4 0x142557d20  bspathfinding/BSPathingNodeGenerator.cpp:263
namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_operator_call {

struct Element
{
    Element(void* t, uint16_t i, uint32_t c, float x, float y, float z) : target(t), id(i), count(c) { pos.x = x; pos.y = y; pos.z = z; }
    Element(const Element& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    NiPoint3 pos;     // 0x18
};

typedef Element Request;

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    Element* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18

    bool PathSmootherAddNodeForLargeZDeltaFunctor_operator_call(const Request* request);
};

void BSNavmesh_ComputeTriangleZForLocation(void* target, uint16_t id, const NiPoint3* pos, float* z);

bool ScrapArray::PathSmootherAddNodeForLargeZDeltaFunctor_operator_call(const Request* arSource)
{
    const NiPoint3* pp = &arSource->pos;
    Element intersectionLoc(arSource->target, arSource->id, arSource->count, pp->x, pp->y, pp->z);
    BSNavmesh_ComputeTriangleZForLocation(intersectionLoc.target, intersectionLoc.id, pp, &intersectionLoc.pos.z);
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Element));
    if (index != 0xffffffff)
        new (data + index) Element(intersectionLoc);
    return true;
}
}   // namespace ns_PathSmootherAddNodeForLargeZDeltaFunctor_operator_call

// @f4 0x142557e70  bspathfinding/BSPathingNodeGenerator.cpp:324
namespace ns_PathSmootherAddNodeForWaterPath_ctor {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is BSTArrayBase_ctor.
class ArrayBase_BSTArrayBase_ctor
{
public:
    ArrayBase_BSTArrayBase_ctor();

    uint32_t size;
};

bool BSTArrayBase_InitialReserve(ArrayBase_BSTArrayBase_ctor* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    explicit BSScrapArray(uint32_t aiInitialReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(&base, functor, aiInitialReserve, sizeof(T));
    }

    ArrayBase_BSTArrayBase_ctor base;   // 0x18
};



extern const float fMaxDistanceFromNavmeshMultSC_uValue_str;

class PathSmootherAddNodeForWaterPath
{
public:
    PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight);

    BSScrapArray<BSFastNavmeshEdgeLocation> Intersections;  // 0x00
    const BSFastNavmeshEdgeLocation& rStart;                // 0x20
    const BSFastNavmeshEdgeLocation& rEnd;                  // 0x28
    const NiPoint3& rUnitDelta;                             // 0x30
    float fActorRadius;                                     // 0x38
    float fMaxDistanceFromNavmesh;                          // 0x3c
    const NiPoint3& rPointOnPlane;                          // 0x40
    const NiPoint3& rPlaneNormal;                           // 0x48
    BSScrapArray<BSPathingNode>& rOutNodes;                 // 0x50
};

// src: PC_PDB_2019 0x142557e70
PathSmootherAddNodeForWaterPath::PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight)
    : Intersections(32)
    , rStart(arStart)
    , rEnd(arEnd)
    , rUnitDelta(arUnitDelta)
    , fActorRadius(afActorRadius)
    , fMaxDistanceFromNavmesh(fMaxDistanceFromNavmeshMultSC_uValue_str * afActorHeight)
    , rPointOnPlane(arPointOnPlane)
    , rPlaneNormal(arPlaneNormal)
    , rOutNodes(arOutNodes)
{
}
}   // namespace ns_PathSmootherAddNodeForWaterPath_ctor

// @f4 0x142558460  bspathfinding/BSPathingNodeGenerator.cpp:755
namespace ns_WaterPathPathingNodeGenerator_AddPathingNode {

// src: PC_PDB_2019 0x142488f30
class BSPathingLocation {
public:
    explicit BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& location);
    ~BSPathingLocation();

private:
    // src: reasoned from the location and navmesh queries
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned short locationFlags;
    const BSNavmeshInfo* navmeshInfo;
    uint64_t unresolved18;
    uint64_t unresolved20;
    uint64_t unresolved28;
};

// src: PC_PDB_2019 0x1424cace0
class BSPathingNode {
public:
    ~BSPathingNode();

private:
    // src: reasoned from the constructor arguments and element stride
    BSPathingLocation location;
    NiPoint3 tangent;
    uint32_t unresolved3C;
    uint64_t unresolved40;
};

// src: PC_PDB_2019 0x142558de0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::QBuffer())[index];
    }

    void RemoveLast()
    {
        (*this)[size - 1].~T();
        --size;
    }
};

// src: PC_PDB_2019 0x142558de0
// Q14: The by-value tangent uses an indirect argument with a separate copy.
uint32_t BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(BSTArray<BSPathingNode, BSScrapArrayAllocator>* nodes,
                       BSPathingLocation location, const NiPoint3& tangent);

// src: RTTI
struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) = 0;

    // src: reasoned from the array used to append generated nodes
    BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
};

struct WaterPathPathingNodeGenerator : IPathingNodeGenerator {
    bool AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent) override;

    const GenerateNodeForArcParameters& rArcParameters;
    float fActorRadius;
    float fActorHeight;
    NiPoint3 PlaneOrigin;
    NiPoint3 PlaneNormal;
};

namespace {

// src: PC_PDB_2019 0x14255a6a0
struct WaterNodeAndTangentModifyFunctor {
    WaterNodeAndTangentModifyFunctor(const NiPoint3& origin, const NiPoint3& normal)
        : planeOrigin(origin), planeNormal(normal)
    {
    }

    const NiPoint3& planeOrigin;
    const NiPoint3& planeNormal;

    bool operator()(BSPathingNode& node) const;

    bool ModifyLast(const IPathingNodeGenerator& generator) const
    {
        auto& nodes = *generator.pNodes;
        const uint32_t nodeCount = nodes.size;
        BSPathingNode* const nodeData = static_cast<BSPathingNode*>(nodes.QBuffer());
        return (*this)(nodeData[nodeCount - 1]);
    }
};

}  // namespace

// src: PC_PDB_2019 0x142558460
bool WaterPathPathingNodeGenerator::AddPathingNode(const BSFastNavmeshEdgeLocation& arLocation, const NiPoint3& arTangent)
{
    {
        NiPoint3 waterModifier = { arTangent.x, arTangent.y, arTangent.z };
        BSTArray_Add_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation_NiPoint3(pNodes, BSPathingLocation(arLocation), waterModifier);
    }

    // Q14: Apply the modifier to the last node after both plane references are set.
    const bool modified = WaterNodeAndTangentModifyFunctor(PlaneOrigin, PlaneNormal).ModifyLast(*this);
    if (!modified) {
        pNodes->RemoveLast();
    }
    return modified;
}
}   // namespace ns_WaterPathPathingNodeGenerator_AddPathingNode

// @f4 0x14255a570  bspathfinding/BSPathingNodeGenerator.cpp:386
namespace ns_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call {
extern "C" const float NiPoint3_ZERO_z;

struct BSFastNavmeshEdgeHandle
{
    const BSNavmesh* pNavmesh;
    uint16_t usTriangleIndex;
    __declspec(align(8)) uint32_t uiEdgeIndex;

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arHandle)
        : pNavmesh(arHandle.pNavmesh), usTriangleIndex(arHandle.usTriangleIndex),
          uiEdgeIndex(arHandle.uiEdgeIndex)
    {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation)
        : BSFastNavmeshEdgeHandle(arLocation)
    {
        Location.x = arLocation.Location.x;
        Location.y = arLocation.Location.y;
        Location.z = arLocation.Location.z;
    }
};


enum ANGLE_DIRECTION
{
    COUNTERCLOCKWISE,
    CLOCKWISE
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arLocation);
    BSPathingLocation(const BSPathingLocation& arLocation);

private:
    uint64_t storage[6];
};

class BSPathingNode
{
public:
    ~BSPathingNode();

private:
    uint64_t storage[9];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class First, class Second>
    unsigned int Add(First first, Second second);

    unsigned int GetSize() const { return this->size; }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->data)[index];
    }

    T& Last()
    {
        const unsigned int count = this->size;
        T* pItems = static_cast<T*>(this->data);
        return pItems[count - 1];
    }

    void RemoveLast()
    {
        (*this)[GetSize() - 1].~T();
        --this->size;
    }
};

namespace
{
    struct WaterNodeAndTangentModifyFunctor
    {
        bool operator()(BSPathingNode& arNode) const;
    };

    template <class T>
    struct NodeAndTangentFunctor
    {
        bool operator()(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
                        const BSPathSmootherPOV& arPOV,
                        const BSFastNavmeshEdgeLocation& arLocation) const;

        BSTArray<BSPathingNode, BSScrapArrayAllocator>* pNodes;
        const T* pModify;
    };

    struct Tangent
    {
        const NiPoint3& vector;

        operator NiPoint3() const
        {
            NiPoint3 point = { vector.x, vector.y, vector.z };
            return point;
        }
    };

    // src: PC_PDB_2019 0x14255a570
    template <>
    bool NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>::operator()(
        const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir,
        const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const
    {
        BSFastNavmeshEdgeLocation newNodeLocation = arLocation;
        NiPoint3 tangent;
        tangent.z = NiPoint3_ZERO_z;
        tangent.x = arAngle.fSin;
        tangent.y = arAngle.fCos;
        if (aeDir == COUNTERCLOCKWISE)
            tangent.x = -tangent.x;
        else
            tangent.y = -tangent.y;

        const float scale = arPOV.SphereData.fRadius * 3.0f;
        tangent.x *= scale;
        tangent.y *= scale;
        tangent.z *= scale;

        const Tangent scaled = { tangent };
        pNodes->Add<BSPathingLocation, NiPoint3>(BSPathingLocation(newNodeLocation), scaled);
        const bool result = (*pModify)(pNodes->Last());
        if (!result)
            pNodes->RemoveLast();
        return result;
    }
}
}   // namespace ns_NodeAndTangentFunctor_WaterNodeAndTangentModifyFunctor_operator_call

// @f4 0x14255a9a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& other) : BSFastNavmeshEdgeHandle(other), Location(other.Location) {}
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int Add(const T& aValue);
private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};
// src: PC_PDB_2019 0x14255a9a0
template <>
unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add(const BSFastNavmeshEdgeLocation& aValue)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSFastNavmeshEdgeLocation));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<const BSFastNavmeshEdgeLocation&>(uiIndex, 1, aValue);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add
