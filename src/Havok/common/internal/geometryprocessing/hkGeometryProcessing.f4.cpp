// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141804d10  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:485
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryProcessing_generateUniformDistribution {
// src: PC_PDB_2019 0x141804d10
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/PseudoRandom/hkPseudoRandomGenerator.h
class hkPseudoRandomGenerator
{
public:
    hkPseudoRandomGenerator(unsigned int s)
    {
        m_seed = hkUint32(s);
        m_current = m_seed;
    }
    hkUint32 m_seed;
    hkUint32 m_current;
};

struct hkGeometry;

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (IFunction, ConstFunction)
struct hkGeometryProcessing
{
    template <typename IN_TYPE, typename OUT_TYPE>
    struct IFunction
    {
        typedef IN_TYPE typeIn;
        typedef OUT_TYPE typeOut;
        virtual ~IFunction() {}
        virtual typeOut evaluate(const typeIn&) const = 0;
    };

    template <typename FUNCTION_TYPE>
    struct ConstFunction : public FUNCTION_TYPE
    {
        ConstFunction(const typename FUNCTION_TYPE::typeOut& value) : m_value(value) {}
        typename FUNCTION_TYPE::typeOut evaluate(const typename FUNCTION_TYPE::typeIn&) const { return m_value; }
        typename FUNCTION_TYPE::typeOut m_value;
    };

    static bool generateUniformDistribution(const hkGeometry& geometry, int numPoints, hkArray<hkVector4f, hkContainerHeapAllocator>& points, int maxIterations, int seed, const IFunction<hkVector4f, float>* densityFunction);
};

// Partial mesh layout from the controller and its mesh calls.
class hkgpConvexHull;
class hkgpMesh : public hkReferencedObject
{
public:
    hkgpMesh();
    virtual ~hkgpMesh();
    void appendFromGeometry(const hkGeometry& geometry, const hkTransformf& transform, int materialIndex, bool weldVertices, bool transformVertices);
    void assignVertexNormals();
    void rebuildTrianglesTree(float margin);
    hkUint8 unknown010[0x30];
    const void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<void*, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    char m_hasErrors;
    bool m_hasPerVertexNormals;
    hkUint8 unknown08A[2];
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/DataStructures/DynamicTree/hkcdDynamicTree.h

// Q14: The SDK inlines the tree insert, remove, update and local array operations.

namespace hkcdDynamicTree
{
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4f m_center;
            hkVector4f m_extent;
        };
        void metricInitialize(const hkAabb& aabb, MetricData& data) const
        {
            aabb.getCenter2(data.m_center);
            aabb.getExtents(data.m_extent);
        }

        template <typename CODEC>
        int metricSelect(const hkAabb& aabb, const CODEC* nodeA, const CODEC* nodeB) const
        {
            MetricData data;
            metricInitialize(aabb, data);
            hkAabb aabbA, aabbB;
            nodeA->getAabb(aabbA);
            nodeB->getAabb(aabbB);
            hkVector4f cA, cB, eA, eB;
            aabbA.getExtents(eA);
            aabbB.getExtents(eB);
            aabbA.getCenter2(cA);
            aabbB.getCenter2(cB);
            cA.sub(data.m_center);
            cB.sub(data.m_center);
            eA.add(data.m_extent);
            eB.add(data.m_extent);
            // Q14: Both costs multiply squared separation by the sum of extents.
            // Keep the second product broadcast until the scalar comparison.
            const hkSimdFloat32 costA = eA.horizontalAdd<3>() * cA.lengthSquared<3>();
            hkVector4f costB;
            costB.setAll(cB.lengthSquared<3>());
            costB.mul(eB.horizontalAdd<3>());
            return (_mm_ucomigt_ss(costA.m_real, costB.m_quad)) ? 1 : 0;
        }
    };

    template <typename HandleType>
    struct CodecRaw
    {
        typedef HandleType Handle;
        static const HandleType INVALID_NODE_HANDLE = 0;
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        hkBool32 isInternal() const { return static_cast<hkBool32>(m_children[0]); }
        HandleType getParent() const { return m_parent; }
        void setParent(const HandleType& p) { m_parent = p; }
        HandleType getChild(int i) const { return m_children[i]; }
        void setChild(int i, const HandleType& c) { m_children[i] = c; }
        HandleType getData() const { return m_children[1]; }
        void setData(HandleType d) { m_children[0] = 0; m_children[1] = d; }
        void getAabb(hkAabb& out) const { out = m_aabb; }
        void setAabb(const hkAabb& in) { m_aabb = in; }
        void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
        hkAabb m_aabb;
        HandleType m_parent;
        HandleType m_children[2];
    };

    struct CodecRawUlong : CodecRaw<hkUlong>
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
    };

    template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
    struct DynamicStorage : METRIC
    {
        typedef CODEC Codec;
        typedef typename CODEC::Handle Handle;
        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
        Handle m_firstFree;
        void releaseAll()
        {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
        DynamicStorage() { releaseAll(); }
        ~DynamicStorage() {}
        hkResult reserveNodes(int numNodes);
        void releaseNode(Handle idx)
        {
            *reinterpret_cast<Handle*>(&m_nodes[static_cast<int>(idx)]) = m_firstFree;
            m_firstFree = idx;
        }
        Handle getNextFreeNode(Handle node) const
        {
            return *reinterpret_cast<const Handle*>(&m_nodes[static_cast<int>(node)]);
        }
        Handle allocateNode()
        {
            if (m_firstFree == 0)
            {
                reserveNodes(1);
            }
            const Handle index = m_firstFree;
            m_firstFree = getNextFreeNode(m_firstFree);
            return index;
        }
    };

    template <typename CODEC>
    struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
    {
    };

    struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
    template <typename STORAGE>
    struct Tree : STORAGE
    {
        typedef typename STORAGE::Codec Codec;
        typedef typename STORAGE::Handle Handle;
        Tree() { m_root = 0; m_numLeaves = 0; m_path = 0; }
        hkUint32 m_numLeaves;
        hkUint32 m_path;
        Handle m_root;

        Codec* getNode(const Handle& i)
        {
            Codec* const nodes = &this->m_nodes[0];
            const hkLong offset = sizeof(Codec) * i;
            return hkAddByteOffset(nodes, offset);
        }
        const Codec* getNode(const Handle& i) const
        {
            const Codec* const nodes = &this->m_nodes[0];
            const hkLong offset = sizeof(Codec) * i;
            return hkAddByteOffsetConst(nodes, offset);
        }
        Handle getIndex(const Codec* n) const { return static_cast<Handle>(n - this->m_nodes.begin()); }
        uint32_t internalIndex(const Handle& parentIdx, const Handle& childIdx) const
        {
            return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
        }
        void replaceChild(const Handle& parentIdx, const Handle& oldChild, const Handle& newChild)
        {
            getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
        }
        Handle getRoot() const { return m_root; }
        hkBool32 updateAabbFromChildrenAndCheckContainment(Handle node, const hkAabb& childAabb)
        {
            Codec* n = getNode(node);
            hkAabb a, b;
            getNode(n->getChild(0))->getAabb(a);
            getNode(n->getChild(1))->getAabb(b);
            hkAabb merged;
            merged.setUnion(a, b);
            n->setAabb(merged);
            return merged.contains(childAabb);
        }

        __forceinline void internalRemove(Handle leaf)
        {
            const Codec* leafNode = getNode(leaf);
            hkAabb leafAabb;
            leafNode->getAabb(leafAabb);
            if (leaf != m_root)
            {
                Codec* parent = getNode(leafNode->getParent());
                Codec* sibling = getNode(parent->getChild(1 - internalIndex(leafNode->getParent(), leaf)));
                if (parent->getParent() != 0)
                {
                    sibling->setParent(parent->getParent());
                    replaceChild(parent->getParent(), leafNode->getParent(), getIndex(sibling));
                    this->releaseNode(leafNode->getParent());
                    Codec* node = getNode(sibling->getParent());
                    do
                    {
                        const Handle next = node->getParent();
                        if (updateAabbFromChildrenAndCheckContainment(getIndex(node), leafAabb))
                        {
                            return;
                        }
                        node = next ? getNode(next) : 0;
                    } while (node);
                }
                else
                {
                    this->releaseNode(m_root);
                    m_root = getIndex(sibling);
                    sibling->setParent(0);
                }
            }
            else
            {
                m_root = 0;
            }
        }

        // Insert the leaf below the least costly sibling.
        __forceinline void internalInsert(Handle leafIndex)
        {
            hkAabb leafAabb;
            getNode(leafIndex)->getAabb(leafAabb);
            // Q14: Preserve the current root across node allocation.
            const Handle root = m_root;
            if (root != 0)
            {
                Codec* newParent = getNode(this->allocateNode());
                Codec* node = getNode(root);
                while (node->isInternal())
                {
                    Codec* children[2] = { getNode(node->getChild(0)), getNode(node->getChild(1)) };
                    node->include(leafAabb);
                    node = children[this->metricSelect(leafAabb, children[0], children[1])];
                }
                const Handle newParentIndex = getIndex(newParent);
                const Handle oldParent = node->getParent();
                if (oldParent)
                {
                    replaceChild(oldParent, getIndex(node), newParentIndex);
                }
                else
                {
                    m_root = newParentIndex;
                }
                newParent->setParent(node->getParent());
                newParent->setChild(0, getIndex(node));
                newParent->setChild(1, leafIndex);
                node->setParent(newParentIndex);
                getNode(leafIndex)->setParent(newParentIndex);
                hkAabb aabb;
                node->getAabb(aabb);
                hkAabb merged;
                merged.setUnion(aabb, leafAabb);
                newParent->setAabb(merged);
            }
            else
            {
                m_root = leafIndex;
                getNode(leafIndex)->setParent(0);
            }
        }

        template <typename DataType>
        __forceinline Handle insert(const hkAabb& aabbToInsert, DataType data)
        {
            const Handle leafIndex = this->allocateNode();
            // Q14: Address the newly allocated leaf in the current node buffer.
            Codec* leaf = &this->m_nodes[0] + leafIndex;
            leaf->setData(data);
            leaf->setAabb(aabbToInsert);
            internalInsert(leafIndex);
            ++m_numLeaves;
            return leafIndex;
        }

        __forceinline void update(Handle leaf, const hkAabb& aabb)
        {
            internalRemove(leaf);
            getNode(leaf)->setAabb(aabb);
            internalInsert(leaf);
        }

        hkResult rebuildBranchSAH(hkUlong handle, hkBool forceRebuild, int numLevels, int numSamples);
        void compactIndices();
    };
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<ElementType>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<ElementType, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<ElementType>(m_localMemory, m_initialCapacity);
    }
    ElementType* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/TreeQueries/hkcdTreeQueries.h
