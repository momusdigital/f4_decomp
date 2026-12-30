// Functions of Umbra/KDTraversal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1428e3140
namespace ns_Umbra_KDTraversal_Umbra_PointTraverse_1_init {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Member10_Object
{
	char data[0x678];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned char u688;
};

unsigned __int64 Umbra_KDTraverseStack_Umbra_NoUserData_init(void*);

void Umbra_KDTraversal_Umbra_PointTraverse_1_init(Object* apThis, void*, void*, Arg3* apArg3)
{
	apThis->u0 = apArg3->u0;
	apThis->u4 = apArg3->u4;
	apThis->u8 = apArg3->u8;
	unsigned int v0 = apArg3->u8;
	unsigned __int64 k102 = Umbra_KDTraverseStack_Umbra_NoUserData_init(&apThis->k10);
	unsigned __int64 v1 = k102;
	apThis->u688 = 1;
}
}   // namespace ns_Umbra_KDTraversal_Umbra_PointTraverse_1_init

// @f4 0x1428e33c0
namespace Umbra
{
    struct NoUserData
    {
    };

    class Vector3
    {
    public:
        float x;
        float y;
        float z;

        float operator[](int i) const { return (&x)[i]; }
    };

    class AABB
    {
    public:
        Vector3 minCorner;
        Vector3 maxCorner;

        AABB(const Vector3& mn, const Vector3& mx) : minCorner(mn), maxCorner(mx) {}

        bool contains(const float* p) const
        {
            return p[0] >= minCorner.x && maxCorner.x >= p[0] &&
                   p[1] >= minCorner.y && maxCorner.y >= p[1] &&
                   p[2] >= minCorner.z && maxCorner.z >= p[2];
        }
    };

    class KDTreeNode
    {
    public:
        Vector3 minCorner;
        int nodeIndex;
        Vector3 maxCorner;
        uint8_t unk1C;
        uint8_t axis;
        uint16_t faceMask;

        AABB getBounds() const { return AABB(minCorner, maxCorner); }
    };

    class KDTraverseStackEntry : public KDTreeNode
    {
    public:
        int side;
        NoUserData userData;
    };

    class DataArray
    {
    public:
        const void* base;
        uint32_t offset;
        int32_t stride;
        int32_t count;

        template<typename T>
        const T& get(int index) const
        {
            return reinterpret_cast<const T*>(reinterpret_cast<const uint8_t*>(base) + offset)[index];
        }

        int getCount() const { return count; }
    };

    class KDTree
    {
    public:
        int32_t nodeCount;
        const uint32_t* nodes;
        const uint32_t* lut;
        DataArray splits;

        float getSplit(const KDTreeNode& node) const
        {
            if (node.nodeIndex < splits.getCount())
                return splits.get<float>(node.nodeIndex);
            // Q14: widening axis to int before indexing keeps the node pointer in rdx at the second split site.
            int splitAxis = node.axis;
            return (node.maxCorner[splitAxis] + node.minCorner[splitAxis]) * 0.5f;
        }
    };

    class KDTraverseStack
    {
    public:
        KDTree tree;
        int top;
        KDTraverseStackEntry entries[40];

        void Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(int sides, float split, bool flag, NoUserData first, NoUserData second);

        inline bool descend(int sides)
        {
            if (entries[top].axis == 3)
                return false;
            Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(sides, tree.getSplit(entries[top]), true, entries[top].userData, entries[top].userData);
            return true;
        }
    };

    class KDTreePointLocator
    {
    public:
        float point[3];
        KDTraverseStack stack;
        bool testRoot;

        bool next(KDTreeNode& outNode, NoUserData& outUserData); // src: reasoned (next-leaf point traversal on Umbra::KDTreePointLocator 0x1429028d0, entered from 0x1428e2450 and 0x1428e33b0)
    };

