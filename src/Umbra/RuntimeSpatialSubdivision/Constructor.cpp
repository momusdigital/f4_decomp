// Functions of Umbra/RuntimeSpatialSubdivision/Constructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <new>

// @f4 0x1428e54f0
namespace ns_Umbra_RuntimeSpatialSubdivision_Constructor_ctor {
struct Container
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    void* items;
    uint32_t unk18;
    int32_t count;
};

bool Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(void* array, int32_t newCount);

Container* Umbra_RuntimeSpatialSubdivision_Constructor_ctor(Container* result, Source* source, void* arg, uint32_t index)
{
    result->unk00 = source;
    result->unk08 = arg;

    result->unk10 = index;
    int32_t needed = (int32_t)(index + 1);
    Source* src = source;
    int32_t oldCount = src->count;

    if (oldCount >= needed)
        return result;

    if (!Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(&src->unk08, needed))
    {
        result->unk00 = 0;
        return result;
    }

    void* items = src->items;
    int32_t grow = src->count - oldCount;
    memset((uint8_t*)items + (size_t)oldCount * 8, 0, (size_t)grow << 2);

    return result;
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Constructor_ctor

// @f4 0x1428e87f0
namespace ns_Umbra_RuntimeSpatialSubdivision_Constructor_constructLeft {
struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int32_t capacity;
};

struct Outer
{
    Inner* inner;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

struct Result
{
    Inner* inner;
    Outer* outer;
    uint32_t count;
};

bool Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(void* allocator, int32_t newCapacity);

void Umbra_RuntimeSpatialSubdivision_Constructor_constructLeft(Outer* outer, Result* result)
{
    uint32_t count = outer->count;
    Inner* inner = outer->inner;
    int32_t oldCapacity = inner->capacity;
    uint32_t newCount = count + 1;
    int32_t required = (int32_t)(newCount + 1);

    if (oldCapacity < required)
    {
        if (!Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(&inner->unk08, required))
        {
            inner = 0;
        }
        else
        {
            int32_t grown = inner->capacity;
            int32_t added = grown - oldCapacity;
            memset((char*)inner->unk10 + (int64_t)oldCapacity * 8, 0, (size_t)added * 4);
        }
    }

    result->inner = inner;
    result->count = newCount;
    result->outer = outer;
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Constructor_constructLeft

// @f4 0x1428e8880
namespace Umbra {

class Allocator;

template <class T>
class Array {
public:
    Allocator* m_allocator;
    T* m_data;
    int32_t m_capacity;
    int32_t m_size;

    bool resize(int32_t newSize);
    int32_t size() const { return m_size; }
    T& operator[](int32_t i) { return m_data[i]; }
    const T& operator[](int32_t i) const { return m_data[i]; }
};

template <class Alloc>
class RuntimeSpatialSubdivision {
public:
    struct Node {
        uint32_t header;
        uint32_t link;
    };

    struct KDSplit {
        uint32_t header;
        uint32_t plane;
    };

    class NodeIterator {
    public:
        RuntimeSpatialSubdivision* m_sd;
        const NodeIterator* m_parent;
        int32_t m_index;

        NodeIterator() : m_sd(0), m_parent(0), m_index(0) {}

        NodeIterator(RuntimeSpatialSubdivision* sd, const NodeIterator* parent, int32_t index)
            : m_sd(sd), m_parent(parent), m_index(index)
        {
            int32_t oldSize = sd->m_nodes.size();
            if (oldSize < index + 1) {
                if (!sd->m_nodes.resize(index + 1)) {
                    m_sd = 0;
                    return;
                }
                memset(&sd->m_nodes[oldSize], 0, (sd->m_nodes.size() - oldSize) * sizeof(uint32_t));
            }
        }

        NodeIterator& operator=(const NodeIterator& other)
        {
            m_sd = other.m_sd;
            m_parent = other.m_parent;
            m_index = other.m_index;
            return *this;
        }

        bool isInlineSplit() const { return (m_sd->m_nodes[m_index].header & 3) == 1; }
        uint32_t getInlineLeftSubtreeSize() const { return m_sd->m_nodes[m_index].header >> 4; }

        const KDSplit& getKDSplit() const
        {
            assert(!isInlineSplit());
            return m_sd->m_splits[m_sd->m_nodes[m_index].header >> 2];
        }

        void getRightChild(NodeIterator& out) const;
    };

    Alloc* m_allocator;
    Array<Node> m_nodes;
    Array<KDSplit> m_splits;
    int32_t m_maxNode;
};

// src: reasoned
template <class Alloc>
void RuntimeSpatialSubdivision<Alloc>::NodeIterator::getRightChild(NodeIterator& out) const
{
    int32_t idx = m_index;
    if (isInlineSplit())
        out = NodeIterator(m_sd, this, idx + 1 + getInlineLeftSubtreeSize());
    else
        out = NodeIterator(m_sd, this, idx + 1 + (getKDSplit().header >> 2));
}

template void RuntimeSpatialSubdivision<Allocator>::NodeIterator::getRightChild(NodeIterator&) const;

} // namespace Umbra

// @f4 0x1428ea2a0
// Target: Umbra_RuntimeSpatialSubdivision_Constructor_finish (174 bytes)
struct Entry1428 { unsigned v; unsigned pad; };
struct Aux1428 { unsigned tag : 2; unsigned count : 30; unsigned pad; };

class Tree {
public:
    char pad0[0x10];
    Entry1428* nodes;
    char pad18[0x10];
    Aux1428* aux;
    int CountFrom(int) const;
};

struct Node1428 { char pad[0x10]; int index; };

struct Iter1428 {
    Tree* tree;
    Node1428* node;
    int pos;
};

void Umbra_RuntimeSpatialSubdivision_Constructor_finish(Iter1428* it)
{
    Node1428* n = it->node;
    if (!n) return;
    int idx = n->index;
    if (it->pos != idx + 1) return;
    Tree* t = it->tree;
    int c = t->CountFrom(it->pos);
    Entry1428* e = &t->nodes[idx];
    unsigned v = e->v;
    if ((v & 3) == 1) {
        e->v = v & 0xf;
        it->tree->nodes[it->node->index].v |= c << 4;
        return;
    }
    if ((v & 3) == 0) {
        t->aux[(int)(v >> 2)].count = c;
    }
}

// @f4 0x1428ede90
namespace ns_Umbra_RuntimeSpatialSubdivision_Constructor_kdSplit {
struct Object {
    uint32_t flags;
    uint32_t unk04;
};

struct Inner {
    uint8_t unk00[0x10];
    Object* entries;
    uint8_t unk18[0x08];
    uint64_t unk20;
    uint64_t* data;
    uint8_t unk30[0x04];
    uint32_t freeCount;
    int32_t count;
};

struct Outer {
    Inner* inner;
    uint8_t unk08[0x08];
    int32_t index;
};

union Packed {
    uint64_t bits;
    struct Parts {
        uint32_t flags;
        float value;
    } parts;
};

bool Umbra_Array_pushBack(void* allocator, Packed* packed);

bool Umbra_RuntimeSpatialSubdivision_Constructor_kdSplit(Outer* outer, uint32_t flags, float value)
{
    uint32_t masked = flags & 3;

    Packed packed;
    packed.parts.value = value;
    packed.parts.flags = masked;

    uint32_t slot;
    if (outer->index > outer->inner->count ||
        (outer->inner->entries[outer->index].flags & 3) != 0)
    {
        if (!Umbra_Array_pushBack(&outer->inner->unk20, &packed))
            return false;
        slot = outer->inner->freeCount - 1;
    }
    else
    {
        slot = outer->inner->entries[outer->index].flags >> 2;
        outer->inner->data[slot] = packed.bits;
    }

    outer->inner->entries[outer->index].flags = slot << 2;

    int32_t* target = &outer->inner->count;
    if (outer->index >= outer->inner->count)
        target = &outer->index;
    outer->inner->count = *target;
    return true;
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Constructor_kdSplit