struct hkcdTreeQueriesStacks
{
    template <int StackSize, typename Element>
    struct Dynamic
    {
        Dynamic() : m_stack(StackSize) {}
        ~Dynamic() {}
        hkLocalArray<Element> m_stack;
    };
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY& m_query;
        BaseWrapper(QUERY& q) : m_query(q) {}
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : BaseWrapper<QUERY>
    {
        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        unsigned int m_selectResult;
        ClosestFromPointWrapper(QUERY& q) : BaseWrapper<QUERY>(q) {}
    };

    template <typename TREE, typename STACK, typename QUERY>
    static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

struct hkGeometryProcessingInternals : hkGeometryProcessing
{
    struct NearestFeaturePolicy
    {
        const hkcdDynamicTree::CodecRawUlong* m_leaf;
    };

    static bool generateRandomDistribution(const hkgpMesh& mesh, int numPoints, hkArray<hkVector4f, hkContainerHeapAllocator>& points, hkPseudoRandomGenerator& rndGen);
};

// Storage, initialization flag, and cleanup callback for the default density.
extern unsigned int S1_hkGeometryProcessing;
extern unsigned char unityFunction[sizeof(hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f, float> >)];
extern void atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction();

// src: PC_PDB_2019 0x141804d10
bool hkGeometryProcessing::generateUniformDistribution(const hkGeometry& geometry, int numPoints, hkArray<hkVector4f, hkContainerHeapAllocator>& points, int maxIterations, int seed, const IFunction<hkVector4f, float>* densityFunction)
{
    // Initialize the shared unit-density fallback on first use.
    const unsigned int guard = S1_hkGeometryProcessing;
    if ((guard & 1) == 0)
    {
        S1_hkGeometryProcessing = guard | 1;
        new (unityFunction) ConstFunction<IFunction<hkVector4f, float> >(1.0f);
        atexit(atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction);
    }

    hkPseudoRandomGenerator rndGen(seed);
    const IFunction<hkVector4f, float>* function = densityFunction
        ? densityFunction
        : reinterpret_cast<const IFunction<hkVector4f, float>*>(unityFunction);

    hkgpMesh mesh;
    mesh.appendFromGeometry(geometry, hkTransformf::getIdentity(), -1, false, true);
    mesh.assignVertexNormals();
    mesh.rebuildTrianglesTree(0.0f);

    // Q14: Only relax the newly generated suffix of the array.
    const int initialPointCount = points.getSize();
    if (!hkGeometryProcessingInternals::generateRandomDistribution(mesh, numPoints, points, rndGen))
    {
        return false;
    }

    if (maxIterations > 0)
    {
        hkVector4f* newPoints = points.begin() + initialPointCount;
        // Q14: Keep the SDK array ownership and expose its contiguous handle buffer.
        struct LeafArray : hkArray<hkUlong, hkContainerHeapAllocator>
        {
            using hkArray<hkUlong, hkContainerHeapAllocator>::m_data;
        };
        LeafArray leaves;
        hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> tree;
        leaves.setSize(numPoints);

        // Each leaf points to the weighted centroid it accumulates.
        for (int i = 0; i < numPoints; ++i)
        {
            hkAabb aabb;
            aabb.m_min.setSub(newPoints[i], hkVector4f::getZero());
            aabb.m_max.setAdd(newPoints[i], hkVector4f::getZero());
            aabb.m_min.setXYZ_0(aabb.m_min);
            aabb.m_max.setXYZ_0(aabb.m_max);
            leaves[i] = tree.insert(aabb, reinterpret_cast<hkUlong>(newPoints + i));

            const hkFloat32 densityValue = function->evaluate(newPoints[i]);
            hkSimdFloat32 density;
            density.load<1>(&densityValue);
            newPoints[i].mul(density);
            newPoints[i].setW(density);
        }

        {
            // Q14: Keep the rebuild result local to the compaction step.
            hkResult rebuildResult = tree.rebuildBranchSAH(tree.getRoot(), true, 32, 16);
            if (rebuildResult == HK_SUCCESS)
            {
                tree.compactIndices();
            }
        }

        typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
        typedef hkGeometryProcessingInternals::NearestFeaturePolicy FeaturePolicy;
        hkArray<hkVector4f, hkContainerHeapAllocator> probes;
        const int numProbes = hkMath::clamp(2 * numPoints, 256, 8192);
        probes.reserveExactly(numProbes);

        for (int iteration = 0; iteration < maxIterations; ++iteration)
        {
            probes.clear();
            if (hkGeometryProcessingInternals::generateRandomDistribution(mesh, numProbes, probes, rndGen))
            {
                // Each probe contributes to its closest existing centroid.
                for (int i = 0; i < probes.getSize(); ++i)
                {
                    FeaturePolicy policy;
                    TreeQueries::ClosestFromPointWrapper<FeaturePolicy> query(policy);
                    policy.m_leaf = 0;
                    {
                        // Q14: The heap probe and the stack query are disjoint for this copy.
                        const hkVector4f* __restrict point = &probes[i];
                        query.m_point = *point;
                    }
                    query.m_distanceSquared = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                    query.m_selectResult = 0;
                    {
                        hkcdTreeQueriesStacks::Dynamic<64, hkUlong> stack;
                        TreeQueries::unary(tree, stack, query);
                    }

                    if (policy.m_leaf)
                    {
                        hkVector4f* target = reinterpret_cast<hkVector4f*>(policy.m_leaf->getData());
                        const hkFloat32 densityValue = function->evaluate(probes[i]);
                        hkSimdFloat32 density;
                        density.load<1>(&densityValue);
                        probes[i].mul(density);
                        probes[i].setW(density);
                        target->add(probes[i]);
                    }
                }

                // Normalize centroids before refreshing leaf bounds and weights.
                for (int i = 0; i < numPoints; ++i)
                {
                    hkSimdFloat32 invW;
                    invW.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(newPoints[i].getW());
                    newPoints[i].mul(invW);

                    const hkUlong* slots = leaves.m_data;
                    hkAabb aabb;
                    aabb.m_min.setSub(newPoints[i], hkVector4f::getZero());
                    aabb.m_max.setAdd(newPoints[i], hkVector4f::getZero());
                    aabb.m_min.setXYZ_0(aabb.m_min);
                    aabb.m_max.setXYZ_0(aabb.m_max);
                    tree.update(slots[i], aabb);

                    const hkFloat32 densityValue = function->evaluate(newPoints[i]);
                    hkSimdFloat32 density;
                    density.load<1>(&densityValue);
                    newPoints[i].mul(density);
                    newPoints[i].setW(density);
                }
            }
            else
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkGeometryProcessing_generateUniformDistribution
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141806c90  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:867
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkGeometryProcessing_generateClusters_hkAabb {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// The dynamic AABB tree organizes the input bounds. The sorted tree selects
// the cluster with the most leaves for the next split.
// Layouts follow the debug records. Out-of-line members are declared only.
// Q14: Inline the tree walk and node allocation helpers under the Havok unit flags.

namespace hkcdDynamicTree
{
struct AnisotropicMetric
{
    struct MetricData
    {
        hkVector4f m_center;
        hkVector4f m_extent;
    };
    __forceinline void metricInitialize(const hkAabb &aabb, MetricData &data) const
    {
        aabb.getCenter2(data.m_center);
        aabb.getExtents(data.m_extent);
    }
    template <typename CODEC>
    __forceinline int metricSelect(const MetricData &data, const CODEC *nodeA, const CODEC *nodeB) const
    {
        hkAabb aabbA, aabbB;
        nodeA->getAabb(aabbA);
        nodeB->getAabb(aabbB);
        hkVector4f cA, cB, eA, eB;
        aabbA.getExtents(eA);
        aabbB.getExtents(eB);
        aabbA.getCenter2(cA);
        aabbB.getCenter2(cB);
        cA.sub(data.m_center);
        cB.sub(data.m_center);
        eA.add(data.m_extent);
        eB.add(data.m_extent);
        const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
        const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
        return (costA > costB) ? 1 : 0;
    }
};
template <typename T> struct CodecRaw
{
    typedef T Handle;
    static const T INVALID_NODE_HANDLE = 0;
    hkBool32 isInternal() const
    {
        return (hkBool32)m_children[0];
    }
    bool isLeaf() const
    {
        return m_children[0] == 0;
    }
    T getParent() const
    {
        return m_parent;
    }
    void setParent(const T &p)
    {
        m_parent = p;
    }
    T getChild(int i) const
    {
        return m_children[i];
    }
    void setChild(int i, T c)
    {
        m_children[i] = c;
    }
    T getData() const
    {
        return m_children[1];
    }
    void setData(T d)
    {
        m_children[0] = 0;
        m_children[1] = d;
    }
    void getAabb(hkAabb &out) const
    {
        out = m_aabb;
    }
    void setAabb(const hkAabb &in)
    {
        m_aabb = in;
    }
    void include(const hkAabb &aabb)
    {
        m_aabb.includeAabb(aabb);
    }
    void merge(const hkAabb &a, const hkAabb &b)
    {
        m_aabb.setUnion(a, b);
    }
    hkAabb m_aabb;
    T m_parent;
    T m_children[2];
};
struct CodecRawUint : CodecRaw<hkUint32>
{
};
template <int DUMMY, typename METRIC, typename CODEC> struct DynamicStorage : METRIC
{
    typedef CODEC Codec;
    typedef typename CODEC::Handle Handle;

    struct NodeArray : public hkArray<Codec>
    {
        __forceinline NodeArray()
        {
            m_size = 0;
            m_data = 0;
            m_capacityAndFlags = hkArrayBase<Codec>::DONT_DEALLOCATE_FLAG;
        }
    };

    DynamicStorage() : m_firstFree(0)
    {
    }

    hkResult reserveNodes(int count);

    NodeArray m_nodes;
    Handle m_firstFree;

    __forceinline Handle getNextFreeNode(Handle node) const
    {
        return *reinterpret_cast<const Handle *>(&m_nodes[(int)node]);
    }
    __forceinline Handle allocateNode()
    {
        if (m_firstFree == 0)
        {
            reserveNodes(1);
        }
        const Handle index = m_firstFree;
        m_firstFree = getNextFreeNode(m_firstFree);
        return index;
    }
};

struct DynamicStorage32 : public DynamicStorage<0, AnisotropicMetric, CodecRawUint>
{
};

template <typename STORAGE> struct Tree : public STORAGE
{
    typedef typename STORAGE::Codec Codec;
    typedef typename STORAGE::Handle Handle;
    typedef Codec Node;
    typedef Handle Index;

    Tree()
    {
        m_root = 0;
        m_path = 0;
        m_numLeaves = 0;
    }

    hkResult rebuildBranchSAH(Handle root, hkBool useSah, int maxLeavesPerBranch, int numBins);
    void compactIndices();

    Index getRoot() const
    {
        return m_root;
    }
    Codec *getNode(Handle i)
    {
        return &this->m_nodes[0] + i;
    }
    const Codec *getNode(Handle i) const
    {
        return &this->m_nodes[0] + i;
    }
    Index getIndex(const Codec *node) const
    {
        return Index(node - this->m_nodes.begin());
    }
    bool isLeaf(const Index &i) const
    {
        return getNode(i)->isLeaf();
    }
    int getNodeData(const Index &i) const
    {
        return int(getNode(i)->m_children[1]);
    }
    Index internalIndex(const Handle &parentIdx, const Handle &childIdx) const
    {
        return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
    }
    void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
    {
        getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
    }

    __forceinline void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb &leafAabb)
    {
        Codec *newParent = getNode(this->allocateNode());
        Codec *node = getNode(insertionPoint);
        if (node->isInternal())
        {
            AnisotropicMetric::MetricData data;
            this->metricInitialize(leafAabb, data);
            while (node->isInternal())
            {
                Codec *children[2] = {getNode(node->getChild(0)), getNode(node->getChild(1))};
                node->include(leafAabb);
                node = children[this->metricSelect(data, children[0], children[1])];
            }
        }
        const Handle newParentIndex = getIndex(newParent);
        if (node->getParent() != 0)
        {
            replaceChild(node->getParent(), getIndex(node), newParentIndex);
        }
        else
        {
            m_root = newParentIndex;
        }
        newParent->setParent(node->getParent());
        newParent->setChild(0, getIndex(node));
        newParent->setChild(1, leafIndex);
        node->setParent(newParentIndex);
        getNode(leafIndex)->setParent(newParentIndex);
        hkAabb aabb;
        node->getAabb(aabb);
        aabb.includeAabb(leafAabb);
        newParent->setAabb(aabb);
    }

    __forceinline Index insert(const hkAabb &aabb, int data)
    {
        const Handle leafIndex = this->allocateNode();
        Codec *leaf = getNode(leafIndex);
        leaf->setData(Handle(data));
        leaf->setAabb(aabb);
        hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        if (m_root != 0)
        {
            internalInsert(leafIndex, m_root, leafAabb);
        }
        else
        {
            m_root = leafIndex;
            getNode(leafIndex)->setParent(0);
        }
        ++m_numLeaves;
        return leafIndex;
    }

    // Q14: depth-first successor of a node inside the subtree of root
    __forceinline Index nextLeafOrBranch(Index node, Index root) const
    {
        if (!isLeaf(node))
            return getNode(node)->m_children[0];
        Index parent = getNode(node)->m_parent;
        Index current = node;
        while (parent != root && getNode(parent)->m_children[1] == current)
        {
            current = parent;
            parent = getNode(current)->m_parent;
        }
        Index next = parent ? getNode(parent)->m_children[1] : current;
        if (parent == root && next == current)
            return 0;
        return next;
    }

    __forceinline Index nextNode(const Index &node, const Index &root) const
    {
        return node ? nextLeafOrBranch(node, root) : 0;
    }

    // Q14: leaf count walk; a leaf root counts as one
    __forceinline int countLeaves(const Index &root) const
    {
        int numLeaves = 0;
        if (root)
        {
            if (!isLeaf(root))
            {
                for (Index node = getNode(root)->m_children[0]; node;)
                {
                    numLeaves += isLeaf(node) ? 1 : 0;
                    Index next = nextLeafOrBranch(node, root);
                    node = next;
                }
            }
            else
            {
                numLeaves = 1;
            }
        }
        return numLeaves;
    }

    template <typename ARRAY> __forceinline void collectLeaves(Index root, ARRAY &leaves) const
    {
        if (root)
        {
            if (!isLeaf(root))
            {
                Index node = getNode(root)->m_children[0];
                do
                {
                    if (isLeaf(node))
                        leaves.pushBack(int(node));
                    node = nextNode(node, root);
                } while (node);
            }
            else
            {
                leaves.pushBack(int(root));
            }
        }
    }
    hkUint32 m_numLeaves;
    hkUint32 m_path;
    Handle m_root;
};

typedef Tree<DynamicStorage32> DefaultTree32;
} // namespace hkcdDynamicTree

struct hkSortedTreeBase
{
    struct Prng
    {
        Prng()
        {
            reset();
        }
        void reset()
        {
            m_x = 123456789;
            m_y = 234567891;
            m_z = 345678912;
            m_w = 456789123;
            m_c = 0;
        }
        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };

    struct CompareValues
    {
        template <typename T> static int compare(const T &a, const T &b)
        {
            return a < b ? -1 : (b < a ? 1 : 0);
        }
    };
};

template <typename T, typename COMP = hkSortedTreeBase::CompareValues, typename INDEX = int, int GROWTH = 16>
struct hkSortedTree : public hkSortedTreeBase
{
    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    hkSortedTree(int numNodes = 0)
    {
        clear(numNodes);
    }

    void clear(int numNodes = 0);
    void preAllocateNodes(int numNodes);
    INDEX insert(const T &value);
    INDEX allocateNode();
    void insertNode(INDEX index);
    void removeNode(INDEX node);

    int getSize() const
    {
        return m_size;
    }
    const T &getValue(INDEX node) const
    {
        const Node &n = m_nodes[node];
        return n.m_value;
    }

    INDEX getMax() const
    {
        INDEX node = m_root;
        while (node && m_nodes[node].m_children[1])
            node = m_nodes[node].m_children[1];
        return node;
    }

    void releaseNode(INDEX node)
    {
        m_nodes[node].m_parent = m_free;
        m_free = node;
    }

    void remove(INDEX node)
    {
        removeNode(node);
        releaseNode(node);
        --m_size;
    }

    INDEX getFirst() const
    {
        for (int i = 1; i < m_nodes.getSize(); ++i)
            if (m_nodes[i].m_children[0] != (INDEX)i)
                return (INDEX)i;
        return 0;
    }

    INDEX getNext(INDEX nodeIndex) const
    {
        if (nodeIndex)
        {
            for (int i = nodeIndex + 1; i < m_nodes.getSize(); ++i)
                if (m_nodes[i].m_children[0] != (INDEX)i)
                    return (INDEX)i;
        }
        return 0;
    }

    hkArray<Node> m_nodes;
    int m_size;
    INDEX m_root;
    INDEX m_free;
    Prng m_prng;
};

namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode
{
    __forceinline ClusterQueueNode(const hkcdDynamicTree::DefaultTree32 &tree, hkUint32 node)
        : m_node(int(node)), m_numLeaves(tree.countLeaves(node))
    {
    }

    bool operator<(const ClusterQueueNode &other) const
    {
        return m_numLeaves < other.m_numLeaves;
    }

    int m_node;
    int m_numLeaves;
};
} // namespace hkGeometryProcessingInternals

// Q14: The queue reuses released nodes before growing its storage.
template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX hkSortedTree<T, COMP, INDEX, GROWTH>::allocateNode()
{
    if (m_free == 0)
        this->preAllocateNodes(GROWTH);
    const INDEX index = m_free;
    m_free = m_nodes[index].m_parent;
    return index;
}

template <typename T, typename COMP, typename INDEX, int GROWTH>
inline void hkSortedTree<T, COMP, INDEX, GROWTH>::insertNode(INDEX nodeIndex)
{
    // Use the full node stride, including both child indices and the parent.
    Node *const nodes = &m_nodes[0];
    const hkLong offset = hkLong(sizeof(Node)) * nodeIndex;
    Node &node = *hkAddByteOffset(nodes, offset);
    if (m_root)
    {
        INDEX parentIndex = m_root;
        for (;;)
        {
            Node &parent = m_nodes[parentIndex];
            const int side = COMP::compare(node.m_value, parent.m_value) >= 0;

            const INDEX child = parent.m_children[side];
            if (child)
            {
                parentIndex = child;
            }
            else
            {
                parent.m_children[side] = nodeIndex;
                node.m_parent = parentIndex;
                break;
            }
        }
    }
    else
    {
        m_root = nodeIndex;
        node.m_parent = 0;
    }
    node.m_children[0] = node.m_children[1] = 0;
}

template <typename T, typename COMP, typename INDEX, int GROWTH>
inline INDEX hkSortedTree<T, COMP, INDEX, GROWTH>::insert(const T &value)
{
    if (m_free == 0)
        this->preAllocateNodes(GROWTH);

    INDEX nodeIndex = m_free;
    m_free = m_nodes[m_free].m_parent;

    Node *const storage = &m_nodes[0];
    const hkLong distance = hkLong(sizeof(Node)) * nodeIndex;
    hkAddByteOffset(storage, distance)->m_value = value;

    insertNode(nodeIndex);

    ++m_size;

    return nodeIndex;
}

struct hkGeometryProcessing
{
    static void generateClusters(const hkAabb *aabbs, int numAabbs, int maxClusters,
                                 hkArray<int> &clusterRoots, hkArray<int> &clusterNexts);
};

// src: PC_PDB_2019 0x141806c90
void hkGeometryProcessing::generateClusters(const hkAabb *aabbs, int numAabbs, int maxClusters,
                                            hkArray<int> &clusterRoots, hkArray<int> &clusterNexts)
{
    clusterRoots.clear();
    clusterNexts.clear();
    clusterNexts.setSize(numAabbs, -1);
    if (!numAabbs)
        return;

    if (maxClusters >= numAabbs)
    {
        clusterRoots.setSize(numAabbs);
        for (int i = 0; i < numAabbs; ++i)
            clusterRoots[i] = i;
    }
    else
    {
        hkcdDynamicTree::DefaultTree32 tree;
        hkcdDynamicTree::DefaultTree32 &tr = tree;
        for (int i = 0; i < numAabbs; ++i)
        {
            tr.insert(aabbs[i], i);
        }
        {
            const hkResult res = tr.rebuildBranchSAH(tr.getRoot(), true, 32, 16);
            if (res == HK_SUCCESS)
            {
                tr.compactIndices();
            }
        }

        typedef hkGeometryProcessingInternals::ClusterQueueNode ClusterQueueNode;
        hkSortedTree<ClusterQueueNode> queue;
        queue.preAllocateNodes(maxClusters);
        ClusterQueueNode rootNode(tr, tr.getRoot());
        const ClusterQueueNode &rootRef = rootNode;
        queue.insert(rootRef);
        while (queue.getSize() < maxClusters)
        {
            const int maxNode = queue.getMax();
            const ClusterQueueNode &top = queue.getValue(maxNode);
            const hkcdDynamicTree::DefaultTree32::Node *node = tr.getNode(top.m_node);
            if (node->isLeaf())
                break;
            queue.remove(maxNode);
            queue.insert(ClusterQueueNode(tr, node->m_children[0]));
            queue.insert(ClusterQueueNode(tr, node->m_children[1]));
        }

        hkArray<int> leaves;
        for (int i = queue.getFirst(); i; i = queue.getNext(i))
        {
            leaves.clear();
            tr.collectLeaves(queue.getValue(i).m_node, leaves);
            for (int j = 0; j < leaves.getSize(); ++j)
            {
                leaves[j] = tr.getNodeData(leaves[j]);
            }
            int root = leaves[0];
            clusterRoots.pushBack(root);
            for (int j = 1; j < leaves.getSize(); ++j)
            {
                clusterNexts[root] = leaves[j];
                root = leaves[j];
            }
        }
    }
}
}   // namespace ns_hkGeometryProcessing_generateClusters_hkAabb
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1418078f0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:934
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace ns_hkGeometryProcessing_computeCurvature {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkGeometry and hkGeometryProcessing
struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkGeometryProcessing
{
    template <typename T, int N, typename Allocator>
    struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };

    template <typename T, typename Allocator>
    class HashTable
    {
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numItems;
    };

    static void computeCurvature(hkGeometry& geometry, hkSimdFloat32& maxCurvature);
};

// src: PC_PDB_2019 hkgpTopology and hkgpAbstractMeshDefinitions
class hkgpTopology
{
public:
    template <typename E, typename V, typename T, typename Handle>
    struct Edge
    {
        T* m_triangle;
        unsigned int m_index;

        // Inferred inline accessors. The shared topology stores two
        // direction bits on the neighbor link and cycles indices 1,2,0.
        bool isValid() const { return m_triangle != 0; }

        const Handle& start() const
        {
            return m_triangle->m_vertices[static_cast<int>(m_index)];
        }

        const Handle& end() const
        {
            const int nextIndex = (9LL >> (2 * m_index)) & 3;
            return m_triangle->m_vertices[nextIndex];
        }

        E next() const
        {
            E edge;
            edge.m_triangle = m_triangle;
            edge.m_index = (9 >> (2 * m_index)) & 3;
            return edge;
        }

        const T* adjacent() const
        {
            const hkUint64 link = m_triangle->m_links[static_cast<int>(m_index)];
            return reinterpret_cast<const T*>(link & ~hkUint64(3));
        }

        // The constructor and next() keep boundaries in either direction.
        bool master() const
        {
            const int order = V::compare(start(), end());
            // Q14: preserve the separate ascending case seen in both iterator helpers.
            if (order < 0)
                return true;
            if (order > 0 && adjacent())
                return false;
            return true; // Boundary edge or equal endpoints.
        }
    };
};

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename Base, typename Allocator>
    struct List
    {
        struct Item : Base
        {
            T* m_next;
            T* m_prev;
        };
        Allocator m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned int m_uid;
    };

    template <typename V, typename Base>
    struct Vertex : List<V, Base, hkGeometryProcessing::PoolAllocator<V, 32, hkContainerHeapAllocator> >::Item
    {
    };

    template <typename T, typename Base, typename Handle>
    struct Triangle : List<T, Base, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item
    {
        Handle m_vertices[3];
        hkUint64 m_links[3];
    };
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase {};
    struct BaseTriangle {};
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        hkUint64 m_index;
        int m_lidx;
        int m_numRefs;

        // Inferred indexed vertex ordering used by the generic topology.
        static int compare(const Vertex* a, const Vertex* b)
        {
            return a->m_index < b->m_index ? -1 : a->m_index > b->m_index;
        }
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUint64 m_index;
        int m_set;
        int m_material;
        int m_flags;
        int m_lidx;
    };
    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> {};
};