    // Advance the point traversal stack until the next leaf node containing the query point is yielded.
    bool KDTreePointLocator::next(KDTreeNode& outNode, NoUserData& outUserData)
    {
        while (stack.top != -1)
        {
            KDTraverseStack& traverse = stack;
            bool inside;
            if (testRoot)
            {
                inside = traverse.entries[traverse.top].getBounds().contains(point);
                testRoot = false;
            }
            else
            {
                inside = true;
            }

            bool found = false;
            if (inside)
            {
                // Q14: 64-bit top index shares movsxd r8 across the leaf test and post-split descend without an extra copy.
                ptrdiff_t topIndex = traverse.top;
                if (traverse.entries[topIndex].axis == 3)
                {
                    outNode = traverse.entries[topIndex];
                    outUserData = traverse.entries[topIndex].userData;
                    found = true;
                }
                else
                {
                    int side = point[traverse.entries[topIndex].axis] < traverse.tree.getSplit(traverse.entries[topIndex]) ? 1 : 2;
                    if (traverse.descend(side))
                        continue;
                }
            }
            traverse.top--;
            if (found)
                return true;
        }
        return false;
    }
}

// @f4 0x142904a30
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_getTree(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x142904b00
namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_init {
struct Object {
    char pad00[8];
    char member[0x678];  // 008
    bool ready;          // 680
};
void Umbra_KDTraverseStack_Umbra_NoUserData_init(void* member);

// Runs Umbra_KDTraverseStack_Umbra_NoUserData_init on the member at +8 and marks the object ready.
void Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_init(Object* object)
{
    Umbra_KDTraverseStack_Umbra_NoUserData_init(object->member);
    object->ready = true;
}
}   // namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_init

// @f4 0x142904b20
uint64_t Umbra_KDTraverseStack_unsigned_int_init(uint64_t);

uint64_t Umbra_KDTraversal_MultiPointTraverse_init(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value3;
    const uint64_t callResult1 = Umbra_KDTraverseStack_unsigned_int_init((arg1 + 16));
    *reinterpret_cast<uint8_t*>(arg1 + 0x688) = 1;
    return callResult1;
}

// @f4 0x1429051c0
namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_next {
// src: reasoned layouts (from this function's accesses and the verified sibling traversal 0x1429052e0)
struct TraversalBox
{
    float minimum[3];
    int32_t nodeIndex;
    float maximum[3];
    uint8_t side;
    uint8_t axis;
    uint16_t flags;
};

// In this traversal the entry's mask is a byte (the split call passes it as two byte arguments).
struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint8_t pointMask;
    uint8_t unk25[3];
};

// The split-plane table of the traversal: a float array stored at a byte offset from its base, with an element count.
// Q14: the table is read through this array object's element accessor (as in the verified sibling 0x1429052e0).
struct SplitArray
{
    const uint8_t* data;
    uint32_t offset;
    uint32_t unk24;
    int32_t count;

    int getSize() const { return count; }
    float get(int i) const { return ((const float*)(data + offset))[i]; }
};

struct TraversalStack
{
    uint8_t unk00[0x18];
    SplitArray splits;
    int32_t top;
    TraversalEntry entries[40];
};

// The flag at the end is cleared on each pass, as the sibling's initial-mask flag is.
struct BoxTraversal
{
    void* unk00;
    TraversalStack stack;
    bool useInitialMask;
};

void Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(TraversalStack* stack, int children, float split, bool replaceTop, uint8_t lowerMask,
                   uint8_t upperMask);

// src: reasoned name (unknown; pops entries off a box traversal stack until a leaf box, which it copies out, splitting
// non-leaf boxes at their stored or middle plane; the sibling of the verified 0x1429052e0)
bool Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_next(BoxTraversal* query, TraversalBox* box)
{
    while (query->stack.top != -1)
    {
        if (query->useInitialMask)
            query->useInitialMask = false;

        TraversalStack* stack = &query->stack;
        bool found = false;
        if (stack->entries[stack->top].box.axis == 3)
        {
            *box = stack->entries[stack->top].box;
            found = true;
        }
        else
        {
            ptrdiff_t index = stack->top;
            // Q14: the game tests the top entry's axis a second time here before splitting it (as in 0x1429052e0).
            if (stack->entries[index].box.axis != 3)
            {
                const TraversalBox& split = stack->entries[index].box;
                float position;
                if (split.nodeIndex < stack->splits.getSize())
                    position = stack->splits.get(split.nodeIndex);
                else
                {
                    const int axis = split.axis;
                    position = (split.maximum[axis] + split.minimum[axis]) * 0.5f;
                }
                Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(stack, 3, position, true, stack->entries[index].pointMask,
                              stack->entries[index].pointMask);
                continue;
            }
        }

        --stack->top;
        if (found)
            return true;
    }
    return false;
}
}   // namespace ns_Umbra_KDTraversal_Umbra_TraverseFilter_Umbra_NoUserData_next

