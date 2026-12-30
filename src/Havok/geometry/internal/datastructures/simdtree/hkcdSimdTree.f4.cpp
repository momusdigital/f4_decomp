// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141838df0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1205
namespace ns_hkcdDynamicSimdTree_checkIntegrity {
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct Node : hkcdFourAabb {
        unsigned m_data[4];
    };
    hkArray<Node> m_nodes;
    virtual void checkIntegrity() const;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    struct Location {
        unsigned m_node : 30;
        unsigned m_child : 2;
    };
    hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
    hkArray<Location> m_nodesParents, m_leafLocations;
    __forceinline unsigned getLeafData(const Location* target) const {
        const Location& loc = *target;
        unsigned parent = loc.m_node;
        unsigned child = loc.m_child;
        return m_nodes.begin()[parent].m_data[child];
    }
    virtual void checkIntegrity() const;
};

extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];

static __forceinline void reportTreeError(int id, const char* message, int line) {
    char buffer[512];
    hkErrStream stream(buffer, sizeof(buffer));
    stream << message;
    if (hkError::messageError(id, buffer, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", line))
        __debugbreak();
}

// src: PC_PDB_2019 0x141838df0
void hkcdDynamicSimdTree::checkIntegrity() const {
    hkcdSimdTree::checkIntegrity();
    for (int i = 0; i < m_leafLocations.getSize(); ++i) {
        const Location& loc = m_leafLocations[i];
        if (loc.m_node && loc.m_node != 0xfffffff) {
            unsigned value = getLeafData(&loc);
            unsigned encoded = (unsigned(i) << 1) | 1;
            if (value != encoded) reportTreeError(0x237bbadd, "Invalid leaf informations.", 1218);
        }
    }

    hkInplaceArray<int, 64> stack;
    stack.pushBackUnchecked(1);
    hkArray<hkUint8> used;
    used.setSize(m_nodes.getSize(), 0);
    do {
        const hkLong nodeIndex = stack.back();
        stack.popBack();
        const Node& node = m_nodes.begin()[nodeIndex];
        used.begin()[nodeIndex] = 1;
        for (int child = 0; child < 4; ++child) {
            unsigned data = node.m_data[child];
            if (!data) continue;
            if (data & 1) {
                unsigned index = data >> 1;
                const Location& loc = m_leafLocations[index];
                if (loc.m_node != unsigned(nodeIndex) || loc.m_child != unsigned(child))
                    reportTreeError(0x236bb5de, "Invalid handle location.", 1240);
                if (index >= unsigned(m_leafLocations.getSize()))
                    reportTreeError(0x236bb5df, "Leaf data out-of-range.", 1244);
            } else {
                unsigned index = data >> 1;
                Location loc = m_nodesParents[index];
                if (loc.m_node != unsigned(nodeIndex) || loc.m_child != unsigned(child))
                    reportTreeError(0x236bb5dd, "Invalid parent.", 1253);
                stack.pushBack(index);
            }
        }
    } while (stack.getSize());

    for (int i = 0; i < m_nodes.getSize(); ++i) {
        if (!used[i]) continue;
        const Node& node = m_nodes[i];
        __m128i validData = _mm_load_si128(reinterpret_cast<const __m128i*>(node.m_data));
        int mask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(validData, _mm_setzero_si128())));
        const Location& parent = m_nodesParents[i];
        if (mask) {
            if (!parent.m_node && i != 1)
                reportTreeError(0xb35ef6ef, "Invalid parent from valid node.", 1271);
            if (parent.m_node && hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask] < 2)
                reportTreeError(0xb35ef6ef, "Node contains only one valid child.", 1276);
        } else if (parent.m_node)
            reportTreeError(0xb35ef6ef, "Valid parent from invalid node.", 1281);
    }
}
}   // namespace ns_hkcdDynamicSimdTree_checkIntegrity

// @f4 0x14183ac40  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1569
namespace ns_hkcdDynamicSimdTree_allocateNode {
// src: PC_PDB_2019 0x14183ac40
// int hkcdDynamicSimdTree::allocateNode(bool hasThreadContext) (Havok/Geometry/Internal/DataStructures/SimdTree/
// hkcdSimdTree.cpp): takes a node from the free list, or appends a cleared one.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// HK_QUADREAL_MAX, HK_QUADREAL_MINUS_MAX
extern const hkQuadFloat32 g_vectorfConstants_33_m128_f32_0;
extern const hkQuadFloat32 g_vectorfConstants_38_m128_f32_0;

// src: Havok (hkCriticalSection on Windows, a CRITICAL_SECTION)
class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(m_section)); }
    void leave() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(m_section)); }

    __declspec(align(8)) char m_section[0x28];
};

// src: Havok (hkcdSimdTree)
struct hkcdSimdTree
{
    // src: Havok (hkcdSimdTree::Node: four children's AABBs in SoA form, and their data)
    struct Node
    {
        void clear()
        {
            lx.m_quad = g_vectorfConstants_33_m128_f32_0;
            ly.m_quad = g_vectorfConstants_33_m128_f32_0;
            lz.m_quad = g_vectorfConstants_33_m128_f32_0;
            hx.m_quad = g_vectorfConstants_38_m128_f32_0;
            hy.m_quad = g_vectorfConstants_38_m128_f32_0;
            hz.m_quad = g_vectorfConstants_38_m128_f32_0;
            m_data[2] = 0;
            m_data[3] = 0;
            m_data[0] = 0;
            m_data[1] = 0;
        }

        hkVector4f lx, hx, ly, hy, lz, hz;  // 00
        hkUint32 m_data[4];                 // 60
    };

    void* m_buildContext;                                   // 00
    hkArray<Node, hkContainerHeapAllocator> m_nodes;        // 08
};

// src: PC_PDB_2019 (hkcdDynamicSimdTree, 0x288 bytes)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    struct Location
    {
        hkUint32 m_data;
    };

    int allocateNode(bool hasThreadContext);

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;             // 018
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;              // 128
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;                 // 238
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;              // 248
    hkCriticalSection m_allocationLock;                                         // 258
    int m_numAllocations;                                                       // 280
};

int hkcdDynamicSimdTree::allocateNode(bool hasThreadContext)
{
    if (hasThreadContext)
        m_allocationLock.enter();
    m_numAllocations++;

    int nodeIndex;
    if (m_freeNodes.getSize())
    {
        nodeIndex = m_freeNodes.back();
        m_freeNodes.popBack();
    }
    else
    {
        const Node* prevNodePtr = m_nodes.begin();
        nodeIndex = m_nodes.getSize();
        m_nodes.expandOne().clear();
        m_nodesParents.expandOne().m_data = 0;
        if (hasThreadContext && m_nodes.begin() != prevNodePtr)
        {
            if (1)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Nodes array has been reallocated, this will break the data-structure in multithreaded.";
                if (hkError::messageError(0xfdbc34be, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1591))
                {
                    __debugbreak();
                }
            }
        }
    }

    if (hasThreadContext)
        m_allocationLock.leave();
    return nodeIndex;
}
}   // namespace ns_hkcdDynamicSimdTree_allocateNode