template <typename E, typename V, typename T, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    struct EdgeIterator
    {
        E m_edge;

        // An end iterator converts to null. The conversion is inferred.
        operator const void*() const
        {
            return m_edge.isValid() ? this : 0;
        }

        // src: PC_PDB_2019 0x14180d1f0
        EdgeIterator& operator++()
        {
            if (m_edge.isValid())
                next();
            return *this;
        }

    private:
        friend class hkgpAbstractMesh;
        // src: PC_PDB_2019 0x14180c200
        EdgeIterator(E first) : m_edge(first)
        {
            if (m_edge.isValid() && !m_edge.master())
                next();
        }

        // src: PC_PDB_2019 0x14180ff80, retained in hkGeometryProcessing.obj.
        // Visit each boundary and one direction of each paired edge.
        void next()
        {
            if (!m_edge.isValid())
                return;
            do
            {
                // Finish this triangle before scanning the head of the next one.
                do
                {
                    m_edge = m_edge.next();
                } while (m_edge.m_index && !m_edge.master());

                if (m_edge.m_index && m_edge.master())
                    return;
                E first;
                first.m_triangle = m_edge.m_triangle->m_next;
                first.m_index = 0;
                m_edge = first;
            } while (m_edge.isValid() && !m_edge.master());
        }
    };

    // src: PC_PDB_2019 0x14180ef10
    EdgeIterator getEdgeIterator() const
    {
        E first;
        first.m_triangle = m_triangles.m_used;
        first.m_index = 0;
        return EdgeIterator(first);
    }

    typedef hkGeometryProcessing::PoolAllocator<V, 32, Allocator> VertexAllocator;
    typedef hkGeometryProcessing::PoolAllocator<T, 32, Allocator> TriangleAllocator;
    typedef typename V::Item Item;
    hkgpAbstractMeshDefinitions::List<V, Item, VertexAllocator> m_vertices;
    hkgpAbstractMeshDefinitions::List<T, Item, TriangleAllocator> m_triangles;
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,
    hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
    hkgpIndexedMesh();
    virtual ~hkgpIndexedMesh();
    void appendFromGeometry(const hkGeometry& geometry);

    struct EdgeMatch { hkgpIndexedMeshDefinitions::Edge m_edge; };
    struct SetInfos { hkArray<int> m_links; };
    hkPointerMap<hkUint64, hkgpIndexedMeshDefinitions::Vertex*, hkContainerHeapAllocator> m_vMap;
    hkGeometryProcessing::HashTable<EdgeMatch, hkContainerHeapAllocator> m_eMap;
    hkArray<hkUint64> m_invalidTriangles;
    int m_nakedEdges;
    hkArray<SetInfos> m_sets;
};

