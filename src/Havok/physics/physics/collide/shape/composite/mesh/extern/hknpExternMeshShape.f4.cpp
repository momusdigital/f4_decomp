// Functions of Havok/physics/physics/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hknpExternMeshShapeGeometry.h"
#include "types/hknpExternMeshShapeData.h"

// @f4 0x141e253e0  Havok/physics/physics/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:25


class hknpCompositeShape : public hkReferencedObject
{
public:
    hknpCompositeShape();
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hknpExternMeshShape(hknpExternMeshShapeGeometry const* geometry, bool optimizeForSpeed, float degenerateTriangleTolerance);

    static hknpExternMeshShapeData* buildBoundingVolume(hknpExternMeshShapeGeometry const* geometry, bool optimizeForSpeed, float degenerateTriangleTolerance, hkArray<int, hkContainerHeapAllocator>* outTriangleIndices);

protected:
    void init(hknpExternMeshShapeGeometry const* geometry, hknpExternMeshShapeData const* boundingVolumeData);
};

// src: PC_PDB_2019 0x141e253e0
hknpExternMeshShape::hknpExternMeshShape(hknpExternMeshShapeGeometry const* geometry, bool optimizeForSpeed, float degenerateTriangleTolerance)
    : hknpCompositeShape()
{
    hknpExternMeshShapeData* data = buildBoundingVolume(geometry, optimizeForSpeed, degenerateTriangleTolerance, 0);
    init(geometry, data);
    data->removeReference();
}
