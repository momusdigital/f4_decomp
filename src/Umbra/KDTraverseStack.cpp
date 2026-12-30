// Functions of Umbra/KDTraverseStack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1428e1da0
namespace ns_Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1 {
struct RankTable {
    const unsigned* counts;
    unsigned layout;
};
extern int Umbra_KDRankLUT_lookup(const RankTable& table, int index);

struct TreePoint {
    float coord[3];
};

struct NodeBounds {
    TreePoint lower;
    int node;
    TreePoint upper;
    unsigned char depth, axis, faceMask, flags;
};
struct TraversalEntry {
    NodeBounds bounds;
    int branch;
    unsigned char payload;
};
struct TreeTraversal {
    unsigned rankLayout;
    const unsigned* nodes;
    const unsigned* counts;
    const void* treeData;
    unsigned splitOffset, splitStride;
    int splitCount, nodeCount;
    int top;
    TraversalEntry stack[40];

    unsigned word(int index) const {
        return nodes[static_cast<__int64>(index * 2) >> 5];
    }
    unsigned char axis(int index) const {
        return static_cast<unsigned char>((word(index) >> ((index & 15) * 2)) & 3);
    }
};

static int leafCount(unsigned pairs) {
    // Leaves have both bits set. Count one low bit for each such pair.
    pairs &= (pairs >> 1) & 0x55555555;
    pairs = (pairs & 0x33333333) + ((pairs >> 2) & 0x33333333);
    pairs = (pairs + (pairs >> 4)) & 0x0f0f0f0f;
    pairs += pairs >> 8;
    return (pairs + (pairs >> 16)) & 255;
}

void Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(TreeTraversal& tree, int branches, float split,
                   unsigned char reverse, unsigned char, unsigned char) {
    const int both = branches == 3;
    if (both)
        memcpy(&tree.stack[tree.top + 1].bounds, &tree.stack[tree.top].bounds,
               sizeof(NodeBounds));
    const int order = both & (reverse != 0);
    RankTable ranks = {tree.counts, tree.rankLayout};
    const NodeBounds& current = tree.stack[tree.top].bounds;
    int index = current.node + 1;
    int within = index & 15;
    unsigned pairs = tree.word(index) & ((1u << (within * 2)) - 1);
    int child = 2 * (Umbra_KDRankLUT_lookup(ranks, index) + (within - leafCount(pairs)));
    const int axis = current.axis;

    if (branches & 2) {
        TraversalEntry& entry = tree.stack[tree.top + (both & (order ^ 1))];
        entry.bounds.node = child;
        entry.bounds.axis = tree.axis(child);
        entry.branch = 2;
        entry.bounds.lower.coord[axis] = split;
        ++entry.bounds.depth;
        entry.bounds.faceMask &= ~(1 << (axis * 2));
    }
    if (branches & 1) {
        TraversalEntry& entry = tree.stack[tree.top + order];
        entry.bounds.node = child - 1;
        entry.bounds.axis = tree.axis(child - 1);
        entry.branch = 1;
        entry.bounds.upper.coord[axis] = split;
        ++entry.bounds.depth;
        entry.bounds.faceMask &= ~(2 << (axis * 2));
    }
    tree.top += both;
}
}   // namespace ns_Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1