static_assert(sizeof(hkGeometry) == 48 && sizeof(hkGeometry::Triangle) == 16, "geometry");
static_assert(offsetof(hkGeometry, m_vertices) == 16 && offsetof(hkGeometry, m_triangles) == 32, "arrays");
static_assert(sizeof(hkgpIndexedMeshDefinitions::Vertex) == 32, "indexed vertex");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Vertex, m_index) == 16, "vertex index");
static_assert(sizeof(hkgpIndexedMeshDefinitions::Triangle) == 88, "indexed triangle");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Triangle, m_vertices) == 16, "vertex pointers");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Triangle, m_links) == 40, "neighbors");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Triangle, m_index) == 64, "triangle index");
static_assert(sizeof(hkgpIndexedMesh::EdgeIterator) == 16, "edge iterator");
static_assert(sizeof(hkgpIndexedMesh) == 144, "mesh");
static_assert(offsetof(hkgpIndexedMesh, m_triangles) == 40, "triangle list");
static_assert(offsetof(hkgpIndexedMesh, m_vMap) == 64, "vertex map");

// src: PC_PDB_2019 0x1418078f0
void hkGeometryProcessing::computeCurvature(hkGeometry& geometry, hkSimdFloat32& maxCurvature)
{
    hkVector4f* vertices = geometry.m_vertices.begin();
    for (int i = 0; i < geometry.m_vertices.getSize(); ++i)
        vertices[i].zeroComponent<3>();

    hkArray<hkVector4f> normals;
    normals.setSize(geometry.m_triangles.getSize());
    for (int i = 0; i < geometry.m_triangles.getSize(); ++i)
    {
        const hkGeometry::Triangle& tri = geometry.m_triangles[i];
        // Q14: bind the destination before computing the normal.
        hkVector4f& normal = normals[i];
        hkVector4f ab, ac, n;
        ab.setSub(vertices[tri.m_b], vertices[tri.m_a]);
        ac.setSub(vertices[tri.m_c], vertices[tri.m_a]);
        n.setCross(ab, ac);
        n.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal = n;
    }

    hkgpIndexedMesh mesh;
    mesh.appendFromGeometry(geometry);
    maxCurvature.setZero();

    for (hkgpIndexedMesh::EdgeIterator ei = mesh.getEdgeIterator(); ei; ++ei)
    {
        const hkgpIndexedMeshDefinitions::Edge& edge = ei.m_edge;
        const hkgpIndexedMeshDefinitions::Triangle* adjacent = edge.adjacent();
        if (adjacent)
        {
            const hkSimdFloat32 angle = hkVector4fUtil::aCos(
                normals[static_cast<int>(adjacent->m_index)].dot<3>(
                    normals[static_cast<int>(edge.m_triangle->m_index)]));
            // Q14: read endpoints in order, reduce B first, then write A first.
            hkgpIndexedMeshDefinitions::Vertex* const& a = edge.start();
            hkSimdFloat32 wa = vertices[a->m_index].getW();
            hkgpIndexedMeshDefinitions::Vertex* const& b = edge.end();
            hkSimdFloat32 wb = vertices[b->m_index].getW();
            wb.setMax(wb, angle);
            wa.setMax(wa, angle);
            vertices[a->m_index].setW(wa);
            vertices[b->m_index].setW(wb);
            maxCurvature.setMax(maxCurvature, vertices[a->m_index].getW());
            maxCurvature.setMax(maxCurvature, vertices[b->m_index].getW());
        }
    }
}
}   // namespace ns_hkGeometryProcessing_computeCurvature
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")

