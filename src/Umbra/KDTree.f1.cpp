// Functions of Umbra/KDTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1428e29d0
namespace ns_Umbra_KDTree_getMaxDepth {
namespace Umbra
{

// src: reasoned layout (the rank lookup table of a KD tree: its table data and the node count it was built for;
// Umbra_KDRankLUT_lookup reads the data pointer at +0 and the count at +8)
struct KDRankLUT
{
    const unsigned int* m_rankData;
    unsigned int m_lutInfo;

    // Q14: built by a constructor, not an aggregate initializer: with a plain aggregate VS2012's /GS handling
    // keeps the this parameter's home slot free and moves every register save one slot up.
    KDRankLUT(const unsigned int* data, unsigned int info) : m_rankData(data), m_lutInfo(info) {}
};

// Rank of a node index in the lookup table (matched on the site, no map name).
int Umbra_KDRankLUT_lookup(KDRankLUT* lut, int index);

// src: reasoned layout (map class Umbra::KDTree, ?getLUTSize@KDTree@Umbra@@SAHH@Z; node count at +0, two bits per
// node at +8 (3 = leaf), rank table at +0x10)
class KDTree
{
public:
    unsigned int m_lutInfo;
    unsigned int m_unused;
    const unsigned int* m_nodeData;
    const unsigned int* m_rankData;

    int getMaxDepth() const;
};

struct TraverseEntry
{
    int remaining;
    int index;
};

// src: reasoned name (Umbra_KDTree_getMaxDepth: the maximum depth of the KD tree, walked with an explicit 40-entry stack;
// returns -1 when the stack would overflow)
int KDTree::getMaxDepth() const
{
    const unsigned int* nodeData = this->m_nodeData;
    int depth = 0;
    int maxDepth = 0;
    TraverseEntry stack[40];
    stack[0].remaining = 2;
    stack[0].index = 0;
    TraverseEntry* entry = stack;
    TraverseEntry* child = entry + 1;
    do
    {
        int nodeIndex = entry->index;
        if (((nodeData[(nodeIndex * 2) >> 5] >> ((nodeIndex & 15) * 2)) & 3) == 3)
        {
            entry->remaining = 0;
            if (depth > maxDepth)
            {
                maxDepth = depth;
                --depth;
                --entry;
                --child;
                continue;
            }
        }
        if (entry->remaining == 0)
        {
            --depth;
            --entry;
            --child;
            continue;
        }
        if (depth >= 39)
            return -1;
        child->remaining = 2;
        // Child index = 2 * (inner nodes before the node) + 1 or + 2: the rank table counts inner nodes up to the
        // node's 16-node word, the leaves in that word before it are counted with a popcount of the leaf pairs.
        // Q14: written out in each branch; as a plain inline helper VS2012 does not inline it (the game has it
        // inline in both branches, with its own table object each time).
        int remaining = entry->remaining--;
        if (remaining == 2)
        {
            int n = entry->index + 1;
            KDRankLUT lut(m_rankData, m_lutInfo);
            unsigned int leaves = nodeData[(n * 2) >> 5] & ((1u << ((n & 15) * 2)) - 1);
            leaves &= (leaves >> 1) & 0x55555555;
            leaves = (leaves & 0x33333333) + ((leaves >> 2) & 0x33333333);
            leaves = (leaves + (leaves >> 4)) & 0x0f0f0f0f;
            leaves += leaves >> 8;
            int leafCount = (leaves + (leaves >> 16)) & 0xff;
            int inner = Umbra_KDRankLUT_lookup(&lut, n) + (n & 15) - leafCount - 1;
            child->index = 2 * inner + 1;
        }
        else
        {
            int n = entry->index + 1;
            KDRankLUT lut(m_rankData, m_lutInfo);
            unsigned int leaves = nodeData[(n * 2) >> 5] & ((1u << ((n & 15) * 2)) - 1);
            leaves &= (leaves >> 1) & 0x55555555;
            leaves = (leaves & 0x33333333) + ((leaves >> 2) & 0x33333333);
            leaves = (leaves + (leaves >> 4)) & 0x0f0f0f0f;
            leaves += leaves >> 8;
            int leafCount = (leaves + (leaves >> 16)) & 0xff;
            int inner = Umbra_KDRankLUT_lookup(&lut, n) + (n & 15) - leafCount - 1;
            child->index = 2 * inner + 2;
        }
        ++depth;
        ++entry;
        ++child;
    } while (depth >= 0);
    return maxDepth + 1;
}

} // namespace Umbra
}   // namespace ns_Umbra_KDTree_getMaxDepth