// @f4 0x1428e3180
namespace ns_Umbra_KDTraverseStack_Umbra_NoUserData_init {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void InitializeTreeTraversal(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace ns_Umbra_KDTraverseStack_Umbra_NoUserData_init

// @f4 0x1428e3810
namespace ns_Umbra_KDTraverseStack_Umbra_NoUserData_traverse {
struct Segment {
    float from[3];
    int position;
    float to[3];
    char mode;
    unsigned char axis;
    unsigned char unk1e;
    unsigned char unk1f;
    int unk20;
    unsigned char value;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
};

struct SampleBuffer {
    char* data;
    unsigned baseOffset;
    int unk0c;
    int count;

    float Get(int i) const { return *(float*)(data + baseOffset + i * 4); }
};

struct Walker {
    void Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(unsigned arg, float f, bool flag, unsigned char v1, unsigned char v2);

    void* unk00;
    void* unk08;
    void* unk10;
    SampleBuffer samples;
    int current;
    Segment segments[4];

    float Sample() const {
        const Segment& s = segments[current];
        int pos = s.position;
        if (pos < samples.count)
            return samples.Get(pos);
        unsigned a = s.axis;
        return (s.to[a] + s.from[a]) * 0.5f;
    }
    void Umbra_KDTraverseStack_Umbra_NoUserData_traverse(unsigned arg);
};

void Walker::Umbra_KDTraverseStack_Umbra_NoUserData_traverse(unsigned arg) {
    if (arg == 0 || segments[current].axis == 3) {
        current--;
        return;
    }
    float f = Sample();
    unsigned char v = segments[current].value;
    Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(arg, f, true, v, v);
}
}   // namespace ns_Umbra_KDTraverseStack_Umbra_NoUserData_traverse

// @f4 0x142902270
namespace ns_Umbra_KDTraverseStack_unsigned_int_pushChildren_1 {
struct State
{
    float unk00[3];
    uint32_t key;
    float unk10[3];
    union {
        uint32_t packed;
        struct {
            uint8_t countByte;
            uint8_t direction;
            uint8_t flags;
            uint8_t unk1f;
        } bytes;
    };
};

struct Node
{
    State state;
    uint32_t type;
    uint32_t value;
};

struct Data
{
    uint8_t unk00[8];
    uint32_t* bitArray;
    uint8_t unk10[0x20];
    int32_t count;
    Node nodes[1];
};

int32_t Umbra_KDTree_rank(Data* data, int32_t key);

inline uint8_t GetDirection(const Data* data, int32_t key)
{
    return (uint8_t)((data->bitArray[(key * 2) >> 5] >> ((key & 0xf) * 2)) & 3);
}

void Umbra_KDTraverseStack_unsigned_int_pushChildren_1(Data* data, int32_t mode, float newValue, uint8_t flag,
                   uint32_t valueA, uint32_t valueB)
{
    int32_t extra = 0;
    int32_t isThree = (mode == 3);

    if (isThree)
    {
        int32_t index = data->count;
        data->nodes[index + 1].state = data->nodes[index].state;
    }

    extra = (flag != 0) & isThree;

    int32_t index = data->count;
    int32_t key = (int32_t)data->nodes[index].state.key;
    int32_t result = Umbra_KDTree_rank(data, key);
    int32_t slot = result + result;
    int32_t direction = data->nodes[data->count].state.bytes.direction;

    if (mode & 2)
    {
        Node& node = data->nodes[data->count + ((extra ^ 1) & isThree)];
        node.state.key = (uint32_t)slot;
        node.state.bytes.direction = GetDirection(data, slot);
        node.value = valueB;
        node.type = 2;
        node.state.unk00[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(1 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    if (mode & 1)
    {
        Node& node = data->nodes[data->count + extra];
        int32_t oddSlot = slot - 1;
        node.state.key = (uint32_t)oddSlot;
        node.state.bytes.direction = GetDirection(data, oddSlot);
        node.type = 1;
        node.value = valueA;
        node.state.unk10[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(2 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    data->count += isThree;
}
}   // namespace ns_Umbra_KDTraverseStack_unsigned_int_pushChildren_1

// @f4 0x142904b50
namespace ns_Umbra_KDTraverseStack_unsigned_int_init {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void Umbra_KDTraverseStack_unsigned_int_init(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace ns_Umbra_KDTraverseStack_unsigned_int_init

// @f4 0x142904c50
bool Umbra_KDTraverseStack_unsigned_int_isEmpty(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x30) == 0xffffffffu;
}

// @f4 0x142905830
namespace ns_Umbra_KDTraverseStack_unsigned_int_traverse {
struct Walker;
void Umbra_KDTraverseStack_unsigned_int_pushChildren_1(Walker* self, unsigned arg, float f, bool flag, int v1, int v2);

struct Segment {
    float from[3];
    int position;
    float to[3];
    char mode;
    unsigned char axis;
    char pad[6];
    int value;
};

extern float real_3f000000;

struct SampleBuffer {
    char* data;
    unsigned baseOffset;
    int pad;
    int count;

    float Get(int i) const { return *(float*)(data + baseOffset + i * 4); }
};

struct Walker {
    char head[0x18];
    SampleBuffer samples;
    int current;
    Segment segments[4];

    float Sample() const {
        const Segment& s = segments[current];
        int pos = s.position;
        if (pos < samples.count)
            return samples.Get(pos);
        unsigned a = s.axis;
        return (s.to[a] + s.from[a]) * real_3f000000;
    }
    void Advance(unsigned arg);
};

// Umbra_KDTraverseStack_unsigned_int_traverse: reasoned name unknown
void Walker::Advance(unsigned arg) {
    if (arg == 0 || segments[current].axis == 3) {
        current--;
        return;
    }
    float f = Sample();
    int v = segments[current].value;
    Umbra_KDTraverseStack_unsigned_int_pushChildren_1(this, arg, f, true, v, v);
}
}   // namespace ns_Umbra_KDTraverseStack_unsigned_int_traverse

// @f4 0x1429106a0
namespace ns_Umbra_KDTraverseStack_int_pushChildren_1 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct State
{
    float unk00[3];
    uint32_t key;
    float unk10[3];
    union {
        uint32_t packed;
        struct {
            uint8_t countByte;
            uint8_t direction;
            uint8_t flags;
            uint8_t unk1f;
        } bytes;
    };
};

struct Node
{
    State state;
    uint32_t type;
    uint32_t value;
};

struct Data
{
    uint8_t unk00[8];
    uint32_t* bitArray;
    uint8_t unk10[0x20];
    int32_t count;
    Node nodes[1];
};

int32_t Umbra_KDTree_rank(Data* data, int32_t key);

inline uint8_t GetDirection(const Data* data, int32_t key)
{
    return (uint8_t)((data->bitArray[(key * 2) >> 5] >> ((key & 0xf) * 2)) & 3);
}

void Umbra_KDTraverseStack_int_pushChildren_1(Data* data, int32_t mode, float newValue, uint8_t flag,
                   uint32_t valueA, uint32_t valueB)
{
    int32_t extra = 0;
    int32_t isThree = (mode == 3);

    if (isThree)
    {
        int32_t index = data->count;
        data->nodes[index + 1].state = data->nodes[index].state;
    }

    extra = (flag != 0) & isThree;

    int32_t index = data->count;
    int32_t key = (int32_t)data->nodes[index].state.key;
    int32_t result = Umbra_KDTree_rank(data, key);
    int32_t slot = result + result;
    int32_t direction = data->nodes[data->count].state.bytes.direction;

    if (mode & 2)
    {
        Node& node = data->nodes[data->count + ((extra ^ 1) & isThree)];
        node.state.key = (uint32_t)slot;
        node.state.bytes.direction = GetDirection(data, slot);
        node.value = valueB;
        node.type = 2;
        node.state.unk00[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(1 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    if (mode & 1)
    {
        Node& node = data->nodes[data->count + extra];
        int32_t oddSlot = slot - 1;
        node.state.key = (uint32_t)oddSlot;
        node.state.bytes.direction = GetDirection(data, oddSlot);
        node.type = 1;
        node.value = valueA;
        node.state.unk10[direction] = newValue;
        ++node.state.bytes.countByte;
        uint8_t mask = (uint8_t)(2 << (2 * direction));
        node.state.bytes.flags &= (uint8_t)~mask;
    }

    data->count += isThree;
}
}   // namespace ns_Umbra_KDTraverseStack_int_pushChildren_1

// @f4 0x142915920
namespace ns_Umbra_KDTraverseStack_int_init {
// src: reasoned names from the tree data, bounds, and initialization state
struct TreeData
{
    int count;
    const uint8_t* nodes;
    const void* splits;
    const void* leaves;
    const void* lookup;
    const void* auxiliary;
};

struct TreeBounds
{
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
};

union BoundMetadata
{
    float component;
    uint32_t bits;
    struct
    {
        uint8_t level;
        uint8_t axis;
        uint8_t mask;
        uint8_t depth;
    } fields;
};

struct TraversalBound
{
    float x;
    float y;
    float z;
    BoundMetadata metadata;

    void CopyFrom(const TraversalBound& bound)
    {
        x = bound.x;
        y = bound.y;
        z = bound.z;

    }
};

struct TraversalBounds
{
    TraversalBound minimum;
    TraversalBound maximum;
};

struct TreeTraversal
{
    TreeData tree;
    int index;
    TraversalBound minimum;
    TraversalBound maximum;
};

// src: reasoned name for initialization of a tree traversal
void Umbra_KDTraverseStack_int_init(TreeTraversal* traversal, const TreeData& tree, const TreeBounds& bounds)
{
    traversal->index = -1;
    traversal->tree = tree;

    if (tree.count != 0)
    {
        TraversalBounds root;
        const uint8_t axis = *tree.nodes & 3;
        root.minimum.metadata.bits = 0;
        root.maximum.metadata.fields.level = 0;
        root.maximum.metadata.fields.mask = 0x3f;
        root.maximum.metadata.fields.depth = 0;
        root.maximum.metadata.fields.axis = axis;
        root.minimum.x = bounds.minX;
        root.minimum.y = bounds.minY;
        root.minimum.z = bounds.minZ;
        root.maximum.x = bounds.maxX;
        root.maximum.y = bounds.maxY;
        root.maximum.z = bounds.maxZ;
        traversal->minimum.CopyFrom(root.minimum);
        traversal->minimum.metadata.component = root.minimum.metadata.component;
        traversal->maximum.CopyFrom(root.maximum);
        traversal->maximum.metadata.component = root.maximum.metadata.component;
        traversal->index = 0;
    }
}
}   // namespace ns_Umbra_KDTraverseStack_int_init