// @f4 0x141807d90  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:977
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkGeometryProcessing_fixTJunctions {
// src: PC_PDB_2019 0x141807d90
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
extern "C" void hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(void* self, void* other);

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h and hkBitField.inl (hkBitFieldStorage, hkBitFieldBase get/set)
template <class Storage>
struct hkBitFieldStorage
{
	Storage m_words;
	int m_numBits;
	__forceinline hkBitFieldStorage() : m_numBits(0) {}
	~hkBitFieldStorage() {}
	__forceinline unsigned int getOffset() const { return 0; }
};

template <class Storage>
class hkBitFieldBase
{
public:
	__forceinline hkBitFieldBase() {}
	inline ~hkBitFieldBase() {}
	void setSizeAndFill(int startBit, int numBits, int fillValue);
	__forceinline int get(int index) const
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
	}
	__forceinline void set(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}
protected:
	Storage m_storage;
};

typedef hkBitFieldStorage< hkArray<hkUint32, hkContainerHeapAllocator> > hkBitFieldArrayStorage;

class hkBitField : public hkBitFieldBase<hkBitFieldArrayStorage>
{
public:
	__forceinline hkBitField() {}
};

// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (Edge), AbstractMesh/hkgpAbstractMesh.h (List, EdgeIterator, getEdgeIterator), IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)
struct hkGeometry;
struct hkGeometryProcessing
{
	template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
	struct PoolAllocator
	{
		struct Pool;
	private:
		Pool* m_firstPool;
	};
	static void fixTJunctions(hkGeometry& geometry, float maxDistance);
};

