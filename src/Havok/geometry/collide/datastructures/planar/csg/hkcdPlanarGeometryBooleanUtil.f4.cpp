// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "types/hkcdPlanarCsgOperand.h"
#include "types/hkcdPlanarGeometry.h"

// @f4 0x141fe9820  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:946
namespace ns_hkcdPlanarGeometryBooleanUtil_setOperatorsForInPlaceMerge {


struct hkcdPlanarGeometryBooleanUtil   // src: PDB 1.10.155
{
    struct BooleanState   // src: PDB 1.10.155
    {
    };

    static BooleanState* setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom);
};

class hkcdConvexCellsTree3D;
class hkcdConvexCellsTree2D;

// Working state of an in-place CSG merge: the operand to merge, the two convex
// cell trees of the common part and the merged result.
struct hkcdBspBooleanImpl : hkcdPlanarGeometryBooleanUtil::BooleanState   // src: PDB 1.10.155
{
    __forceinline hkcdBspBooleanImpl()
        : m_operandToMerge(nullptr)
        , m_regions(nullptr)
        , m_regions2d(nullptr)
    {
        m_result[0] = nullptr;
        m_result[1] = nullptr;
    }

    // The state is allocated from the thread's heap router.
    static void* operator new(hk_size_t nbytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(nbytes));
    }

    hkRefPtr<hkcdPlanarCsgOperand const> m_operandToMerge;   // 0x00
    hkcdConvexCellsTree3D* m_regions;                        // 0x08
    hkcdConvexCellsTree2D* m_regions2d;                      // 0x10
    bool m_swapInputTrees;                                   // 0x18
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];              // 0x20
};


void hkcdBspBooleanImpl_setOperatorsForInPlaceMerge(hkcdBspBooleanImpl* state, hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom);