// @f4 0x1428e2c70
namespace ns_Umbra_KDTree_getPaths {
// Stand-ins for the tree and the lookup table. Their layouts are unproven: only the fields this function
// touches are modelled, at the offsets the instructions use.
namespace Umbra
{
    class KDRankLUT;
}

int Umbra_KDRankLUT_lookup(const Umbra::KDRankLUT* lut, int index);  // lookup (src: PDB 1.10.155, KDRankLUT::lookup)

namespace Umbra
{
    // src: PDB 1.10.155 (class name; the layout below is a stand-in)
    class KDRankLUT
    {
    public:
        KDRankLUT(const unsigned int* countsValue, unsigned int layoutValue)
            : counts(countsValue), rankLayout(layoutValue)
        {
        }

        const unsigned int* counts;
        unsigned int rankLayout;
    };

    // src: PDB 1.10.155 (class name; the layout below is a stand-in)
    class KDTree
    {
    public:
        // src: PDB 1.10.155 (function name and signature)
        void getPaths(unsigned int* paths, int bitsPerNode) const;

        unsigned int word(int index) const
        {
            return unknown008[static_cast<__int64>(index * 2) >> 5];
        }
        unsigned int code(int index) const
        {
            return (word(index) >> (2 * (index & 15))) & 3;
        }
        inline int rightChild(int node) const
        {
            int index = node + 1;
            int within = index & 15;
            KDRankLUT table(unknown010, unknown000);
            unsigned int pairs = word(index) & ((1u << (within * 2)) - 1);
            pairs &= (pairs >> 1) & 0x55555555u;
            pairs = (pairs & 0x33333333u) + ((pairs >> 2) & 0x33333333u);
            pairs = (pairs + (pairs >> 4)) & 0x0f0f0f0fu;
            pairs += pairs >> 8;
            int below = (pairs + (pairs >> 16)) & 255;
            return 2 * (Umbra_KDRankLUT_lookup(&table, index) + (within - below));
        }

        unsigned int unknown000;
        const unsigned int* unknown008;
        const unsigned int* unknown010;
    };
}

namespace Umbra
{
    // PathFrame is a name of ours: two ints per frame
    struct PathFrame
    {
        int branches;
        int node;
    };

    void KDTree::getPaths(unsigned int* paths, int bitsPerNode) const
    {
        PathFrame stack[40];
        stack[0].branches = 2;
        stack[0].node = 0;
        unsigned long long path = 0;
        int depth = 0;
        do
        {
            PathFrame& frame = stack[depth];
            if (code(frame.node) == 3)
                frame.branches = 0;
            unsigned long long bit = 1ULL << depth;
            path &= bit - 1;
            int start = frame.node * bitsPerNode;
            {
                int end = start + bitsPerNode;
                unsigned int mask = ~((1u << (start & 31)) - 1);
                int remain = end - start;
                unsigned int* dest = paths + (static_cast<__int64>(start) >> 5);
                if (mask != ~0u && (start >> 5) != (end >> 5))
                {
                    *dest++ &= ~mask;
                    remain -= 32 - (start & 31);
                    mask = ~0u;
                }
                if (remain >= 32)
                {
                    size_t words = unsigned int(remain) >> 5;
                    __stosd(reinterpret_cast<unsigned long*>(dest), 0, words);
                    dest += words;
                    remain -= int(words) * 32;
                }
                if (remain)
                    *dest &= ~(mask & ((1u << (end & 31)) - 1));
            }
            int pos = start + bitsPerNode - depth;
            paths[static_cast<__int64>(pos - 1) >> 5] |= 1u << ((pos - 1) & 31);
            unsigned long long value = path;
            unsigned int mask = _rotl(1, pos);
            int remaining = depth;
            while (remaining--)
            {
                if (value & 1)
                    paths[static_cast<__int64>(pos) >> 5] |= mask;
                else
                    paths[static_cast<__int64>(pos) >> 5] &= ~mask;
                mask = _rotl(mask, 1);
                ++pos;
                value >>= 1;
            }
            if (!frame.branches)
            {
                --depth;
                continue;
            }
            PathFrame& child = stack[depth + 1];
            child.branches = 2;
            if (frame.branches-- == 2)
            {
                child.node = rightChild(frame.node) - 1;
                path |= bit;
            }
            else
            {
                child.node = rightChild(frame.node);
                path &= ~bit;
            }
            ++depth;
        } while (depth >= 0);
    }
}
}   // namespace ns_Umbra_KDTree_getPaths