class hkgpTopology
{
public:
	typedef hkUlong Uid;
	static __forceinline Uid packUid(void* t, hkUint32 i) { return reinterpret_cast<hkUlong>(t) + (hkUlong)i; }
	template <typename T>
	static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
	{
		i = (hkUint32)(uid & 3);
		uid = hkClearBits(uid, 3);
		t = reinterpret_cast<T*>(uid);
	}
	template <typename T>
	static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
		typedef VERTEX tVertex;
		typedef VERTEX_MEMBER tMVertex;
		typedef TRIANGLE tTriangle;
	protected:
		static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
		static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
	public:
		__forceinline Edge() {}
		__forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		__forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }
		__forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
		__forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
		__forceinline TRIANGLE* triangle() const { return (m_triangle); }
		__forceinline int index() const { return ((int)m_index); }
		__forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
		__forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
		__forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
		__forceinline bool isValid() const { return (triangle() != 0); }
		__forceinline bool isNaked() const { return (!link().isValid()); }
		__forceinline bool isMaster() const { const auto& a = start(); return tVertex::isOrdered(a, end()) || isNaked(); }
	protected:
		tTriangle* m_triangle;
		hkUint32 m_index;
	};
};

struct hkgpAbstractMeshDefinitions
{
	typedef hkgpTopology::Uid Uid;
	template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
	struct List
	{
		struct Item : public BASE
		{
			__forceinline T* next() const { return (m_next); }
			__forceinline T* prev() const { return (m_prev); }
		private:
			T* m_next;
			T* m_prev;
		};
		__forceinline T* getFirst() const { return (m_used); }
	private:
		ListAlloc m_allocator;
		T* m_used;
		int m_numUsed;
		hkUint32 m_uid;
	};
	template <typename VERTEX, typename BASE>
	struct Vertex : public List<VERTEX, BASE>::Item
	{
		typedef typename List<VERTEX, BASE>::Item tBase;
		static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
		{
			const int c((*a).compare(*b));
			if (c < 0) return (true);
			if (c > 0) return (false);
			return (true);
		}
	};
	template <typename TRIANGLE, typename BASE, typename VERTEX>
	struct Triangle : public List<TRIANGLE, BASE>::Item
	{
		typedef typename List<TRIANGLE, BASE>::Item tBase;
		__forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
		__forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
		__forceinline Uid link(int i) const { return (m_links[i]); }
		__forceinline Uid& link(int i) { return (m_links[i]); }
	private:
		VERTEX m_vertices[3];
		Uid m_links[3];
	};
};

struct hkgpIndexedMeshDefinitions
{
	struct VertexBase {};
	struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
	{
		__forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
		hkUlong m_index;
		hkInt32 m_lidx;
		hkInt32 m_numRefs;
	};
	struct BaseTriangle {};
	struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
	{
		hkUlong m_index;
		hkInt32 m_set;
		hkInt32 m_material;
		hkInt32 m_flags;
		hkInt32 m_lidx;
	};
	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>() {}
		Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, e) {}
		Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef TRIANGLE Triangle;
	typedef VERTEX Vertex;
	typedef EDGE Edge;
	typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
	typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename TRIANGLE::tBase, TrianglePoolAllocator> TriangleList;
	struct EdgeIterator
	{
	private:
		friend class hkgpAbstractMesh;
		EdgeIterator() {}
		EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
		Edge m_edge;
	public:
		__forceinline EdgeIterator& operator++() { next(); return (*this); }
		__forceinline EdgeIterator operator++(int) { EdgeIterator i = *this; next(); return (i); }
		__forceinline const Edge& operator()() const { return (m_edge); }
		__forceinline operator const EdgeIterator*() const { return (m_edge.isValid() ? this : 0); }
	private:
		void next();
	};
	__forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }
	VertexList m_vertices;
	TriangleList m_triangles;
};

struct hkGeometry : hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
	hkgpIndexedMesh();
	virtual ~hkgpIndexedMesh();
	void appendFromGeometry(const hkGeometry& geometry);
	hkUint8 m_vMap[0x10];
	hkUint8 m_eMap[0x18];
	hkArray<hkUlong, hkContainerHeapAllocator> m_invalidTriangles;
	int m_nakedEdges;
	hkUint8 unknown07c[4];
	hkUint8 m_sets[0x10];
};

struct hkGeometryUtils
{
	static void weldVertices(hkGeometry& geometry, float maxDistance);
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (TJunctionsQuery layout)
namespace hkGeometryProcessingInternals
{
	struct TJunctionsQuery
	{
		bool m_found;
		hkSimdFloat32 m_distanceSq;
		hkGeometry& m_geometry;
		hkgpIndexedMeshDefinitions::Edge m_edge;
		int m_verticesIndex[3];
		hkVector4f m_verticesPosition[3];
		TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge)
			: m_found(false), m_distanceSq(distanceSq), m_geometry(geometry), m_edge(edge) {}
		bool processLeaf(const struct TJunctionsNodeContext& context);
	};
}

// Dynamic tree stand-ins (layouts as listed for this function's types; the internal template header is not shipped, so these helpers are written plain inline in the class).
namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};
		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}
		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* nodeA, const CODEC* nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);
			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);
			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);
			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};
	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		T getParent() const { return m_parent; }
		void setParent(T p) { m_parent = p; }
		T getChild(int i) const { return m_children[i]; }
		void setChild(int i, T c) { m_children[i] = c; }
		T getData() const { return m_children[1]; }
		void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		void getAabb(hkAabb& out) const { out = m_aabb; }
		void setAabb(const hkAabb& in) { m_aabb = in; }
		void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }
		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};
	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};
	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;
		void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		DynamicStorage() { releaseAll(); }
		~DynamicStorage() {}
		hkResult reserveNodes(int numNodes);
		void releaseNode(Handle idx)
		{
			*&m_nodes[(int)idx] = m_firstFree;
			m_firstFree = idx;
		}
		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}
		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}

			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};
	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;
		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;
		Tree() { m_root = 0; m_numLeaves = 0; m_path = 0; }
		Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		const Codec* getNode(Handle i) const { return this->m_nodes.begin() + i; }
		Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }
		int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}
		void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}
		hkUlong getRoot() const { return m_root; }
		bool isEmpty() const { return m_root == 0; }
		hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		__forceinline void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb)
		{
			Codec* newParent = getNode(this->allocateNode());
			Codec* node = getNode(insertionPoint);
			for (;;)
			{
				const Handle child0 = node->getChild(0);
				if (child0 == 0)
				{
					break;
				}
				AnisotropicMetric::MetricData data;
				this->metricInitialize(leafAabb, data);
				Codec* children[2] = { getNode(child0), getNode(node->getChild(1)) };
				node->include(leafAabb);
				node = children[this->metricSelect(data, children[0], children[1])];
			}
			const Handle newParentIndex = getIndex(newParent);
			if (node->getParent() != 0)
			{
				replaceChild(node->getParent(), getIndex(node), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(node->getParent());
			newParent->setChild(0, getIndex(node));
			newParent->setChild(1, leafIndex);
			node->setParent(newParentIndex);
			getNode(leafIndex)->setParent(newParentIndex);
			hkAabb aabb;
			node->getAabb(aabb);
			aabb.includeAabb(leafAabb);
			newParent->setAabb(aabb);
		}
		hkResult rebuildBranchSAH(unsigned int root, hkBool rebuild, int maxNumLeaves, int minSize);
		template <typename T>
		void copyTo(T& other) const;
	};
	template <typename STORAGE>
	template <typename T>
	__forceinline typename Tree<STORAGE>::Handle Tree<STORAGE>::insert(const hkAabb& aabb, T data)
	{
		const Handle leafIndex = this->allocateNode();
		Codec* leaf = getNode(leafIndex);
		leaf->setData(data);
		leaf->setAabb(aabb);
		hkAabb leafAabb;
		getNode(leafIndex)->getAabb(leafAabb);
		if (m_root != 0)
		{
			internalInsert(leafIndex, m_root, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex)->setParent(0);
		}
		++m_numLeaves;
		return leafIndex;
	}
}