// @f4 0x1429052e0
namespace ns_Umbra_KDTraversal_MultiPointTraverse_next {
struct QueryPoint
{
    float x;
    float y;
    float z;
};

struct TraversalBox
{
    float minimum[3];
    int32_t nodeIndex;
    float maximum[3];
    uint8_t side;
    uint8_t axis;
    uint16_t flags;
};

struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint32_t pointMask;
};

// The split-plane table of the traversal: a float array stored at a byte offset from its base, with an element count.
// Q14: the table is read through this array object's element accessor; spelling the same address in the caller
// gives another register for the byte offset.
struct SplitArray
{
    const uint8_t* data;
    uint32_t offset;
    uint32_t unk24;
    int32_t count;

    int getSize() const { return count; }
    float get(int i) const { return ((const float*)(data + offset))[i]; }
};

struct TraversalStack
{
    uint8_t unk00[0x18];
    SplitArray splits;
    int32_t top;
    TraversalEntry entries[40];
};

struct PointTraversal
{
    const QueryPoint* points;
    uint32_t unk08;
    uint32_t initialMask;
    TraversalStack stack;
    bool useInitialMask;
};

bool MultiPointTraverse_filterPoints(PointTraversal* query, TraversalStack** stack, uint32_t mask);
void Umbra_KDTraverseStack_unsigned_int_pushChildren_1(TraversalStack* stack, int children, float split, bool replaceTop, uint32_t lowerMask,
                   uint32_t upperMask);

// src: reasoned name (unknown; pops entries off a box traversal stack until a leaf box holds query points, splitting
// non-leaf boxes at their stored or middle plane)
bool Umbra_KDTraversal_MultiPointTraverse_next(PointTraversal* query, TraversalBox* box, uint32_t* mask)
{
    while (query->stack.top != -1)
    {
        bool active;
        if (query->useInitialMask)
        {
            TraversalStack* current = &query->stack;
            active = MultiPointTraverse_filterPoints(query, &current, query->initialMask);
            query->useInitialMask = false;
        }
        else
        {
            TraversalStack* stack = &query->stack;
            TraversalEntry& entry = stack->entries[stack->top];
            uint32_t remaining = entry.pointMask;
            const float minX = entry.box.minimum[0];
            const float minY = entry.box.minimum[1];
            const float minZ = entry.box.minimum[2];
            const float maxX = entry.box.maximum[0];
            const float maxY = entry.box.maximum[1];
            const float maxZ = entry.box.maximum[2];
            uint32_t accepted = 0;
            int pointIndex = 0;
            while (remaining != 0 && pointIndex < 32)
            {
                unsigned long skipped;
                _BitScanForward(&skipped, remaining);
                pointIndex += skipped;
                const QueryPoint& point = query->points[pointIndex];
                if (point.x >= minX && point.x <= maxX && point.y >= minY && point.y <= maxY && point.z >= minZ &&
                    point.z <= maxZ)
                    accepted |= 1 << pointIndex;
                ++pointIndex;
                remaining >>= skipped + 1;
            }
            if (accepted != 0)
            {
                entry.pointMask = accepted;
                active = true;
            }
            else
                active = false;
        }

        TraversalStack* stack = &query->stack;
        bool found = false;
        if (active)
        {
            if (stack->entries[stack->top].box.axis == 3)
            {
                *box = stack->entries[stack->top].box;
                found = true;
                *mask = stack->entries[stack->top].pointMask;
            }
            else
            {
                ptrdiff_t index = stack->top;
                // Q14: the game tests the top entry's axis a second time here before splitting it.
                if (stack->entries[index].box.axis != 3)
                {
                    const TraversalBox& split = stack->entries[index].box;
                    float position;
                    if (split.nodeIndex < stack->splits.getSize())
                        position = stack->splits.get(split.nodeIndex);
                    else
                        position = (split.maximum[split.axis] + split.minimum[split.axis]) * 0.5f;
                    Umbra_KDTraverseStack_unsigned_int_pushChildren_1(stack, 3, position, true, stack->entries[index].pointMask,
                                  stack->entries[index].pointMask);
                    continue;
                }
            }
        }

        --stack->top;
        if (found)
            return true;
    }
    return false;
}
}   // namespace ns_Umbra_KDTraversal_MultiPointTraverse_next