// Allocates the merge state for an in-place boolean, hands it the operands and
// returns it.
// src: PC_PDB_2019 0x141fe9820
hkcdPlanarGeometryBooleanUtil::BooleanState* hkcdPlanarGeometryBooleanUtil::setOperatorsForInPlaceMerge(
    hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom)
{
    hkcdBspBooleanImpl* state = new hkcdBspBooleanImpl;
    hkcdBspBooleanImpl_setOperatorsForInPlaceMerge(state, inputOutputOperand, commonGeom);
    return state;
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_setOperatorsForInPlaceMerge

// @f4 0x141fe9960  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:977
namespace ns_hkcdPlanarGeometryBooleanUtil_compute {
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree2D;
class hkcdConvexCellsTree3D;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;

namespace hkcdPlanarGeometryPrimitives
{
template <class Collection>
class CollectionManager;
}

using hkcdPlanarGeometryPrimitives::CollectionManager;

class hkcdPlanarSolid : public hkReferencedObject
{
public:
    bool isValid() const { return m_rootNodeId.isValid(); }

private:
    struct NodeStorage;
    struct NodeIdDiscriminant;
    typedef hkHandle<hkUint32, 0xffffffff, NodeIdDiscriminant> NodeId;

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_rootNodeId;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    const hkcdPlanarSolid* getSolid() const { return m_solid; }

private:
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
};

class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation
    {
        OP_UNION,
        OP_INTERSECTION,
        OP_DIFFERENCE
    };

    static void compute(const hkcdPlanarCsgOperand* operandA, Operation operation, const hkcdPlanarCsgOperand* operandB,
                        hkRefPtr<const hkcdPlanarCsgOperand>* result, hkRefPtr<const hkcdPlanarCsgOperand>* dualResult,
                        bool buildCellConnectivity, bool reuseCollections,
                        CollectionManager<hkcdPlanarGeometryPolygonCollection>* polygonManager,
                        CollectionManager<hkcdConvexCellsCollection>* cellManager);
};

class hkcdBspBooleanImpl
{
public:
    hkcdBspBooleanImpl() : m_inPlaceTree3D(0), m_inPlaceTree2D(0) {}
    ~hkcdBspBooleanImpl();

    void setOperands(const hkcdPlanarCsgOperand* operandA, const hkcdPlanarCsgOperand* operandB, int resultMask,
                     hkcdPlanarGeometryBooleanUtil::Operation operation, bool buildCellConnectivity,
                     CollectionManager<hkcdPlanarGeometryPolygonCollection>* polygonManager,
                     CollectionManager<hkcdConvexCellsCollection>* cellManager);
    void merge(hkcdPlanarGeometryBooleanUtil::Operation operation, bool wantResult, bool wantDualResult,
               bool simplifyFromBoundaries);

    hkRefPtr<const hkcdPlanarCsgOperand> m_operand;
    hkcdConvexCellsTree3D* m_inPlaceTree3D;
    hkcdConvexCellsTree2D* m_inPlaceTree2D;
    bool m_swappedOperands;
    hkRefPtr<hkcdPlanarCsgOperand> m_results[2];
};

// src: shared symbol map
void hkcdPlanarGeometryBooleanUtil::compute(const hkcdPlanarCsgOperand* operandA, Operation op,
                                           const hkcdPlanarCsgOperand* operandB,
                                           hkRefPtr<const hkcdPlanarCsgOperand>* resultOut,
                                           hkRefPtr<const hkcdPlanarCsgOperand>* dualResultOut, bool manifoldCells,
                                           bool dynamicSplit,
                                           CollectionManager<hkcdPlanarGeometryPolygonCollection>* polysCollManager,
                                           CollectionManager<hkcdConvexCellsCollection>* cellsCollManager)
{
    bool wantResult = resultOut != nullptr;
    bool wantDualResult = dualResultOut != nullptr;
    int resultIndex = 0;
    if (op == OP_DIFFERENCE)
    {
        hkMath::swap(wantResult, wantDualResult);
        resultIndex = 1;
        op = OP_INTERSECTION;
    }

    const bool validA = operandA && operandA->getSolid() && operandA->getSolid()->isValid();
    const bool validB = operandB && operandB->getSolid() && operandB->getSolid()->isValid();
    if (validA && validB)
    {
        const int resultMask = (resultOut ? 1 << resultIndex : 0) | (dualResultOut ? 1 << (1 - resultIndex) : 0);
        hkcdBspBooleanImpl impl;
        impl.setOperands(operandA, operandB, resultMask, op, manifoldCells,
                        dynamicSplit ? polysCollManager : nullptr, dynamicSplit ? cellsCollManager : nullptr);
        impl.merge(op, wantResult, wantDualResult, !dynamicSplit);
        if (resultOut)
        {
            *resultOut = impl.m_results[resultIndex].val();
        }
        if (dualResultOut)
        {
            *dualResultOut = (impl.m_results + 1 - resultIndex)->val();
        }
    }
    else if (resultOut)
    {
        const hkcdPlanarCsgOperand* fallback = nullptr;
        if (op != OP_INTERSECTION)
        {
            fallback = operandA ? operandA : operandB;
        }
        *resultOut = fallback;
    }
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_compute

// @f4 0x141feb220  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:900
namespace ns_hkcdBspBooleanImpl_setOperatorsForInPlaceMerge {
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdConvexCellsTree2D;
class hkcdConvexCellsCollection {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
};
class hkcdConvexCellsTree3D : public hkReferencedObject {
public:
    hkcdConvexCellsTree3D(hkcdPlanarGeometry*, bool);
    hkcdConvexCellsCollection::CellId createBoundaryCell();
};
class hkcdPlanarSolid : public hkReferencedObject {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned, 0xffffffff, NodeIdDiscriminant> NodeId;
    struct Node {
        unsigned uiUnknown00; // meaning unknown
        unsigned uiUnknown04; // meaning unknown
        unsigned uiUnknown08; // meaning unknown
        NodeId uiUnknown0C; // meaning unknown
        unsigned uiUnknown10; // meaning unknown
        unsigned uiUnknown14; // meaning unknown
        unsigned uiUnknown18; // meaning unknown

        Node() : uiUnknown00(-1), uiUnknown18(15) {}
    };
    struct NodeStorage : hkReferencedObject {
        hkArray<Node> uiUnknown10; // meaning unknown
        NodeId uiUnknown20; // meaning unknown
    };
    hkcdPlanarEntityDebugger* uiUnknown10; // meaning unknown
    NodeStorage* uiUnknown18; // meaning unknown
    const hkcdPlanarGeometryPlanesCollection* uiUnknown20; // meaning unknown
    NodeId uiUnknown28; // meaning unknown
};
class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
};
struct hkcdBspBooleanImpl {
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
    hkcdConvexCellsTree3D* m_regions;
    hkcdConvexCellsTree2D* m_regions2d;
    bool m_swapInputTrees;
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];

    void setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand*, hkcdPlanarGeometry&);
};