namespace hkGeometryProcessingInternals
{
	struct TJunctionsNodeContext
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		hkAabb m_aabb;
		const hkcdDynamicTree::CodecRawUint* m_node;
		hkUint32 m_index;
	};
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h (constructor, destructor)
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		T* data = hkAllocateStack<T>(capacity);
		this->m_data = data;
		m_localMemory = data;
		this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
	}
	__forceinline ~hkLocalArray()
	{
		if (m_localMemory == this->m_data)
		{
			this->m_size = 0;
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		Dynamic() : m_stack(N) {}
		hkLocalArray<T> m_stack;
	};
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		BaseWrapper(QUERY& q) : m_query(q) {}
	};
	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		AabbOverlapsWithEarlyExitWrapper(QUERY& query) : BaseWrapper<QUERY>(query), m_continue(1) {}
		template <typename NODE_CONTEXT>
		hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, (context.m_aabb.m_max.greaterEqual(m_aabb.m_min)));
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		int select() const { return 0; }
	};
	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

static __forceinline void buildVertexTree(hkGeometry& geometry, hkgpIndexedMesh& mesh, const hkSimdFloat32& maxDist, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& vertexTree)
{
	vertexTree.reserveNodes(geometry.m_vertices.getSize());
	{
		hkBitField processed;
		processed.setSizeAndFill(0, geometry.m_vertices.getSize(), 0);
		for (hkgpIndexedMesh::EdgeIterator ei = mesh.getEdgeIterator(); ei; ++ei)
		{
			if (!ei().isNaked())
			{
				continue;
			}
			const int indices[2] = { (int)ei().start()->m_index, (int)ei().end()->m_index };
			for (int i = 0; i < 2; ++i)
			{
				if (processed.get(indices[i]))
				{
					continue;
				}
				processed.set(indices[i]);
				hkVector4f position; position.load<4, HK_IO_SIMD_ALIGNED>(reinterpret_cast<const hkReal*>(&(geometry.m_vertices[indices[i]])));
				hkAabb aabb;
				aabb.m_min.setSub(position, maxDist);
				aabb.m_max.setAdd(position, maxDist);
				vertexTree.insert(aabb, indices[i]);
			}
		}
	}
	hkResult rebuildResult = vertexTree.rebuildBranchSAH((unsigned int)vertexTree.getRoot(), true, 32, 16);
	if (rebuildResult == HK_SUCCESS && !vertexTree.isEmpty())
	{
		hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> rebuiltTree;
		vertexTree.copyTo(rebuiltTree);
		hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(&rebuiltTree.m_nodes, &vertexTree.m_nodes);
		const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::Handle firstFree = rebuiltTree.m_firstFree;
		rebuiltTree.m_firstFree = vertexTree.m_firstFree;
		vertexTree.m_firstFree = firstFree;
		vertexTree.m_root = 1;
		rebuiltTree.m_nodes.clearAndDeallocate();
	}
}

static __forceinline void testOverlaps(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& vertexTree, const hkAabb& bounds, hkGeometryProcessingInternals::TJunctionsQuery& query)
{
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> wrapper(query);
	wrapper.m_aabb = bounds;
	hkcdTreeQueriesStacks::Dynamic<64, unsigned int> stack;
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(vertexTree, stack, wrapper);
}

static __forceinline bool splitEdge(hkGeometry& geometry, const hkgpIndexedMesh::Edge& edge, const hkSimdFloat32& maxDistanceSq, const hkSimdFloat32& twiceMaxDist, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& vertexTree)
{
	const hkLong startIndex = (int)edge.start()->m_index;
	const hkLong endIndex = (int)edge.end()->m_index;
	hkVector4f edgeVector;
	edgeVector.setSub(geometry.m_vertices.begin()[startIndex], geometry.m_vertices.begin()[endIndex]);
	hkVector4f sq; sq.setDot<3>(edgeVector, edgeVector);
	const hkVector4f& squared = sq;
	const __m128& zero = _mm_cmple_ps(sq.getQuad(), _mm_setzero_ps());
	hkVector4f inv; inv.m_quad = _mm_rsqrt_ps(squared.m_quad);
	hkVector4f three; three.load<4, HK_IO_SIMD_ALIGNED>(reinterpret_cast<const hkFloat32*>(hkMath::hkSse_floatThree));
	hkVector4f half; half.m_quad = *reinterpret_cast<const hkQuadFloat32*>(hkMath::hkSse_floatHalf);
	hkVector4f correction = sq; correction.mul(inv); correction.mul(inv);
	inv.mul(half);
	three.sub(correction);
	three.mul(inv);
	three.mul(sq);
	three.m_quad = _mm_andnot_ps(zero, three.m_quad);
	if (hkSimdFloat32::convert(three.m_quad) <= twiceMaxDist)
	{
		return false;
	}
	const hkVector4f& a = geometry.m_vertices.begin()[startIndex];
	const hkVector4f& b = geometry.m_vertices.begin()[endIndex];
	hkAabb bounds;
	bounds.m_min.setMin(a, b);
	bounds.m_max.setMax(a, b);
	hkGeometryProcessingInternals::TJunctionsQuery query(maxDistanceSq, geometry, edge);
	query.m_verticesIndex[0] = static_cast<int>(startIndex);
	query.m_verticesIndex[1] = static_cast<int>(endIndex);
	query.m_verticesIndex[2] = (int)edge.apex()->m_index;
	query.m_verticesPosition[0] = geometry.m_vertices[query.m_verticesIndex[0]];
	query.m_verticesPosition[1] = geometry.m_vertices[query.m_verticesIndex[1]];
	query.m_verticesPosition[2] = geometry.m_vertices[query.m_verticesIndex[2]];
	testOverlaps(vertexTree, bounds, query);
	return query.m_found;
}

// src: PC_PDB_2019 0x141807d90
void hkGeometryProcessing::fixTJunctions(hkGeometry& geometry, float maxDistance)
{
	const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(maxDistance);
	hkSimdFloat32 maxDist;
	maxDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), distance);
	const hkSimdFloat32 maxDistanceSq = maxDist * maxDist;
	const hkSimdFloat32 twiceMaxDist = maxDist + maxDist;
	for (int iteration = 0; iteration < geometry.m_vertices.getSize(); ++iteration)
	{
		bool changed = false;
		hkGeometryUtils::weldVertices(geometry, maxDistance);
		hkgpIndexedMesh mesh;
		mesh.appendFromGeometry(geometry);
		hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> vertexTree;
		buildVertexTree(geometry, mesh, maxDist, vertexTree);
		hkBitField processed;
		processed.setSizeAndFill(0, geometry.m_triangles.getSize(), 0);
		for (hkgpIndexedMesh::EdgeIterator ei = mesh.getEdgeIterator(); ei; ++ei)
		{
			const auto* triangle = ei().triangle();
			if (processed.get((int)triangle->m_index))
			{
				continue;
			}
			if (!ei().isNaked())
			{
				continue;
			}
			if (splitEdge(geometry, ei(), maxDistanceSq, twiceMaxDist, vertexTree))
			{
				processed.set((int)triangle->m_index);
				changed = true;
			}
		}
		if (!changed)
		{
			return;
		}
	}
}
}   // namespace ns_hkGeometryProcessing_fixTJunctions
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141808880  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:1047
namespace ns_hkGeometryProcessing_subdivideGeometry {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

namespace hkGeometryProcessingInternals
{
struct HashedEdgeValue
{
    int m_a;
    int m_b;
    int m_vertex;

    HashedEdgeValue() : m_a(-1), m_b(-1), m_vertex(-1) {}

    HashedEdgeValue(int a, int b) : m_a(hkMath::min2(a, b)), m_b(hkMath::max2(a, b)), m_vertex(-1) {}

    bool operator==(const HashedEdgeValue& other) const { return other.m_a == m_a && other.m_b == m_b; }

    int getHash() const { return ((m_a * 423229u) ^ (m_b * 1808033u)) & 0x7fffffff; }
};
}

class hkGeometryProcessing
{
public:
    template <typename T, typename Allocator = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        explicit __forceinline HashTable(int numBuckets) : m_numEntries(0) { setBucketsCount(numBuckets); }

        __forceinline void setBucketsCount(int numBuckets)
        {
            m_buckets.clear();
            m_numEntries = 0;
            m_buckets.setSize(numBuckets);
            for (int i = 0; i < numBuckets; ++i) {
                m_buckets[i].clear();
            }
        }

        T* find(int hash, const T& key)
        {
            hkArray<T, Allocator>& bucket = m_buckets[unsigned(hash) % m_buckets.getSize()];
            const int index = bucket.indexOf(key);
            T* result;
            if (index == -1) {
                result = 0;
            } else {
                result = &bucket[index];
            }
            return result;
        }

