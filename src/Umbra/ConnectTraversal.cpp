// Functions of Umbra/ConnectTraversal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14290b440
struct StandInContext {
    uint8_t pad0[8];
    uint8_t allocator[0x2c];
    uint32_t status;
};

struct StandInSlot {
    int32_t key;
    int32_t value;
};

struct StandInTable {
    void* allocator;
    uint32_t* bits;
    uint32_t* bitsHalf;
    int32_t count;
    int32_t used;
    uint8_t pad[0x1f60 - 0x20];
    StandInSlot slots[2000];
};

uint32_t* Umbra_StackAlloc_allocate(void* allocator, size_t size, size_t align);

// src: reasoned
StandInTable* Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor(StandInTable* self, StandInContext* ctx, int32_t count) {
    self->count = count;
    self->allocator = ctx->allocator;
    self->used = 0;
    StandInSlot* p = self->slots;
    for (int32_t i = 1999; i >= 0; i--) {
        p->key = -1;
        p->value = 0;
        p++;
    }
    int32_t words = ((count + 31) >> 5) * 2;
    uint32_t* block = Umbra_StackAlloc_allocate(self->allocator, (size_t)words * 4 + 0x10, 0);
    block[0] = words;
    self->bits = block + 4;
    if (self->bits == 0) {
        ctx->status = 2;
    } else {
        self->bitsHalf = self->bits + ((count + 31) >> 5);
        memset(self->bits, 0, (size_t)((self->count + 31) >> 5) * 8);
    }
    return self;
}

// @f4 0x14290ba80
struct Object {
    void* owner;  // 00
    char* data;   // 08
};
void Umbra_StackAlloc_deallocate(void* owner, void* block);

// Frees the data's block (16 bytes before it) through the owner, if there is data.
void Umbra_ConnectTraversal_Umbra_ClusterPathNode_dtor(Object* object)
{
    char* data = object->data;
    if (data) {
        Umbra_StackAlloc_deallocate(object->owner, data - 0x10);
    }
}

// @f4 0x14290f2f0
namespace Umbra
{
    // src: PDB 1.10.155 (ClusterPathNode is returned through a hidden pointer, so it has a constructor)
    struct ClusterPathNode
    {
        ClusterPathNode() : cluster(0), parent(0) {}
        int cluster;  // src: reasoned (bit index into the reached mask)
        int parent;   // src: reasoned (second word of the path node)
    };

    // src: PDB 1.10.155 Umbra::ConnectTraversal<T>; a binary min-heap of nodes keyed by float cost
    template <class T>
    class ConnectTraversal
    {
    public:
        T removeFirst(float& cost);  // src: PDB 1.10.155

        void* m_query;           // src: reasoned (+0x00)
        void* m_tome;            // src: reasoned (+0x08)
        unsigned int* m_reached; // src: reasoned (+0x10, one bit per cluster)
        int m_capacity;          // src: reasoned (+0x18)
        int m_count;             // src: reasoned (+0x1c)
        float m_keys[2000];      // src: reasoned (+0x20)
        T m_nodes[2000];         // src: reasoned (+0x1f60)
    };

    // src: PDB 1.10.155 ?removeFirst@?$ConnectTraversal@UClusterPathNode@Umbra@@@Umbra@@QEAA?AUClusterPathNode@2@AEAM@Z
    template <class T>
    T ConnectTraversal<T>::removeFirst(float& cost)
    {
        cost = m_keys[0];
        T first = m_nodes[0];

        if (--m_count != 0)
        {
            int count = m_count;  // Q14: count is read back inside the block (sets the register order of the sift loop)
            float lastKey = m_keys[count];
            T lastNode = m_nodes[count];

            float* keys = m_keys;  // Q14: local keys pointer declared next to the loop (sets the register order of the sift loop)
            int hole = 0;
            int child = 1;
            while (child < count)
            {
                if (child + 1 < count && keys[child] >= keys[child + 1])
                    child++;
                if (keys[child] >= lastKey)
                    break;
                keys[hole] = keys[child];
                m_nodes[hole] = m_nodes[child];
                hole = child;
                child = 2 * child + 1;
            }
            keys[hole] = lastKey;
            m_nodes[hole] = lastNode;
        }

        unsigned int* reached = m_reached;  // Q14: local pointer for the bit set (matches the shift-count load order)
        reached[first.cluster >> 5] |= 1 << (first.cluster & 31);
        return first;
    }

    template class ConnectTraversal<ClusterPathNode>;
}

// @f4 0x14290fc00
// Umbra_ConnectTraversal_Umbra_ClusterPathNode_updateNode: pushes a node into a min-heap keyed by priority. A node already in the heap
// (tracked in a bitset) gets its priority updated instead. Returns true.

struct HeapNode
{
    int id;
    int extra;
};

struct NodeHeap
{
    bool Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey(float* a_priority, HeapNode* a_node);

    int count;
    float priorities[0x7d0];
    HeapNode nodes[0x7d0];
};

struct OpenSet
{
    bool Umbra_ConnectTraversal_Umbra_ClusterPathNode_updateNode(HeapNode a_node, float a_priority);

    void* unk00;
    unsigned int* members;
    unsigned char pad10[0xc];
    NodeHeap heap;
};

bool OpenSet::Umbra_ConnectTraversal_Umbra_ClusterPathNode_updateNode(HeapNode a_node, float a_priority)
{
    long long word = a_node.id >> 5;
    unsigned int mask = 1u << (a_node.id & 0x1f);
    if (members[word] & mask) {
        return heap.Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey(&a_priority, &a_node);
    }
    int index = heap.count++;
    while (index > 0) {
        int parent = ((index + 1) >> 1) - 1;
        float parentPriority = heap.priorities[parent];
        if (a_priority >= parentPriority) {
            break;
        }
        heap.priorities[index] = parentPriority;
        heap.nodes[index] = heap.nodes[parent];
        index = parent;
    }
    heap.priorities[index] = a_priority;
    heap.nodes[index] = a_node;
    members[word] |= mask;
    return true;
}
