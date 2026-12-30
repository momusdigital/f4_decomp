// Functions of Havok/physics/internal/classes/reflections/InternalhknpExternMeshShapeInternalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e0e580  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:49
namespace ns_hknpExternMeshShapeData_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141e0e580 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hknpExternMeshShapeBuildContext;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkcdSimdTree
{
public:
    hkcdSimdTree(hkFinishLoadedObjectFlag);
    ~hkcdSimdTree();

    uint8_t data[0x18];
};

class hknpExternMeshShapeData : public hkReferencedObject
{
public:
    hknpExternMeshShapeData(hkFinishLoadedObjectFlag);

    uint8_t m_aabbTree[0x30];   // 10 hkcdStaticTree::DefaultTreeStorage6
    hkcdSimdTree m_simdTree;   // 40
    hknpExternMeshShapeBuildContext* m_buildContext;   // 58
};

hknpExternMeshShapeData::hknpExternMeshShapeData(hkFinishLoadedObjectFlag flag)
    : m_simdTree(flag), m_buildContext(0)
{
}
}   // namespace ns_hknpExternMeshShapeData_ctor_hkFinishLoadedObjectFlag