        __forceinline T* insert(int hash, const T& value)
        {
            ++m_numEntries;
            hkArray<T, Allocator>& bucket = m_buckets[unsigned(hash) % m_buckets.getSize()];
            bucket.expandOne() = value;
            return &bucket.back();
        }

    private:
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numEntries;
    };

    static void subdivideGeometry(hkGeometry& geometry);
};

extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

// src: PC_PDB_2019 0x141808880
void hkGeometryProcessing::subdivideGeometry(hkGeometry& geometry)
{
    using hkGeometryProcessingInternals::HashedEdgeValue;
    HashTable<HashedEdgeValue> edgeVertexHash(geometry.m_triangles.getSize());
    const int numTriangles = geometry.m_triangles.getSize();
    for (int i = 0; i < numTriangles; ++i) {
        hkGeometry::Triangle* children = geometry.m_triangles.expandBy(3);
        hkGeometry::Triangle& triangle = geometry.m_triangles[i];
        int nv[3] = {-1, -1, -1};
        const int ov[3] = {triangle.m_a, triangle.m_b, triangle.m_c};
        for (int current = 0, previous = 2; current < 3; previous = current++) {
            HashedEdgeValue ev(ov[previous], ov[current]);
            const int hash = ev.getHash();
            HashedEdgeValue* edge = edgeVertexHash.find(hash, ev);
            if (!edge) {
                ev.m_vertex = geometry.m_vertices.getSize();
                hkVector4 midpoint;
                midpoint.setInterpolate(geometry.m_vertices[ev.m_a], geometry.m_vertices[ev.m_b],
                                        hkSimdReal::convert(g_vectorfConstants_18_m128_f32_0));
                geometry.m_vertices.pushBack(midpoint);
                edge = edgeVertexHash.insert(hash, ev);
            }
            nv[previous] = edge->m_vertex;
        }
        children[0].set(ov[0], nv[0], nv[2], triangle.m_material);
        children[1].set(ov[1], nv[1], nv[0], triangle.m_material);
        children[2].set(ov[2], nv[2], nv[1], triangle.m_material);
        triangle.m_a = nv[0];
        triangle.m_b = nv[1];
        triangle.m_c = nv[2];
    }
}
}   // namespace ns_hkGeometryProcessing_subdivideGeometry

// @f4 0x141808fd0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:1096
namespace ns_hkGeometryProcessing_laplacianSmoothing {
struct hkGeometry : hkReferencedObject {
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
  Vertex *m_next, *m_prev;
  union {
    hkUlong m_uid;
    int m_index;
  };
};
struct Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  int m_index;
};
struct Edge {
  Triangle *triangle;
  int index;
  Vertex *start() const { return triangle->m_vertices[index]; }
  Vertex *end() const {
    return triangle->m_vertices[(hkLong(9) >> (2 * index)) & 3];
  }
  static int compareVertices(const Vertex *a, const Vertex *b) {
    return a->m_uid < b->m_uid ? -1 : a->m_uid > b->m_uid ? 1 : 0;
  }
  Edge nextEdge() const {
    Edge e = {triangle, (9 >> (2 * index)) & 3};
    return e;
  }
  Edge nextFace() const {
    Edge e = {triangle->m_next, 0};
    return e;
  }
  bool hasTwin() const { return (triangle->m_links[index] & ~hkUlong(3)) != 0; }
  bool isMaster() const {
    int order = compareVertices(start(), end());
    if (order < 0)
      return true;
    if (order > 0)
      return false;
    return true;
  }
};
} // namespace hkgpIndexedMeshDefinitions
template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject {
public:
  template <class Item> struct List {
    void *m_allocator;
    Item *m_first;
    int m_size;
  };
  List<V> m_vertices;
  List<T> m_triangles;
  class EdgeIterator {
    void next();

  public:
    E m_edge;
    EdgeIterator(E first) : m_edge(first) {
      if (first.triangle && !first.isMaster() && first.hasTwin())
        next();
    }
    operator const void *() const { return m_edge.triangle ? this : 0; }
    void operator++() { next(); }
  };
  EdgeIterator getEdgeIterator() const {
    E first = {m_triangles.m_first, 0};
    return EdgeIterator(first);
  }
};
class hkgpIndexedMesh
    : public hkgpAbstractMesh<
          hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex,
          hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> {
public:
  char m_mapsAndSets[0x50];
  hkgpIndexedMesh();
  virtual ~hkgpIndexedMesh();
  void appendFromGeometry(const hkGeometry &);
};
typedef hkgpAbstractMesh<
    hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex,
    hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
    Mesh;

// @f4-second-body 0x14180ff80
template <> void Mesh::EdgeIterator::next() {
  if (!m_edge.triangle)
    return;
  do {
    do {
      m_edge = m_edge.nextEdge();
    } while (m_edge.index && !m_edge.isMaster() && m_edge.hasTwin());
    if (m_edge.index && (m_edge.isMaster() || !m_edge.hasTwin()))
      return;
    m_edge = m_edge.nextFace();
  } while (m_edge.triangle && !m_edge.isMaster() && m_edge.hasTwin());
}

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

class hkGeometryProcessing {
public:
  static void laplacianSmoothing(hkGeometry &, int, float);
};

// src: PC_PDB_2019 0x141808fd0
void hkGeometryProcessing::laplacianSmoothing(hkGeometry &geometry,
                                              int iterations, float factor) {
  hkArray<hkVector4f> vertices;
  vertices.setSize(geometry.m_vertices.getSize(), g_vectorfConstants_2_m128_f32_0);
  hkArray<int> counts;
  counts.setSize(geometry.m_vertices.getSize(), 0);
  hkgpIndexedMesh mesh;
  mesh.appendFromGeometry(geometry);
  hkSimdFloat32 blend = hkSimdFloat32::fromFloat(factor);

  for (int n = 0; n < iterations; ++n) {
    for (Mesh::EdgeIterator ei = mesh.getEdgeIterator(); ei; ++ei) {
      const hkgpIndexedMeshDefinitions::Edge &edge = ei.m_edge;
      vertices[edge.start()->m_index].add(geometry.m_vertices[edge.end()->m_index]);
      ++counts[edge.start()->m_index];
      vertices[edge.end()->m_index].add(geometry.m_vertices[edge.start()->m_index]);
      ++counts[edge.end()->m_index];
    }

    hkArray<hkVector4f> &sums = vertices;
    hkArray<int> &neighborCounts = counts;
    hkArray<hkVector4f> &positions = geometry.m_vertices;
    for (int i = 0; i < sums.getSize(); ++i) {
      if (neighborCounts[i] > 0) {
        hkVector4f &sum = sums[i];
        hkSimdFloat32 degree;
        degree.setFromInt32(neighborCounts[i]);
        hkSimdFloat32 scale;
        scale.setReciprocal(degree);
        sum.mul(scale);
        positions[i].setInterpolate(positions[i], sums[i], blend);
        neighborCounts[i] = 0;
        sums[i].setZero();
      }
    }
  }
}
}   // namespace ns_hkGeometryProcessing_laplacianSmoothing

// @f4 0x14180bd80  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:98
namespace ns_hkGeometryProcessing_HashTable_ctor_hkGeometryProcessingInternals {
namespace hkGeometryProcessingInternals
{
    // An edge key and the value stored for it (12 bytes).
    struct HashedEdgeValue
    {
        int m_vertexA;
        int m_vertexB;
        int m_value;
    };
}

struct hkGeometryProcessing
{
    // A table of buckets, each an array of the items whose hash falls into it.
    template <typename T, typename ALLOCATOR>
    struct HashTable
    {
        HashTable(int numBuckets);

        hkArray<hkArray<T, ALLOCATOR>, ALLOCATOR> m_buckets;
        int m_numItems;
    };
};

// src: PC_PDB_2019 0x14180bd80
template <typename T, typename ALLOCATOR>
hkGeometryProcessing::HashTable<T, ALLOCATOR>::HashTable(int numBuckets) : m_numItems(0)
{
    m_buckets.clear();
    m_numItems = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; i++)
    {
        m_buckets[i].clear();
    }
}

template struct hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>;
}   // namespace ns_hkGeometryProcessing_HashTable_ctor_hkGeometryProcessingInternals

// @f4 0x14180c3f0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:62
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x14180c3f0
extern unsigned int hkMemoryRouter_s_memoryRouter;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[4];
};


template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem>;
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_dtor

// @f4 0x14180c4b0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:62
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x14180c4b0
extern unsigned int hkMemoryRouter_s_memoryRouter;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};


template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem>;
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_dtor

// @f4 0x14180cbe0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_unsigned_int64_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14180cbe0
template <>
hkLocalArray<unsigned __int64>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_unsigned_int64_dtor