// src: PC_PDB_2019 0x141feb220
void hkcdBspBooleanImpl::setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom)
{
    hkcdPlanarSolid* solid = inputOutputOperand->m_solid;
    m_result[0] = inputOutputOperand;
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(72);
    m_regions = new (memory) hkcdConvexCellsTree3D(&commonGeom, false);
    hkcdConvexCellsCollection::CellId firstRegionId = m_regions->createBoundaryCell();

    hkcdPlanarSolid::NodeStorage* storage = solid->uiUnknown18;
    hkcdPlanarSolid::NodeId nodeId = storage->uiUnknown20;
    if (nodeId.value() != hkcdPlanarSolid::NodeId::InvalidValue) {
        storage->uiUnknown20 = storage->uiUnknown10[storage->uiUnknown20.value()].uiUnknown0C;
        storage->uiUnknown10[nodeId.value()].uiUnknown0C = hkcdPlanarSolid::NodeId(-1);
    } else {
        storage->uiUnknown10.expandOne().uiUnknown0C = hkcdPlanarSolid::NodeId(-1);
        nodeId = hkcdPlanarSolid::NodeId(storage->uiUnknown10.getSize() - 1);
    }

    hkcdPlanarSolid::Node& node = solid->uiUnknown18->uiUnknown10[nodeId.value()];
    node.uiUnknown10 = 0x0fffffff;
    node.uiUnknown14 = 0;
    node.uiUnknown04 = node.uiUnknown08 = -1;
    node.uiUnknown18 = 0;

    hkcdPlanarSolid::Node& root = solid->uiUnknown18->uiUnknown10[nodeId.value()];
    root.uiUnknown00 = -1;
    root.uiUnknown14 = firstRegionId.value();
    root.uiUnknown18 = 3;
    solid->uiUnknown28 = nodeId;
}
}   // namespace ns_hkcdBspBooleanImpl_setOperatorsForInPlaceMerge

// @f4 0x141fed4e0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:110
namespace ns_hkcdBspBooleanImpl_ctor {
struct hkcdConvexCellsTree3D;
struct hkcdConvexCellsTree2D;
struct hkcdBspBooleanImpl {
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
    hkcdConvexCellsTree3D* m_regions;
    hkcdConvexCellsTree2D* m_regions2d;
    bool m_swapInputTrees;
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];
    hkcdBspBooleanImpl();
};
// src: PC_PDB_2019 0x141fed4e0
hkcdBspBooleanImpl::hkcdBspBooleanImpl() : m_operandToMerge(0), m_regions(0), m_regions2d(0)
{
    m_result[0] = 0;
    m_result[1] = 0;
}
}   // namespace ns_hkcdBspBooleanImpl_ctor

// @f4 0x141fed690
namespace ns_hkcdBspBooleanImpl_dtor {



class hkcdConvexCellsTree3D;
class hkcdConvexCellsTree2D;

class hkcdBspBooleanImpl
{
public:
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
    hkcdConvexCellsTree3D* m_regions;
    hkcdConvexCellsTree2D* m_regions2d;
    bool m_swapInputTrees;
    unsigned char pad19[7];
    hkRefPtr<const hkcdPlanarCsgOperand> m_result[2];

    ~hkcdBspBooleanImpl();
};

// src: PC_PDB_2019 0x141fed690
hkcdBspBooleanImpl::~hkcdBspBooleanImpl()
{
}
}   // namespace ns_hkcdBspBooleanImpl_dtor
